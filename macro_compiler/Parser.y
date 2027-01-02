%{
/*
 * Parser.y
 *
 * Grammar
 *
 * PROJECT: PKSEDIT
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 * 
 * author: Tom
 * created: 18.05.1991
 *									
 */
%}

%define parse.error detailed

%token T_NAMESPACE T_TYPEDEF T_ENUM T_STRUCT T_REQUIRE T_FOR T_ANNOTATION T_NATIVE 
%token T_NEW T_STATIC T_VOID T_TYPE_IDENTIFIER T_ELLIPSIS
%token T_IDENT T_NUM T_FLOATING_POINT_NUMBER T_STRING T_CHARACTER T_CONST
%token T_TRUE T_FALSE T_NULL
%token T_FUNC T_DOTDOT T_PLUSPLUS T_MINUSMINUS
%token T_IF T_ELSE T_WHILE T_GOTO
%token T_SH_ASSIGN_PLUS T_SH_ASSIGN_MINUS T_SH_ASSIGN_MULT T_SH_ASSIGN_DIV T_SH_ASSIGN_MOD
%token T_SWITCH T_CASE T_DEFAULT T_BREAK T_CONTINUE T_RETURN 
%token T_VARIABLE 
%token T_NMATCH
%token T_ASSIGN T_NE T_EQ T_SHIFT_LEFT T_SHIFT_RIGHT 
%token T_OR T_AND T_LE T_GE T_POWER_TO

%left    T_OR T_AND
%left	'&' '|' '^' '!'
%nonassoc T_NE T_EQ T_NMATCH '~' 
%left    '<' '>' T_LE T_GE  
%left	T_SHIFT_LEFT T_SHIFT_RIGHT 
%left	'+' '-' 
%left	'*' '/' '%' T_POWER_TO
%left	'[' T_DOTDOT '.'

%{

#include <windows.h>
#include <stdio.h>
#include <stddef.h>

#include "alloc.h"
#include "hashmap.h"
#include "pksmacrocvm.h"
#include "pksmacro.h"
#include "scanner.h"
#include "test.h"
#include "stringutil.h"
#include "funcdef.h"
#include "symbols.h"
#include "linkedlist.h"
#include "arraylist.h"
#include "crossreferencelinks.h"

# define	YYPTRDIFF_T ptrdiff_t
# define	YYPTRDIFF_MAXIMUM SIZE_MAX

# define 	YYSTYPE _YYSTYPE

# define 	MAX_BREAK_LEVEL	6
# define	MACRO_BYTECODE_SPACE	32000

static BYTECODE_BUFFER  _buffers[MAX_BREAK_LEVEL];
static BYTECODE_BUFFER* _currentBytecodeBuffer;
static MACRO_PARAM		_macroParam;

static void		*_currentNativeMethodCalled;
static int		_nparam,
				_breaklevel,
				_shortcutJumpLevel,
				_iflevel;
static      int  _currentFunctionCallParamIndices[32];
static      int  *_currentFunctionCallParamIndexP = _currentFunctionCallParamIndices;
static 		void init_header(void);
static 		void finalize_header(void);
static 		void init_native(void);
static 		void finalize_native(void);
static 		void init_macroDefinition(void);
static 		void finalize_macroDefinition(void);
static 		void freeitem(char **p);
static		void freeident(YYIDENT *pIdent);

static void 	bytecode_emitPushParameterInstruction(long long lValue);
static int	_currentNamespaceIndex;
static PKS_VALUE_TYPE _assignedSlotType;

static 		char *lstartid  = "%ls%",
			     *lendid    = "%le%",
				 *switchTableId  = "%sw%",
				*lreturnid = "%rt%",
				*iffailid  = "%if%",
				*andid  = "%and%",
				*orid  = "%or%",
				*ifdoneid  = "%id%";

extern 			int	_bInNativeDefinition;
extern 			int	_bDefiningConst;
extern 			int	_bInHeader;
extern 			int	_bInHeaderDeclaration;
extern			int yylineno;
extern STRING_BUF*    _yyCurrentComment;
extern void		yyerror(const char* s, ...);
extern void		yywarning(char* s, ...);
extern void		yyrequire(const char* pszNamespace);
extern void		yyRunOnCompile(const char* pMethodName);
int				function_getIndexOfFunction(const void *ep);
extern int macro_lookupNamespace(const char* pszNamespacename, const char* pszComment);
extern void bytecode_emitGotoInstruction(BYTECODE_BUFFER* pBuffer, char *prefix, int level, int bratyp);
extern unsigned char* bytecode_emitBinaryOperation(BYTECODE_BUFFER* pBuffer, int nOperationType, PKS_VALUE_TYPE nTargetType);
extern unsigned char* bytecode_emitIncrementExpression(BYTECODE_BUFFER* pBuffer, char* pszName, int nHeapIndex, int bLocalVar, int nIncrement);
extern unsigned char* bytecode_emitAssignment(BYTECODE_BUFFER* pBuffer, const char *name);
extern unsigned char* bytecode_emitLocalAssignment(BYTECODE_BUFFER* pBuffer, int nHeapIndex);
extern unsigned char* bytecode_emitFunctionCall(BYTECODE_BUFFER* pBuffer, unsigned char typ, GENERIC_DATA data, int nArgs);
extern int compiler_addCrossReference(COMPILER_CONFIGURATION* pConfig, const char* pEntry, long nLineNumber, TAG_KIND kind);

/*
 * Eliminate unneccessary instructions from the byte codes generated.
 */
extern void bytecode_optimizeInstructions(BYTECODE_BUFFER* pBuffer);
extern void bytecode_startSwitchTable(int aLevel);
extern int bytecode_generateAutoLabelNamePrefix(BYTECODE_BUFFER* pBuffer, char *prefix,int level);
extern void bytecode_destroyAutoLabelNamePrefix(char *prefix, int level);
extern const char* yy_getCurrentInputFilename();

/*
 * Write out the recorded case jumps and cleanup switch table.
 */
extern void bytecode_flushSwitchTable(BYTECODE_BUFFER* pBuffer, int aLevel);

/*
 * Add a switch case condition to the current switch table being constructed.
 */
extern void bytecode_addSwitchCondition(BYTECODE_BUFFER* pBuffer, int aLevel, PKS_VALUE_TYPE t, GENERIC_DATA data);

/*
 * Destroy an array list containing TYPE_OBJECT_POINTERs.
 */
extern void bytecode_destroyArraylistWithPointers(ARRAY_LIST* pList);

/*
 * Multiply an expression and return the TYPEDVAL result
 */
extern unsigned char* bytecode_emitMultiplyWithLiteralExpression(BYTECODE_BUFFER* pBuffer, TYPEDVAL* v1, int nNumber);

#define		YY_EMIT(opCode, param)		if (_compilerConfiguration->cb_generateByteCode) _currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, opCode, param);

extern int yylex(void );
extern void bytecode_defineVariable(BYTECODE_BUFFER* pBuffer, const char *name, int nBytecode, int typ, unsigned short arraySizeOrParamIndex, int nHeapIndex);

char*		bytecode_emitGotoLabelInstruction(char *name, BYTECODE_BUFFER* pBuffer, int typ);
int			bytecode_createBranchLabel(BYTECODE_BUFFER* pBuffer, char *name);
void 		bytecode_closeOpenLabels(void);
void 		bytecode_destroyLabelNamed(char *name);
char*		bytecode_generateAutoLabelName(char *prefix, int num);
static void destroy_bytecodeBuffer(int nStart);
static ANNOTATION*	_currentMethodAnnotations;
static int			_localVariableIndex;
static STRING_BUF*	_nativeMethodArgs;
static PKS_VALUE_TYPE _currentStructConstructorType;
IDENTIFIER_CONTEXT* _currentIdentifierContext;

static void parser_startNativeMethod(PKS_VALUE_TYPE t) {
	_nativeMethodArgs = stringbuf_create(128);
	stringbuf_appendChar(_nativeMethodArgs, '#');
	stringbuf_appendString(_nativeMethodArgs, types_nameFor(t));
}

static void parser_nativeMethodAddParam(PKS_VALUE_TYPE type, char* pszParamName, int bOptional) {
	if (stringbuf_size(_nativeMethodArgs) > 0) {
		stringbuf_appendChar(_nativeMethodArgs,',');
	}
	if (strcmp("...", pszParamName) == 0) {
		stringbuf_appendString(_nativeMethodArgs, pszParamName);
	} else {
		stringbuf_appendString(_nativeMethodArgs, (char*)types_nameFor(type));
		if (bOptional) {
			stringbuf_appendString(_nativeMethodArgs, "?");
		}
		stringbuf_appendChar(_nativeMethodArgs,' ');
		stringbuf_appendString(_nativeMethodArgs, pszParamName);
	}
}

static void parser_switchToBuffer(int aLevel) {
	_bInHeader = aLevel < 0;
	_bInHeaderDeclaration = _bInHeader;
	aLevel++;
	if (aLevel >= DIM(_buffers)) {
		yyerror("Nesting level of pushbacks exceeded. (maybe to many nested loops)");
		return;
	}
	_currentBytecodeBuffer = &_buffers[aLevel];
	if (!_currentBytecodeBuffer->bb_start) {
		int nCapacity = aLevel < 1 ? MACRO_BYTECODE_SPACE*4 : MACRO_BYTECODE_SPACE;
		_currentBytecodeBuffer->bb_end = ((_currentBytecodeBuffer->bb_start = malloc(nCapacity)) == 0) ? 
			_currentBytecodeBuffer->bb_start : _currentBytecodeBuffer->bb_start + nCapacity;
		_currentBytecodeBuffer->bb_current = _currentBytecodeBuffer->bb_start;
	}
	if (aLevel > 1) {
		_currentBytecodeBuffer->bb_current = _currentBytecodeBuffer->bb_start;
	}
}

static void parser_flushBuffer(int aLevel) {
	if (aLevel <= 0 ||aLevel >= DIM(_buffers)-1 || !_buffers[aLevel+1].bb_start) {
		return;
	}
	aLevel++;
	size_t nBytes = _buffers[aLevel].bb_current - _buffers[aLevel].bb_start;
	if (nBytes != 0) {
		memcpy(_buffers[1].bb_current, _buffers[aLevel].bb_start, nBytes);
		_buffers[1].bb_current += nBytes;
		// _buffers[aLevel].bb_current = _buffers[aLevel].bb_start;
	}
}

typedef enum TYPE_CATEGORY { tc_enum, tc_struct, tc_union } TYPE_CATEGORY;

static void parser_startTypeDescriptor(TYPE_CATEGORY nType) {
	_currentTypeDescriptor = calloc(1, sizeof *_currentTypeDescriptor);
	_currentTypeDescriptor->ptd_isEnumType = nType == tc_enum;
	_currentTypeDescriptor->ptd_isUnionType = nType == tc_union;
	_currentTypeDescriptor->ptd_elements.ptd_properties = calloc(MAX_TYPE_PROPERTIES, sizeof (PARAMETER_ENUM_VALUE));
	if (_yyCurrentComment) {
		_currentTypeDescriptor->ptd_documentation = _strdup(stringbuf_getString(_yyCurrentComment));
		stringbuf_reset(_yyCurrentComment);
	}
}

static HASHMAP* _typeNames;

static void parser_finalizeTypeDescriptor(char* pszTypename) {
	if (_typeNames == NULL) {
		_typeNames = hashmap_create(19,0,0);
	} else if (hashmap_containsKey(_typeNames, pszTypename)) {
		yyerror("Illegal redefinition of type %s", pszTypename);
		free(pszTypename);
		types_destroyDescriptor(_currentTypeDescriptor);
		_currentTypeDescriptor = 0;
		return;
	}
	hashmap_put(_typeNames, _strdup(pszTypename), (intptr_t)1);
	if (_currentTypeDescriptor == 0) {
		return;
	}
	compiler_addCrossReference(_compilerConfiguration, pszTypename, yylineno, _currentTypeDescriptor->ptd_isUnionType ? TK_UNION : TK_TYPEDEF);
	_currentTypeDescriptor->ptd_name = pszTypename;
	BOOL bUnionType = _currentTypeDescriptor->ptd_isUnionType;
	int nTypeIndex = types_getNextTypeIndex();
	nTypeIndex = types_register(nTypeIndex, _currentTypeDescriptor);
	if (nTypeIndex < 0) {
		yyerror("Too many types defined - maximum number of types exceeded.");
		return;
	}
	int nParams = 5;
	YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszTypename});
	YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=(char*)_currentTypeDescriptor->ptd_documentation});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_currentTypeDescriptor->ptd_isEnumType});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_currentTypeDescriptor->ptd_numberOfProperties});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=nTypeIndex});
	for (int i = 0; i < _currentTypeDescriptor->ptd_numberOfProperties; i++) {
		if (bUnionType) {
			YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.longValue=(long)_currentTypeDescriptor->ptd_elements.ptd_subTypes[i]});
			nParams++;
			continue;
		}
		TYPE_PROPERTY_DESCRIPTOR* pDescriptor = &_currentTypeDescriptor->ptd_elements.ptd_properties[i];
		YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=(char*)pDescriptor->tpd_name});
		YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=(char*)pDescriptor->tpd_documentation});
		YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.longValue=(long)pDescriptor->tpd_type});
		if (!_currentTypeDescriptor->ptd_isEnumType) {
			YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.longValue=(long)pDescriptor->tpd_elementType});
			nParams += 4;
		} else {
			nParams += 3;
		}
	}
	_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC, (GENERIC_DATA){ FUNC_RegisterType}, nParams);
	types_destroyDescriptor(_currentTypeDescriptor);
	_currentTypeDescriptor = 0;
}

static int parser_getTypeProperty(char* pszName) {
    for (int i = 0; i < _currentTypeDescriptor->ptd_numberOfProperties; i++) {
        TYPE_PROPERTY_DESCRIPTOR* pDescriptor = &_currentTypeDescriptor->ptd_elements.ptd_properties[i];
        if (strcmp(pDescriptor->tpd_name, pszName) == 0) {
            return pDescriptor->tpd_type;
        }
    }
    yyerror("Referencing unknown type property %s", pszName);
    return 0;
}

static void parser_addTypeElementSpecification(char* pszName, long nValue, PKS_VALUE_TYPE type) {
	if (_currentTypeDescriptor->ptd_numberOfProperties >= MAX_TYPE_PROPERTIES) {
		yyerror("Type too complex - to many struct elements / enum values.");
		return;
	}
	compiler_addCrossReference(_compilerConfiguration, pszName, yylineno, _currentTypeDescriptor->ptd_isEnumType ? TK_ENUM : TK_STRUCT);
	int i = _currentTypeDescriptor->ptd_numberOfProperties++;
	TYPE_PROPERTY_DESCRIPTOR* pDescriptor = &_currentTypeDescriptor->ptd_elements.ptd_properties[i];
	pDescriptor->tpd_name = pszName;
	pDescriptor->tpd_elementType = type;
	if (_yyCurrentComment) {
		pDescriptor->tpd_documentation = _strdup(stringbuf_getString(_yyCurrentComment));
		stringbuf_reset(_yyCurrentComment);
	}
	pDescriptor->tpd_type = nValue;
}

static void parser_addUnionType(PKS_VALUE_TYPE type) {
	if (_currentTypeDescriptor->ptd_numberOfProperties >= MAX_TYPE_PROPERTIES) {
		yyerror("Type too complex - to many struct elements / enum values.");
		return;
	}
	int i = _currentTypeDescriptor->ptd_numberOfProperties++;
	_currentTypeDescriptor->ptd_elements.ptd_subTypes[i] = type;
}

static void parser_emitAssignment(struct tagPARSE_IDENTIFIER* pIdent, int heapIndex) {
	if (pIdent->isLocalVar) {
		_currentBytecodeBuffer->bb_current = bytecode_emitLocalAssignment(_currentBytecodeBuffer, heapIndex);
	} else {
		_currentBytecodeBuffer->bb_current = bytecode_emitAssignment(_currentBytecodeBuffer, pIdent->s);
	}
}

static void parser_emitPushVariable(struct tagPARSE_IDENTIFIER* pIdent, int heapIndex) {
	if (pIdent->isLocalVar) {
		_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_PUSH_LOCAL_VARIABLE, (GENERIC_DATA){.intValue=heapIndex});
	} else {
		YY_EMIT(C_PUSH_VARIABLE, (GENERIC_DATA){.string=pIdent->s});
	}
}

static void parser_defineVariable(const char* pszName, SYMBOL_TYPE sType, intptr_t tVal, int arraySize) {
	if (pszName == NULL) {
		return;
	}
	if (arraySize < 0) {
		yyerror("Illegal negative array size %d", arraySize);
	}
	if (_bInHeader) {
		bytecode_defineVariable(_currentBytecodeBuffer, pszName, C_DEFINE_VARIABLE, sType, arraySize, 0);
	} else {
		bytecode_defineVariable(_currentBytecodeBuffer, pszName, C_DEFINE_LOCAL_VARIABLE, sType, arraySize, _localVariableIndex);
	}
	IDENTIFIER_CONTEXT* pContext = sym_getContext(_currentIdentifierContext, (char*)pszName);
	if (pContext && pContext != sym_getGlobalCompilerContext()) {
		yyerror("Redefinition of variable %s", pszName);
	}
	if (sType == S_STRING && !tVal) {
		tVal = (intptr_t)"";
	}
	if (_bInHeader) {
		sym_createSymbol(_currentIdentifierContext, (char*) pszName, S_VARIABLE, sType, (GENERIC_DATA) {.val = tVal}, 0);
	} else {
		sym_createSymbol(_currentIdentifierContext, (char*) pszName, S_LOCAL_VARIABLE, sType, (GENERIC_DATA) {.val = tVal}, _localVariableIndex++);
	}
}

static void destroy_annotations() {
	ANNOTATION *pAnnotation = _currentMethodAnnotations;
	while(pAnnotation) {
		ANNOTATION* pNext = pAnnotation->a_next;
		free((char*)pAnnotation->a_name);
		hashmap_destroyWithKeysAndValues(pAnnotation->a_values);
		free(pAnnotation);
		pAnnotation = pNext;
	}
	_currentMethodAnnotations = 0;
}

static void start_annotation(const char* pszName) {
	ANNOTATION* pNew = ll_append(&_currentMethodAnnotations, sizeof *pNew);
	pNew->a_name = pszName;
	pNew->a_values = hashmap_create(7, 0 , 0);
}

static int typesAreAssignmentIncompatible(PKS_VALUE_TYPE variableType, PKS_VALUE_TYPE expressionType) {
	return !types_isAssignable(variableType, expressionType);
}

static void parser_defineAnnotationValue(char* pszKey, char* pszValue) {
	ANNOTATION* pAnnotation = _currentMethodAnnotations;
	while(pAnnotation && pAnnotation->a_next) {
		pAnnotation = pAnnotation->a_next;
	}
	if (pAnnotation) {
		hashmap_put(pAnnotation->a_values, pszKey, (intptr_t)pszValue);
	} else {
		free(pszKey);
		free(pszValue);
	}
}

static void parser_newForeachCursor() {
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex++});
}

static void parser_processMethodAnnotations(char* pszMethod) {
	ANNOTATION* pAnnotation = _currentMethodAnnotations;
	while(pAnnotation) {
		if (strcmp("@RunOnCompile", pAnnotation->a_name) == 0) {
			char* pMethod = (char*)hashmap_get(pAnnotation->a_values, "method");
			if (pMethod == 0) {
				pMethod = pszMethod;
			}
			yyRunOnCompile(pMethod);
		}
		pAnnotation = pAnnotation->a_next;
	}
}

static void init_anonymousContext() {
	_nparam = 0;
	_currentNativeMethodCalled  = 0;
	_breaklevel = 0;
	_shortcutJumpLevel = 0;
	_iflevel = 0;
	_localVariableIndex = 0;
	_currentIdentifierContext = sym_pushContext(_currentIdentifierContext, 0);
}

static void finalize_anonymousContext() {
	_currentIdentifierContext = sym_popContext(_currentIdentifierContext);
}

static void init_bytecodeBuffer(int nIndex) {
	parser_switchToBuffer(nIndex);
	_currentBytecodeBuffer->bb_current = _currentBytecodeBuffer->bb_start;
}

/*---------------------------------*/
/* init_macroDefinition()				*/
/*---------------------------------*/
static void init_macroDefinition(void)
{
	_currentFunctionCallParamIndexP = _currentFunctionCallParamIndices;
	init_anonymousContext();
	init_bytecodeBuffer(0);
}

/*---------------------------------*/
/* finalize_macroDefinition()					*/
/*---------------------------------*/
static void finalize_macroDefinition(void) {
	destroy_annotations();
	destroy_bytecodeBuffer(1);
	finalize_anonymousContext();
}

static void define_namespace(const char* pszNamespace) {
	if (!*pszNamespace) {
		yyerror("Illegal empty namespace name.");
		return;
	}
	_currentNamespaceIndex = macro_lookupNamespace(pszNamespace, _yyCurrentComment ? stringbuf_getString(_yyCurrentComment) : 0);
	if (_yyCurrentComment) {
		stringbuf_reset(_yyCurrentComment);
	}
}

static void parser_finalizeMacroDefinition(YYSTYPE *pYyval) {
	char* pszMacroName = pYyval->ident.s;
	bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lreturnid,0);
	bytecode_destroyAutoLabelNamePrefix(lreturnid,0);
	if (_compilerConfiguration->cb_insertNewMacro) {
		parser_processMethodAnnotations(pszMacroName);
		YY_EMIT(C_STOP, (GENERIC_DATA){1});
		_compilerConfiguration->cb_showStatus("Defining macro %.200s",pszMacroName);
		bytecode_optimizeInstructions(_currentBytecodeBuffer);
		macro_processAnnotations(&_macroParam, _currentMethodAnnotations);
		_macroParam.mp_name = pszMacroName;
		if (_yyCurrentComment == NULL) {
			_yyCurrentComment = stringbuf_create(512);
		}
		_macroParam.mp_comment = stringbuf_getString(_yyCurrentComment);
		_macroParam.mp_returnType = pYyval->ident.type;
		_macroParam.mp_numberOfLocalVariables = _localVariableIndex;
		_macroParam.mp_bytecodeLength = _currentBytecodeBuffer->bb_current - _currentBytecodeBuffer->bb_start;
		_macroParam.mp_buffer = _currentBytecodeBuffer->bb_start;
		_macroParam.mp_scope = pYyval->ident.scope;
		_macroParam.mp_sourceFile = yy_getCurrentInputFilename();
		_macroParam.mp_namespaceIdx = _currentNamespaceIndex;
		_compilerConfiguration->cb_insertNewMacro(&_macroParam);
		memset(&_macroParam, 0, sizeof _macroParam);
	}
	freeident(&pYyval->ident);
	stringbuf_reset(_yyCurrentComment);
	bytecode_closeOpenLabels();
	finalize_macroDefinition();
}

static void parser_processNativeMethodAnnotations(char** pszLib, char** pszMacroCName, char** pszSignature) {
	*pszLib = 0;
	*pszMacroCName = 0;
	*pszSignature = 0;
	ANNOTATION* pAnnotation = _currentMethodAnnotations;
	while(pAnnotation) {
		if (strcmp("@Method", pAnnotation->a_name) == 0) {
			*pszLib = (char*)hashmap_get(pAnnotation->a_values, "lib");
			*pszMacroCName = (char*)hashmap_get(pAnnotation->a_values, "name");
			*pszSignature = (char*)hashmap_get(pAnnotation->a_values, "signature");
		}
		pAnnotation = pAnnotation->a_next;
	}
}

static PKS_VALUE_TYPE parser_pushFieldIndexWithError(PKS_VALUE_TYPE t, const char* pszFieldName) {
	int tProp;
	PKS_VALUE_TYPE tType;
	int nIndex = types_indexForProperty(t, pszFieldName, &tProp, &tType);
	if (nIndex < 0) {
		yyerror("Unknown field '%s' reference of type %s", pszFieldName, types_nameFor(t));
	} else {
		YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue = nIndex});
	}
	return tType;
}

static int parser_resetIfDependencies() {
	if (_compilerConfiguration->cb_numberOfDependencies != arraylist_size(_compilerConfiguration->cb_dependencies)) {
		_compilerConfiguration->cb_postponed = 1;
		yyrequire(_compilerConfiguration->cb_source);
		parser_switchToBuffer(-1);
		return 1;
	}
	return 0;
}

%}

%%

file_structure: {
				init_header();
			}
			namespace prerequisites {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
			global_declarations {
				finalize_header();
			}
			header_delimiter 
			macro_definitions

header_delimiter:
			| '!' header_delimiter 

macro_definitions: 
			| macro_definitions annotations macro_definition


namespace:  {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
			| T_NAMESPACE T_IDENT ';' {
				define_namespace($2.ident.s);
				freeident(&$2.ident);
			}
			| T_NAMESPACE T_STRING ';' {
				define_namespace($2.ident.s);
				freeident(&$2.ident);
			}

prerequisites:
			| prerequisites require

require:	T_REQUIRE T_STRING ';' {
				yyrequire($2.ident.s);
				freeident(&$2.ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}

global_declarations:
			| global_declarations annotations native_function_definition ';'
			| global_declarations constants ';'
			| global_declarations global_var ';' 
			| global_declarations T_TYPEDEF typedef ';'
			| global_declarations T_STATIC { 
				_bInHeaderDeclaration = FALSE; 
				init_anonymousContext();
			} block { 
				_bInHeaderDeclaration = TRUE; 
				finalize_anonymousContext();
			} 

typedef:	enum_definition
			| struct_definition
			| native_type_definition
			| union_type_definition

struct_definition: T_STRUCT { parser_startTypeDescriptor(tc_struct); } '{' struct_element_definitions '}' typedef_identifier

enum_definition: T_ENUM { parser_startTypeDescriptor(tc_enum); } '{' enum_value_definitions '}' typedef_identifier

native_type_definition: T_NATIVE { parser_startTypeDescriptor(tc_struct); } typedef_identifier

typedef_identifier: T_IDENT {
				parser_finalizeTypeDescriptor($1.ident.s);
			}
			|
			T_TYPE_IDENTIFIER {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor($1.ident.type)));
			}

union_type_definition: { parser_startTypeDescriptor(tc_union); } union_types T_ASSIGN typedef_identifier 

union_types: type_name {
				parser_addUnionType($1.ident.type);
			}
			| union_types '|' type_name {
				parser_addUnionType($3.ident.type);
			}

struct_element_definitions: struct_element
			| struct_element struct_element_definitions

struct_element: type_name variable_identifier ';' {
				parser_addTypeElementSpecification($2.ident.s, (long)$1.payload.num, $1.ident.type);
			}

enum_value_definitions: 
			| enum_values

enum_values: enum_value
			| enum_value ',' enum_values

enum_value:	T_IDENT opt_enum_assignment {
				parser_addTypeElementSpecification($1.ident.s, (long)$2.payload.num, PKS_VT_NUMBER);
			}

constant_integer_expression: T_NUM {
				$$.payload.num = $1.payload.num;
			}
			| T_IDENT {
				$$.payload.num = parser_getTypeProperty($1.ident.s);
				freeident(&$1.ident);
			}
			| '-' constant_integer_expression {
				$$.payload.num = -$2.payload.num;
			}
			| constant_integer_expression T_SHIFT_LEFT constant_integer_expression {
				$$.payload.num = $1.payload.num << $3.payload.num;
			}
			| constant_integer_expression '+' constant_integer_expression {
				$$.payload.num = $1.payload.num + $3.payload.num;
			}
			| constant_integer_expression '|' constant_integer_expression {
				$$.payload.num = $1.payload.num | $3.payload.num;
			}
			| constant_integer_expression '-' constant_integer_expression {
				$$.payload.num = $1.payload.num - $3.payload.num;
			}
			| constant_integer_expression T_SHIFT_RIGHT constant_integer_expression {
				$$.payload.num = $1.payload.num >> $3.payload.num;
			}
			| '(' constant_integer_expression ')'	
			{ 
				$$.payload.num = $2.payload.num; 
			}

opt_enum_assignment: {
				$$.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
			| T_ASSIGN constant_integer_expression {
				$$.payload.num = $2.payload.num;
			}

scope:		{ $$.ident.scope = MS_GLOBAL; }
			| T_STATIC { $$.ident.scope = MS_LOCAL; }
			
/*-- CONSTANTS --------------------------------------------------*/

constants:	T_CONST constant_list

constant_list:
			constdef
			| constant_list ',' constdef

constdef:	{ _bDefiningConst = 1; } variable_identifier T_ASSIGN constant_literal { _bDefiningConst = 0; } 
			{
				if ($2.ident.s != 0) {
					compiler_addCrossReference(_compilerConfiguration, $2.ident.s, yylineno, TK_CONSTANT);
					sym_createSymbol(_currentIdentifierContext, $2.ident.s,
						S_CONSTANT, $4.payload.v.type, $4.payload.v.data, 0);
					freeident(&$2.ident);
				}
				BOOL bString = ($4.payload.v.type == PKS_VT_STRING);
				if (bString) {
					freeitem(&$4.payload.v.data.string);
				}
			}

constant_literal:
			simple_literal { 
				$$.payload = $1.payload; 
			}
			| T_STRING	{
				$$.payload.v.data.string = $1.ident.s;
				$$.payload.v.type = PKS_VT_STRING;
			}

variable_identifier:	
			T_IDENT {
				$$.ident = $1.ident; 
				$$.payload.heapIndex = _localVariableIndex;
				$$.ident.isLocalVar = !_bInHeader;
			}
			| T_VARIABLE {
				yyerror("Illegal redefinition of variable %s.", $1.ident.s);
				freeident(&$1.ident);
				$$.ident.s = NULL;
				$$.ident.stringIsAlloced = 0;
			}
			| T_NUM {
				$$.ident = $1.ident;
				$$.ident.s = NULL;
				$$.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
			| T_STRING {
				$$.ident = $1.ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}

variable_reference:	
			T_VARIABLE	{	
				$$.ident = $1.ident; 
			}
			| T_IDENT	{   
				yyerror("Using undeclared variable %s", $1.ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, $1.ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&$1.ident);
			}

/*-- MACROS -----------------------------------------------------*/

macro_declaration: T_IDENT {
				$$.ident = $1.ident;
			}
			| T_FUNC {
				yyerror("Illegal attempt to redefine native method");
				$$.ident.s = 0;
				$$.ident.stringIsAlloced = 0;
			}

macro_type:	scope T_VOID {
				$$.ident.scope = $1.ident.scope;
				$$.ident.arraySize = 0;
				$$.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
			| 
			scope type_name {
				$$.ident.type = $2.ident.type;
				$$.ident.scope = $1.ident.scope;
				$$.ident.arraySize = $2.ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod($2.ident.type);
				}
			}

macrostart: macro_type macro_declaration '(' argument_list ')' optional_description 
			{	$$.ident = $2.ident;
				$$.ident.scope = $1.ident.scope;
				$$.ident.type = $1.ident.type;
				compiler_addCrossReference(_compilerConfiguration, $2.ident.s, yylineno, TK_FUNCTION);
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
			
global_var: scope var_decl

var_decl:	type_name variable_identifier assignment_expression {
				parser_defineVariable($2.ident.s, $1.ident.type, 0, $1.ident.arraySize);
				parser_emitAssignment(&$2.ident, $2.payload.heapIndex);
				freeident(&$2.ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				$$.ident.type = $1.ident.type;
			} | type_name variable_identifier {
				parser_defineVariable($2.ident.s, $1.ident.type, 0, $1.ident.arraySize);
				freeident(&$2.ident);
				$$.ident.type = $1.ident.type;
			}

optional_description:
			|
			T_STRING {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&$1.ident);
			}

argument_list:
			| non_empty_arguments

non_empty_arguments:
			argument_declaration
			|
			non_empty_arguments ',' argument_declaration

parameter_list:
			| non_empty_parameters

non_empty_parameters: parameter
			| non_empty_parameters ',' parameter
			| error {
				yyerror("illegal parameters for method call");
			}

type_name_optional: type_name {
				$$.ident.type = $1.ident.type;
				$$.ident.isOptional = 0;
			}
			| type_name '?' {
				$$.ident.type = $1.ident.type;
				$$.ident.isOptional = 1;
			}

argument_declaration: type_name_optional variable_identifier optional_default_arg_value {
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam($1.ident.type, $2.ident.s, $1.ident.isOptional);
					if (typesAreAssignmentIncompatible($1.ident.type, $3.ident.type)) {
						yywarning("Incompatible default value of type %s for argument of type %s", types_nameFor($3.ident.type), types_nameFor($1.ident.type));
					}
				} else {
					sym_createSymbol(_currentIdentifierContext, $2.ident.s, S_METHOD_ARGUMENT, $1.ident.type, (GENERIC_DATA) {_nparam}, _localVariableIndex);
					bytecode_defineVariable(_currentBytecodeBuffer, $2.ident.s,C_DEFINE_PARAMETER, $1.ident.type,_nparam, _localVariableIndex++);
				}
				freeident(&$2.ident);
				BOOL bString = ($3.payload.v.type == PKS_VT_STRING);
				if (bString) {
					freeitem(&$3.payload.v.data.string);
				}
				_nparam++;
			} | T_ELLIPSIS { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam($1.ident.type, "...",  1);
				}
			}

optional_default_arg_value: {
				$$.payload.v.type = PKS_VT_AUTO;
				$$.ident.stringIsAlloced = 0;
				$$.ident.type = PKS_VT_AUTO;
			}
			|
			T_ASSIGN constant_literal {
				$$.payload = $2.payload;
				$$.ident = $2.ident;
			}

annotations:
			| annotation annotations

annotation: T_ANNOTATION {
				start_annotation(_strdup($1.ident.s));
				freeident(&$1.ident);
			} '(' annotation_values ')' 

annotation_value: T_IDENT T_ASSIGN T_STRING {
				parser_defineAnnotationValue($1.ident.s, $3.ident.s);
			} | T_IDENT {
				parser_defineAnnotationValue($1.ident.s, _strdup("true"));
			} | T_STRING {
				parser_defineAnnotationValue(_strdup("value"), $1.ident.s);
			}

annotation_values: 
				| annotation_value
				| annotation_value ',' annotation_values

native_function_definition: 
				T_NATIVE {
					init_native();
				} macrostart {
					char* pszLib;
					char* pszMacroCName;
					char* pszSignature;
					parser_processNativeMethodAnnotations(&pszLib, &pszMacroCName, &pszSignature);
					char* pszArgs = stringbuf_getString(_nativeMethodArgs);
					if (!pszMacroCName) {
						pszMacroCName = $3.ident.s;
					}
					// register right away as well, so we can use it.
					if (!pszLib) {
						pszLib = "PKSEDIT";
					}
					if (function_registerNativeFunctionWithHandler(pszMacroCName, $3.ident.s, pszLib, pszSignature, stringbuf_getString(_yyCurrentComment), pszArgs, yyerror)) {
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszMacroCName});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=$3.ident.s});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszLib});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszSignature});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=stringbuf_getString(_yyCurrentComment)});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszArgs});
						_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
								C_0FUNC, (GENERIC_DATA){ FUNC_RegisterNative}, 6);
					}
					compiler_addCrossReference(_compilerConfiguration, pszMacroCName, yylineno, TK_FUNCTION);
					freeident(&$3.ident);
					finalize_native();
				} | error {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}

macro_definition: { init_macroDefinition(); } 
				macrostart block {
				parser_finalizeMacroDefinition(&$2);
			} 

var_decls:
			| var_decls var_decl ';' 

statement: ';'
			| call_expression ';' { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
			| assignment ';' { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
			| if_expression { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
			| while_expression { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
			| for_loop_expression { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
			| switch_expression { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
			| break
			| continue
			| return_expression 
			| goto_expression ';'
			| block { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
			| increment_expression ';' { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
			| label
			| var_decl 
			| error ';' {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}

assignment: variable_reference assignment_expression {
				if (typesAreAssignmentIncompatible($1.ident.type, $2.ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor($2.ident.type), types_nameFor($1.ident.type));
				}
				parser_emitAssignment(&$1.ident, $1.payload.heapIndex);
			}
			|
			assignment_target '.' T_IDENT {
				_assignedSlotType = parser_pushFieldIndexWithError($1.ident.type, $3.ident.s);
			} assignment_expression[expr] {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
				if (typesAreAssignmentIncompatible(_assignedSlotType, $expr.ident.type)) {
					yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor($expr.ident.type), $3.ident.s, types_nameFor(_assignedSlotType));
				}
				freeident(&$3.ident);
			}
			|
			assignment_target '[' binary_expression ']' assignment_expression {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			} 
			| shorthand_assignment

shorthand_assignment:
			variable_reference {
				parser_emitPushVariable(&$1.ident, $1.payload.heapIndex);
				$$.ident.type = $1.ident.type;
			} shorthand_assignment_operator expression {
				YY_EMIT(C_BINOP, (GENERIC_DATA){$3.payload.binop});
				parser_emitAssignment(&$1.ident, $1.payload.heapIndex);
			}

assignment_target: variable_reference {
				parser_emitPushVariable(&$1.ident, $1.payload.heapIndex);
				$$.ident.type = $1.ident.type;
			}

shorthand_assignment_operator: 
			T_SH_ASSIGN_MULT { $$.payload.binop = BIN_MUL; }
			| T_SH_ASSIGN_DIV { $$.payload.binop = BIN_DIV; }
			| T_SH_ASSIGN_MOD { $$.payload.binop = BIN_MOD; }
			| T_SH_ASSIGN_PLUS { $$.payload.binop = BIN_ADD; }
			| T_SH_ASSIGN_MINUS { $$.payload.binop = BIN_SUB; }

assignment_expression:	T_ASSIGN expression	{ 
				$$.payload.v = $2.payload.v;
				$$.ident.type = $2.ident.type;
			}

expression: binary_expression { 
				$$.payload.v = $1.payload.v;
				$$.ident.type = $1.ident.type;
			}
			| range_expression { 
				$$.payload.v = $1.payload.v; 
				$$.ident.type = PKS_VT_RANGE;
			}

range_expression:
			binary_expression T_DOTDOT binary_expression { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); } range_increment

range_increment:
			| T_DOTDOT binary_expression { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }

minusminus_plusplus:
			T_MINUSMINUS { $$.payload.num = -1; }
			| T_PLUSPLUS { $$.payload.num = 1; }

increment_expression: 
			variable_reference minusminus_plusplus { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, $1.ident.s, $1.payload.heapIndex, $1.ident.isLocalVar, (int)$2.payload.num);
				$$.ident.type = $1.ident.type;
			}

simple_term: primary_expression { 
				$$.payload.v = $1.payload.v;
				$$.ident.type = $1.ident.type;
			}
			| call_expression {
				$$.ident.type = $1.ident.type;
			}
			| constructor_expression {
				$$.ident.type = $1.ident.type;
			}

constructor_expression: T_NEW T_TYPE_IDENTIFIER {
				_currentStructConstructorType = $2.ident.type;
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){_currentStructConstructorType});
				$$.ident.type = _currentStructConstructorType;
			} '(' constructor_arguments ')'

constructor_arguments: 
			| non_empty_constructor_args

non_empty_constructor_args:
			constructor_argument
			| non_empty_constructor_args ',' constructor_argument

constructor_argument: T_IDENT ':' {
					_assignedSlotType = parser_pushFieldIndexWithError(_currentStructConstructorType, $1.ident.s);
				} expression[expr] {
					_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
					if (typesAreAssignmentIncompatible(_assignedSlotType, $expr.ident.type)) {
						yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor($expr.ident.type), $1.ident.s, 
						types_nameFor(_assignedSlotType));
					}
					freeident(&$1.ident);
				}

type_cast:	'(' type_name ')'	{	
				$$.ident.type = $2.ident.type;
				$$.ident.arraySize = $2.ident.arraySize;
			}

unary_expression:  '!' binary_expression { $$.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				$$.ident.type = $1.ident.type;
			}
			| type_cast expression {
				$$.ident.type = $1.ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, $1.ident.type);
			}
			| '~' binary_expression { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); $$.ident.type = $2.ident.type; }
			| '+' binary_expression { $$.payload.v = $2.payload.v; $$.ident.type = $2.ident.type; }
			| '-' binary_expression { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &$2.payload.v, -1);
				$$.ident.type = $2.ident.type;
			}

sub_expression: simple_term {
				$$.payload.v = $1.payload.v;
				$$.ident.type = $1.ident.type;
			}
			| '(' binary_expression ')' {
				$$.payload.v = $2.payload.v;
				$$.ident.type = $2.ident.type;
			}

postfix_expression:
			simple_term { $$.ident.type = $1.ident.type;}
			| binary_expression '[' expression ']' { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				$$.ident.type = PKS_VT_AUTO;
			}
			|
			binary_expression '.' T_IDENT {
				$$.ident.type = parser_pushFieldIndexWithError($1.ident.type, $3.ident.s);
				freeident(&$3.ident);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}

binary_expression:
			postfix_expression {
				$$.ident.type = $1.ident.type;
			}
			| unary_expression {
				$$.ident.type = $1.ident.type;
			}
			| binary_expression '~' binary_expression   { 
				$$.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); 
			}
			| binary_expression T_NMATCH binary_expression   { 
				$$.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); 
			}
			| bit_expression { $$.ident.type = $1.ident.type; }
			| multiplicative_expression { $$.ident.type = $1.ident.type; }
			| additive_expression { $$.ident.type = $1.ident.type; }
			| equality_expression { $$.ident.type = PKS_VT_BOOLEAN; }
			| relational_expression { $$.ident.type = PKS_VT_BOOLEAN; }
			| shift_expression { $$.ident.type = $1.ident.type; }
			| logical_expression { $$.ident.type = PKS_VT_BOOLEAN; }
			| '(' binary_expression ')'	{ $$.payload.v = $2.payload.v; $$.ident.type = $2.ident.type; }
			| ternary_expression { 
				$$.payload.v = $1.payload.v; 
				$$.ident.type = $1.ident.type;
			}
			| variable_reference assignment_expression {
				parser_emitAssignment(&$1.ident, $1.payload.heapIndex);
				$$.ident.type = $1.ident.type;
			}

logical_expression:
			binary_expression T_AND {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				$$.payload.num = _shortcutJumpLevel++;
			} binary_expression { 
				$$.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)$3.payload.num);
			}
			| binary_expression T_OR {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				$$.payload.num = _shortcutJumpLevel++;
			} binary_expression { 
				$$.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)$3.payload.num);
			}

bit_expression:
			binary_expression '&' binary_expression 	{ 
				$$.ident.type = $1.ident.type;
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); 
			}
			| binary_expression '|' binary_expression 	{ 
				$$.ident.type = $1.ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); 
			}
			| binary_expression '^' binary_expression 	{ 
				$$.ident.type = $1.ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); 
			}

relational_expression:
			binary_expression '<' binary_expression { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
			| binary_expression '>' binary_expression { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
			| binary_expression T_LE binary_expression { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
			| binary_expression T_GE binary_expression { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }

equality_expression:
			binary_expression T_EQ binary_expression { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
			| binary_expression T_NE binary_expression { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }

shift_expression: 
			binary_expression T_SHIFT_LEFT binary_expression 	{ $$.ident.type = $1.ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
			| binary_expression T_SHIFT_RIGHT binary_expression { $$.ident.type = $1.ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }

additive_expression: 
			binary_expression '-' binary_expression 	{ 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); 
			}
			| binary_expression '+' binary_expression 	{ YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }

multiplicative_expression:
			binary_expression '/' binary_expression 	{ $$.ident.type = $1.ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
			| binary_expression T_POWER_TO binary_expression { $$.ident.type = $1.ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
			| binary_expression '%' binary_expression 	{ YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
			| binary_expression '*' binary_expression 	{ 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				$$.ident.type = PKS_VT_AUTO;
			}

/*----- conditions ------------------------------------------*/

condition:	'(' binary_expression ')'
			| '(' binary_expression {
				yyerror("Missing closing parenthesis )");
			}

primary_expression:		
			T_VARIABLE {
				parser_emitPushVariable(&$1.ident, $1.payload.heapIndex);
				$$.ident.type = $1.ident.type;
			}
			| string {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=$1.ident.s});
				$$.ident.type = PKS_VT_STRING;
				freeident(&$1.ident);
			}
			| simple_literal {	$$.ident.type = $1.ident.type;	}
			| T_IDENT {
				yyerror("Undefined identifier %s", $1.ident.s);
				parser_emitPushVariable(&$1.ident, $1.payload.heapIndex);
				freeident(&$1.ident);
				$$.ident.type = PKS_VT_STRING;  
			}

string:		T_STRING {	$$.ident = $1.ident; }
			| string T_STRING { 
				if (($$.ident.s = malloc(strlen($1.ident.s)+strlen($2.ident.s)+1)) != 0) {
					strcat(strcpy($$.ident.s,$1.ident.s),$2.ident.s);
					freeident(&$1.ident);
					freeident(&$2.ident);
				} else {
					yyerror("String too long: buffer overflow");
					freeident(&$1.ident);
					$$.ident = $2.ident;
				}
			}

break:		T_BREAK opt_num ';'
			{	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)$2.payload.num,BRA_ALWAYS); }

continue:	T_CONTINUE opt_num ';' {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)$2.payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)$2.payload.num,BRA_ALWAYS); 
			}

return_expression: 
			T_RETURN ';' {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			} |
			T_RETURN expression ';' {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}

opt_num	: 	{	$$.payload.num = 1;	}
			| T_NUM	{	$$.payload.num = $1.payload.num; }

case_clauses:
			| case_clause case_clauses

case_clause: case_selector stmntlist

case_selector: T_CASE case_condition ':' 
			|
			T_DEFAULT ':' {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}

case_condition:
			integer_literal {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=$1.payload.v.data.longValue});
			}
			| T_STRING {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=$1.ident.s});
			}
			| T_NUM T_DOTDOT T_NUM {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=$1.payload.num, .range.r_end=$3.payload.num});
			}

label:		T_IDENT ':' {
				bytecode_createBranchLabel(_currentBytecodeBuffer, $1.ident.s);
				freeident(&$1.ident);
			}

goto_expression:
			T_GOTO T_IDENT {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction($2.ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&$2.ident);
			}

switch_expression:		
			T_SWITCH  '(' expression ')' 
			{
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
			'{' case_clauses '}'
			{
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}

for_loop_expression:
			T_FOR for_clause {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			} local_block {
				if ($2.ident.s && $2.ident.stringIsAlloced) {
					sym_remove(_currentIdentifierContext, $2.ident.s);
					freeident(&$2.ident);
				}
				parser_flushBuffer(_breaklevel);
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}

for_increment: increment_expression
			| shorthand_assignment

for_to_clause: '(' opt_for_initializer {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			} ';' binary_expression ';' {
				parser_switchToBuffer(_breaklevel+1);
			} for_increment {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			} ')' {
				$$.ident = $2.ident;
			}

opt_for_initializer:
			| type_name variable_identifier {
				parser_defineVariable($2.ident.s, $1.ident.type, (intptr_t)0, $1.ident.arraySize);
			} assignment_expression {
				$$.ident = $2.ident;
			}

for_clause:	for_to_clause {
				$$.ident = $1.ident;
			}
			| in_clause {
				$$.ident = $1.ident;
			}
			| error {
				$$.ident.s = 0;
				$$.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}

in_clause_begin: type_name variable_identifier {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable($2.ident.s, $1.ident.type, (intptr_t)0, $1.ident.arraySize);
				$$.ident = $2.ident;
				$$.ident.type = $1.ident.type;
			} 
			|
			T_VARIABLE {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, $1.ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				$$.ident = $1.ident;
			}

in_clause:	'(' in_clause_begin ':' expression ')' {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				$$.ident = $2.ident;
			}

while_expression:
			T_WHILE {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			} condition {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			} local_block {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}

local_block: 
		statement
		|
		'{' stmntlist '}'

block:		'{' var_decls stmntlist '}'

if_expression:
			T_IF condition {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			} local_block {
				_iflevel--;
			} else_clause {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}

ternary_expression: sub_expression {
				if ($1.ident.type != PKS_VT_BOOLEAN && $1.ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor($1.ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			} '?' sub_expression {
				_iflevel--;
			} ':' {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			} sub_expression[second] {
				$$.ident.type = $second.ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}

else_clause: {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
			| T_ELSE {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
			local_block

stmntlist:	
			| statement stmntlist

closing_paren: ')'
			| error {
				yyerror("Missing closing parenthesis )");
				yyerrok;
			}

call_expression: T_FUNC '(' {
				// Native call
				_currentNativeMethodCalled = $1.payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				$$.payload.funcp = $1.payload.funcp;
			} parameter_list closing_paren {
			     int nParams = *_currentFunctionCallParamIndexP;
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction($1.payload.funcp)}, 
						nParams);
                API_SIGNATURE signature = function_getSignature($1.payload.funcp);
				if (signature.as_maxParameters < nParams || signature.as_minParameters > nParams) {
					yyerror("Function %s expects between %d and %d parameters, but got %d.", 
						((NATIVE_FUNCTION*)$1.payload.funcp)->nf_name, signature.as_minParameters, signature.as_maxParameters, nParams);
				}
				_currentFunctionCallParamIndexP--;
				_currentNativeMethodCalled = 0;
				PARAMETER_TYPE_DESCRIPTOR* descriptor = signature.as_returnType;
				$$.ident.type = descriptor ? descriptor->pt_valueType : PKS_VT_AUTO;
				$$.ident.isOptional = descriptor ? descriptor->pt_isOptional : 0;
			}
			| function_id_or_pointer '(' {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				$$.payload.funcp = 0;
			} parameter_list closing_paren {
				if ($1.ident.operation == C_MACRO_REF_LOCAL) {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, $1.ident.operation,
						(GENERIC_DATA){.intValue = $1.payload.heapIndex}, *_currentFunctionCallParamIndexP);
				} else {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, $1.ident.operation,(GENERIC_DATA){.string = $1.ident.s}, *_currentFunctionCallParamIndexP);
					freeident(&$1.ident);
				}
				_currentFunctionCallParamIndexP--;
				$$.ident.type = $1.ident.type;
			}
			| array_constructor {
				$$.ident.type = $1.ident.type;
			}
			| map_constructor {
				$$.ident.type = PKS_VT_MAP;
			}

array_constructor: '[' {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				$$.payload.funcp = &_functionTable[FUNC_CreateArray];
			} parameter_list ']' {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}

map_constructor: '{' {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		$$.payload.funcp = &_functionTable[FUNC_CreateMap];
	} map_associates '}' {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}

map_associates:
			map_associate
			|
			map_associates ',' map_associate

map_associate:
			T_STRING ':' { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=$1.ident.s});
				$$.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&$1.ident);
				(*_currentFunctionCallParamIndexP) += 2;
			} primary_expression

function_id_or_pointer:
			'*' variable_reference {
				$$.ident.operation =  $2.ident.isLocalVar ? C_MACRO_REF_LOCAL : C_MACRO_REF;
				if ($2.ident.isLocalVar) {
					$$.payload.heapIndex = $2.payload.heapIndex;
				} else {
					$$.ident = $2.ident;
				}
				// cannot tell yet.
				$$.ident.type = PKS_VT_AUTO;
			}
			|
			T_IDENT {
				$$.ident = $1.ident;
				$$.ident.operation = C_MACRO;
				$$.ident.type = macro_getReturnTypeOf($1.ident.s);
			}

parameter:	expression { $$.ident.type = $1.ident.type; (*_currentFunctionCallParamIndexP)++; }
			| T_ELLIPSIS expression { 
				$$.ident.type = $2.ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}

type_name:   T_TYPE_IDENTIFIER {
				$$.ident.type = $1.ident.type;
				$$.ident.arraySize = 0;
			}
			| T_TYPE_IDENTIFIER array_size	{	
				$$.ident.type = PKS_VT_OBJECT_ARRAY;
				$$.ident.arraySize = $2.ident.arraySize;
			}

array_size: '[' ']'
			| '[' T_NUM ']' {
				$$.ident.arraySize = (int)$2.payload.num;
			}

boolean_literal: T_TRUE {
			$$.payload.v.type = PKS_VT_BOOLEAN; 
			$$.payload.v.data.booleanValue = 1;
		} | T_FALSE {
			$$.payload.v.type = PKS_VT_BOOLEAN; 
			$$.payload.v.data.booleanValue = 0;
		}

null_literal: T_NULL {
			$$.payload.v.type = PKS_VT_NIL; 
			$$.payload.v.data.booleanValue = 0;
		}

float_literal: T_FLOATING_POINT_NUMBER {
			$$.payload.v.type = PKS_VT_FLOAT; 
			$$.payload.v.data.doubleValue = $1.payload.v.data.doubleValue;
		}

integer_literal: T_NUM {
			$$.payload.v.type = PKS_VT_NUMBER; 
			$$.payload.v.data.longValue  = $1.payload.num;
		} 

character_literal: T_CHARACTER {
				$$.ident.type = PKS_VT_CHAR; 
				$$.payload.v.type = PKS_VT_CHAR;
				$$.payload.v.data.uchar = (char)$1.payload.num;
			}

simple_literal:	integer_literal { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction($1.payload.v.data.longValue);
				} else {
					$$.payload = $1.payload;
				}
				$$.ident.type = PKS_VT_NUMBER;
			}
			| float_literal { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, $1.payload.v.data);
				} else {
					$$.payload = $1.payload;
				}
				$$.ident.type = PKS_VT_FLOAT;
			}
			| character_literal { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, $1.payload.v.data);
				} else {
					$$.payload = $1.payload;
				}
				$$.ident.type = PKS_VT_CHAR;
			}
			| null_literal { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, $1.payload.v.data);
				} else {
					$$.payload = $1.payload;
				}
				$$.ident.type = PKS_VT_NIL;
			}
			| boolean_literal { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, $1.payload.v.data);
				} else {
					$$.payload = $1.payload;
				}
				$$.ident.type = PKS_VT_BOOLEAN;
			}
%%

/**
 * bytecode_emitPushParameterInstruction()
 * Special processing when pushing integer literals: if the integer literal is pushed as 
 * parameter of a native function and this is form-related native function push a special
 * byte code as a marker.
 */
static void bytecode_emitPushParameterInstruction(long long lValue)
{
	// will be optimized by the ByteCode emitter to emit space-saving codes like PUSH_SMALL_INT etc...
	int opCode = C_PUSH_LONG_LITERAL;
	if (_currentNativeMethodCalled && function_parameterIsFormStart(_currentNativeMethodCalled,*_currentFunctionCallParamIndexP+1)) {
		opCode = C_FORM_START;
	}
	YY_EMIT(opCode, (GENERIC_DATA){.longValue = lValue});
}

/*---------------------------------*/
/* YYtrace()					*/
/*---------------------------------*/
#ifdef YYDEBUG
void YYtrace(char *fmt, ...)
{	va_list ap;
	static FILE *fp;

	if (fp == 0 && (fp = fopen("O:\\PROT","w")) == 0)
		return;
	va_start(ap, fmt);
	vfprintf(fp,fmt,ap);
	va_end(ap);
	fflush(fp);
}
#endif

/*---------------------------------*/
/* freeident()					*/
/*---------------------------------*/
static void freeident(YYIDENT *pIdent) {
	if (pIdent->stringIsAlloced) {
		free(pIdent->s);
		pIdent->s = 0;
		pIdent->stringIsAlloced = FALSE;
	}
}


/*---------------------------------*/
/* freeitem()					*/
/*---------------------------------*/
static void freeitem(char **p) {
	if (*p) {
		free(*p);
		*p = 0;
	}
}


static void destroy_bytecodeBuffer(int nStart) {
	for (int i = nStart; i < DIM(_buffers); i++) {
		if (_buffers[i].bb_start) {
			free(_buffers[i].bb_start);
			_buffers[i].bb_start = 0;
			_buffers[i].bb_end = 0;
		}
	}
}

static void init_header() {
	init_bytecodeBuffer(-1);
	_compilerConfiguration->cb_numberOfDependencies = (int)arraylist_size(_compilerConfiguration->cb_dependencies);
	if (_typeNames != NULL) {
		hashmap_destroySet(_typeNames);
		_typeNames = 0;
	}
}

static void init_native() {
	parser_switchToBuffer(-1);
	_bInNativeDefinition = 1;
}

static void finalize_native() {
	_bInNativeDefinition = 0;
	destroy_annotations();
	if (_nativeMethodArgs) {
		stringbuf_destroy(_nativeMethodArgs);
		_nativeMethodArgs = 0;
	}
}

static void finalize_header() {
	parser_switchToBuffer(-1);
	if (_compilerConfiguration->cb_generateByteCode) {
		macro_defineNamespaceInitializer(_currentNamespaceIndex, _currentBytecodeBuffer->bb_start, _currentBytecodeBuffer->bb_current - _currentBytecodeBuffer->bb_start);
	}
	destroy_bytecodeBuffer(0);
	if (_typeNames != NULL) {
		hashmap_destroySet(_typeNames);
		_typeNames = 0;
	}
}

#if 0
/*---------------------------------*/
/* main()						*/
/*---------------------------------*/
main(int ac, char **av)
{

	av = av;
	ac = ac;

	printf("yyparse ret == %d\n",yyparse());
	return 0;
}
#endif

