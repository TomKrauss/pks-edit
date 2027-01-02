/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "Parser.y"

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
#line 43 "Parser.y"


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


#line 587 "parser.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_T_NAMESPACE = 3,                /* T_NAMESPACE  */
  YYSYMBOL_T_TYPEDEF = 4,                  /* T_TYPEDEF  */
  YYSYMBOL_T_ENUM = 5,                     /* T_ENUM  */
  YYSYMBOL_T_STRUCT = 6,                   /* T_STRUCT  */
  YYSYMBOL_T_REQUIRE = 7,                  /* T_REQUIRE  */
  YYSYMBOL_T_FOR = 8,                      /* T_FOR  */
  YYSYMBOL_T_ANNOTATION = 9,               /* T_ANNOTATION  */
  YYSYMBOL_T_NATIVE = 10,                  /* T_NATIVE  */
  YYSYMBOL_T_NEW = 11,                     /* T_NEW  */
  YYSYMBOL_T_STATIC = 12,                  /* T_STATIC  */
  YYSYMBOL_T_VOID = 13,                    /* T_VOID  */
  YYSYMBOL_T_TYPE_IDENTIFIER = 14,         /* T_TYPE_IDENTIFIER  */
  YYSYMBOL_T_ELLIPSIS = 15,                /* T_ELLIPSIS  */
  YYSYMBOL_T_IDENT = 16,                   /* T_IDENT  */
  YYSYMBOL_T_NUM = 17,                     /* T_NUM  */
  YYSYMBOL_T_FLOATING_POINT_NUMBER = 18,   /* T_FLOATING_POINT_NUMBER  */
  YYSYMBOL_T_STRING = 19,                  /* T_STRING  */
  YYSYMBOL_T_CHARACTER = 20,               /* T_CHARACTER  */
  YYSYMBOL_T_CONST = 21,                   /* T_CONST  */
  YYSYMBOL_T_TRUE = 22,                    /* T_TRUE  */
  YYSYMBOL_T_FALSE = 23,                   /* T_FALSE  */
  YYSYMBOL_T_NULL = 24,                    /* T_NULL  */
  YYSYMBOL_T_FUNC = 25,                    /* T_FUNC  */
  YYSYMBOL_T_DOTDOT = 26,                  /* T_DOTDOT  */
  YYSYMBOL_T_PLUSPLUS = 27,                /* T_PLUSPLUS  */
  YYSYMBOL_T_MINUSMINUS = 28,              /* T_MINUSMINUS  */
  YYSYMBOL_T_IF = 29,                      /* T_IF  */
  YYSYMBOL_T_ELSE = 30,                    /* T_ELSE  */
  YYSYMBOL_T_WHILE = 31,                   /* T_WHILE  */
  YYSYMBOL_T_GOTO = 32,                    /* T_GOTO  */
  YYSYMBOL_T_SH_ASSIGN_PLUS = 33,          /* T_SH_ASSIGN_PLUS  */
  YYSYMBOL_T_SH_ASSIGN_MINUS = 34,         /* T_SH_ASSIGN_MINUS  */
  YYSYMBOL_T_SH_ASSIGN_MULT = 35,          /* T_SH_ASSIGN_MULT  */
  YYSYMBOL_T_SH_ASSIGN_DIV = 36,           /* T_SH_ASSIGN_DIV  */
  YYSYMBOL_T_SH_ASSIGN_MOD = 37,           /* T_SH_ASSIGN_MOD  */
  YYSYMBOL_T_SWITCH = 38,                  /* T_SWITCH  */
  YYSYMBOL_T_CASE = 39,                    /* T_CASE  */
  YYSYMBOL_T_DEFAULT = 40,                 /* T_DEFAULT  */
  YYSYMBOL_T_BREAK = 41,                   /* T_BREAK  */
  YYSYMBOL_T_CONTINUE = 42,                /* T_CONTINUE  */
  YYSYMBOL_T_RETURN = 43,                  /* T_RETURN  */
  YYSYMBOL_T_VARIABLE = 44,                /* T_VARIABLE  */
  YYSYMBOL_T_NMATCH = 45,                  /* T_NMATCH  */
  YYSYMBOL_T_ASSIGN = 46,                  /* T_ASSIGN  */
  YYSYMBOL_T_NE = 47,                      /* T_NE  */
  YYSYMBOL_T_EQ = 48,                      /* T_EQ  */
  YYSYMBOL_T_SHIFT_LEFT = 49,              /* T_SHIFT_LEFT  */
  YYSYMBOL_T_SHIFT_RIGHT = 50,             /* T_SHIFT_RIGHT  */
  YYSYMBOL_T_OR = 51,                      /* T_OR  */
  YYSYMBOL_T_AND = 52,                     /* T_AND  */
  YYSYMBOL_T_LE = 53,                      /* T_LE  */
  YYSYMBOL_T_GE = 54,                      /* T_GE  */
  YYSYMBOL_T_POWER_TO = 55,                /* T_POWER_TO  */
  YYSYMBOL_56_ = 56,                       /* '&'  */
  YYSYMBOL_57_ = 57,                       /* '|'  */
  YYSYMBOL_58_ = 58,                       /* '^'  */
  YYSYMBOL_59_ = 59,                       /* '!'  */
  YYSYMBOL_60_ = 60,                       /* '~'  */
  YYSYMBOL_61_ = 61,                       /* '<'  */
  YYSYMBOL_62_ = 62,                       /* '>'  */
  YYSYMBOL_63_ = 63,                       /* '+'  */
  YYSYMBOL_64_ = 64,                       /* '-'  */
  YYSYMBOL_65_ = 65,                       /* '*'  */
  YYSYMBOL_66_ = 66,                       /* '/'  */
  YYSYMBOL_67_ = 67,                       /* '%'  */
  YYSYMBOL_68_ = 68,                       /* '['  */
  YYSYMBOL_69_ = 69,                       /* '.'  */
  YYSYMBOL_70_ = 70,                       /* ';'  */
  YYSYMBOL_71_ = 71,                       /* '{'  */
  YYSYMBOL_72_ = 72,                       /* '}'  */
  YYSYMBOL_73_ = 73,                       /* ','  */
  YYSYMBOL_74_ = 74,                       /* '('  */
  YYSYMBOL_75_ = 75,                       /* ')'  */
  YYSYMBOL_76_ = 76,                       /* '?'  */
  YYSYMBOL_77_ = 77,                       /* ']'  */
  YYSYMBOL_78_ = 78,                       /* ':'  */
  YYSYMBOL_YYACCEPT = 79,                  /* $accept  */
  YYSYMBOL_file_structure = 80,            /* file_structure  */
  YYSYMBOL_81_1 = 81,                      /* $@1  */
  YYSYMBOL_82_2 = 82,                      /* $@2  */
  YYSYMBOL_83_3 = 83,                      /* $@3  */
  YYSYMBOL_header_delimiter = 84,          /* header_delimiter  */
  YYSYMBOL_macro_definitions = 85,         /* macro_definitions  */
  YYSYMBOL_namespace = 86,                 /* namespace  */
  YYSYMBOL_prerequisites = 87,             /* prerequisites  */
  YYSYMBOL_require = 88,                   /* require  */
  YYSYMBOL_global_declarations = 89,       /* global_declarations  */
  YYSYMBOL_90_4 = 90,                      /* $@4  */
  YYSYMBOL_typedef = 91,                   /* typedef  */
  YYSYMBOL_struct_definition = 92,         /* struct_definition  */
  YYSYMBOL_93_5 = 93,                      /* $@5  */
  YYSYMBOL_enum_definition = 94,           /* enum_definition  */
  YYSYMBOL_95_6 = 95,                      /* $@6  */
  YYSYMBOL_native_type_definition = 96,    /* native_type_definition  */
  YYSYMBOL_97_7 = 97,                      /* $@7  */
  YYSYMBOL_typedef_identifier = 98,        /* typedef_identifier  */
  YYSYMBOL_union_type_definition = 99,     /* union_type_definition  */
  YYSYMBOL_100_8 = 100,                    /* $@8  */
  YYSYMBOL_union_types = 101,              /* union_types  */
  YYSYMBOL_struct_element_definitions = 102, /* struct_element_definitions  */
  YYSYMBOL_struct_element = 103,           /* struct_element  */
  YYSYMBOL_enum_value_definitions = 104,   /* enum_value_definitions  */
  YYSYMBOL_enum_values = 105,              /* enum_values  */
  YYSYMBOL_enum_value = 106,               /* enum_value  */
  YYSYMBOL_constant_integer_expression = 107, /* constant_integer_expression  */
  YYSYMBOL_opt_enum_assignment = 108,      /* opt_enum_assignment  */
  YYSYMBOL_scope = 109,                    /* scope  */
  YYSYMBOL_constants = 110,                /* constants  */
  YYSYMBOL_constant_list = 111,            /* constant_list  */
  YYSYMBOL_constdef = 112,                 /* constdef  */
  YYSYMBOL_113_9 = 113,                    /* $@9  */
  YYSYMBOL_114_10 = 114,                   /* $@10  */
  YYSYMBOL_constant_literal = 115,         /* constant_literal  */
  YYSYMBOL_variable_identifier = 116,      /* variable_identifier  */
  YYSYMBOL_variable_reference = 117,       /* variable_reference  */
  YYSYMBOL_macro_declaration = 118,        /* macro_declaration  */
  YYSYMBOL_macro_type = 119,               /* macro_type  */
  YYSYMBOL_macrostart = 120,               /* macrostart  */
  YYSYMBOL_global_var = 121,               /* global_var  */
  YYSYMBOL_var_decl = 122,                 /* var_decl  */
  YYSYMBOL_optional_description = 123,     /* optional_description  */
  YYSYMBOL_argument_list = 124,            /* argument_list  */
  YYSYMBOL_non_empty_arguments = 125,      /* non_empty_arguments  */
  YYSYMBOL_parameter_list = 126,           /* parameter_list  */
  YYSYMBOL_non_empty_parameters = 127,     /* non_empty_parameters  */
  YYSYMBOL_type_name_optional = 128,       /* type_name_optional  */
  YYSYMBOL_argument_declaration = 129,     /* argument_declaration  */
  YYSYMBOL_optional_default_arg_value = 130, /* optional_default_arg_value  */
  YYSYMBOL_annotations = 131,              /* annotations  */
  YYSYMBOL_annotation = 132,               /* annotation  */
  YYSYMBOL_133_11 = 133,                   /* $@11  */
  YYSYMBOL_annotation_value = 134,         /* annotation_value  */
  YYSYMBOL_annotation_values = 135,        /* annotation_values  */
  YYSYMBOL_native_function_definition = 136, /* native_function_definition  */
  YYSYMBOL_137_12 = 137,                   /* $@12  */
  YYSYMBOL_macro_definition = 138,         /* macro_definition  */
  YYSYMBOL_139_13 = 139,                   /* $@13  */
  YYSYMBOL_var_decls = 140,                /* var_decls  */
  YYSYMBOL_statement = 141,                /* statement  */
  YYSYMBOL_assignment = 142,               /* assignment  */
  YYSYMBOL_143_14 = 143,                   /* $@14  */
  YYSYMBOL_shorthand_assignment = 144,     /* shorthand_assignment  */
  YYSYMBOL_145_15 = 145,                   /* @15  */
  YYSYMBOL_assignment_target = 146,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 147, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 148,    /* assignment_expression  */
  YYSYMBOL_expression = 149,               /* expression  */
  YYSYMBOL_range_expression = 150,         /* range_expression  */
  YYSYMBOL_151_16 = 151,                   /* $@16  */
  YYSYMBOL_range_increment = 152,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 153,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 154,     /* increment_expression  */
  YYSYMBOL_simple_term = 155,              /* simple_term  */
  YYSYMBOL_constructor_expression = 156,   /* constructor_expression  */
  YYSYMBOL_157_17 = 157,                   /* @17  */
  YYSYMBOL_constructor_arguments = 158,    /* constructor_arguments  */
  YYSYMBOL_non_empty_constructor_args = 159, /* non_empty_constructor_args  */
  YYSYMBOL_constructor_argument = 160,     /* constructor_argument  */
  YYSYMBOL_161_18 = 161,                   /* $@18  */
  YYSYMBOL_type_cast = 162,                /* type_cast  */
  YYSYMBOL_unary_expression = 163,         /* unary_expression  */
  YYSYMBOL_sub_expression = 164,           /* sub_expression  */
  YYSYMBOL_postfix_expression = 165,       /* postfix_expression  */
  YYSYMBOL_binary_expression = 166,        /* binary_expression  */
  YYSYMBOL_logical_expression = 167,       /* logical_expression  */
  YYSYMBOL_168_19 = 168,                   /* @19  */
  YYSYMBOL_169_20 = 169,                   /* @20  */
  YYSYMBOL_bit_expression = 170,           /* bit_expression  */
  YYSYMBOL_relational_expression = 171,    /* relational_expression  */
  YYSYMBOL_equality_expression = 172,      /* equality_expression  */
  YYSYMBOL_shift_expression = 173,         /* shift_expression  */
  YYSYMBOL_additive_expression = 174,      /* additive_expression  */
  YYSYMBOL_multiplicative_expression = 175, /* multiplicative_expression  */
  YYSYMBOL_condition = 176,                /* condition  */
  YYSYMBOL_primary_expression = 177,       /* primary_expression  */
  YYSYMBOL_string = 178,                   /* string  */
  YYSYMBOL_break = 179,                    /* break  */
  YYSYMBOL_continue = 180,                 /* continue  */
  YYSYMBOL_return_expression = 181,        /* return_expression  */
  YYSYMBOL_opt_num = 182,                  /* opt_num  */
  YYSYMBOL_case_clauses = 183,             /* case_clauses  */
  YYSYMBOL_case_clause = 184,              /* case_clause  */
  YYSYMBOL_case_selector = 185,            /* case_selector  */
  YYSYMBOL_case_condition = 186,           /* case_condition  */
  YYSYMBOL_label = 187,                    /* label  */
  YYSYMBOL_goto_expression = 188,          /* goto_expression  */
  YYSYMBOL_switch_expression = 189,        /* switch_expression  */
  YYSYMBOL_190_21 = 190,                   /* $@21  */
  YYSYMBOL_for_loop_expression = 191,      /* for_loop_expression  */
  YYSYMBOL_192_22 = 192,                   /* $@22  */
  YYSYMBOL_for_increment = 193,            /* for_increment  */
  YYSYMBOL_for_to_clause = 194,            /* for_to_clause  */
  YYSYMBOL_195_23 = 195,                   /* $@23  */
  YYSYMBOL_196_24 = 196,                   /* $@24  */
  YYSYMBOL_197_25 = 197,                   /* $@25  */
  YYSYMBOL_opt_for_initializer = 198,      /* opt_for_initializer  */
  YYSYMBOL_199_26 = 199,                   /* $@26  */
  YYSYMBOL_for_clause = 200,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 201,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 202,                /* in_clause  */
  YYSYMBOL_while_expression = 203,         /* while_expression  */
  YYSYMBOL_204_27 = 204,                   /* $@27  */
  YYSYMBOL_205_28 = 205,                   /* $@28  */
  YYSYMBOL_local_block = 206,              /* local_block  */
  YYSYMBOL_block = 207,                    /* block  */
  YYSYMBOL_if_expression = 208,            /* if_expression  */
  YYSYMBOL_209_29 = 209,                   /* $@29  */
  YYSYMBOL_210_30 = 210,                   /* $@30  */
  YYSYMBOL_ternary_expression = 211,       /* ternary_expression  */
  YYSYMBOL_212_31 = 212,                   /* $@31  */
  YYSYMBOL_213_32 = 213,                   /* $@32  */
  YYSYMBOL_214_33 = 214,                   /* $@33  */
  YYSYMBOL_else_clause = 215,              /* else_clause  */
  YYSYMBOL_216_34 = 216,                   /* $@34  */
  YYSYMBOL_stmntlist = 217,                /* stmntlist  */
  YYSYMBOL_closing_paren = 218,            /* closing_paren  */
  YYSYMBOL_call_expression = 219,          /* call_expression  */
  YYSYMBOL_220_35 = 220,                   /* @35  */
  YYSYMBOL_221_36 = 221,                   /* @36  */
  YYSYMBOL_array_constructor = 222,        /* array_constructor  */
  YYSYMBOL_223_37 = 223,                   /* @37  */
  YYSYMBOL_map_constructor = 224,          /* map_constructor  */
  YYSYMBOL_225_38 = 225,                   /* @38  */
  YYSYMBOL_map_associates = 226,           /* map_associates  */
  YYSYMBOL_map_associate = 227,            /* map_associate  */
  YYSYMBOL_228_39 = 228,                   /* @39  */
  YYSYMBOL_function_id_or_pointer = 229,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 230,                /* parameter  */
  YYSYMBOL_type_name = 231,                /* type_name  */
  YYSYMBOL_array_size = 232,               /* array_size  */
  YYSYMBOL_boolean_literal = 233,          /* boolean_literal  */
  YYSYMBOL_null_literal = 234,             /* null_literal  */
  YYSYMBOL_float_literal = 235,            /* float_literal  */
  YYSYMBOL_integer_literal = 236,          /* integer_literal  */
  YYSYMBOL_character_literal = 237,        /* character_literal  */
  YYSYMBOL_simple_literal = 238            /* simple_literal  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   941

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  79
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  160
/* YYNRULES -- Number of rules.  */
#define YYNRULES  307
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  485

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   310


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    59,     2,     2,     2,    67,    56,     2,
      74,    75,    65,    63,    73,    64,    69,    66,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    78,    70,
      61,     2,    62,    76,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    68,     2,    77,    58,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    71,    57,    72,    60,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   544,   544,   547,   552,   544,   558,   559,   561,   562,
     565,   568,   572,   577,   578,   580,   588,   589,   590,   591,
     592,   593,   593,   601,   602,   603,   604,   606,   606,   608,
     608,   610,   610,   612,   616,   620,   620,   622,   625,   629,
     630,   632,   636,   637,   639,   640,   642,   646,   649,   653,
     656,   659,   662,   665,   668,   671,   676,   679,   683,   684,
     688,   691,   692,   694,   694,   694,   709,   712,   718,   723,
     729,   735,   741,   744,   753,   756,   762,   771,   780,   788,
     790,   796,   802,   804,   809,   810,   813,   815,   817,   818,
     820,   821,   822,   826,   830,   835,   851,   857,   863,   868,
     869,   871,   871,   876,   878,   880,   884,   885,   886,   889,
     889,   917,   922,   922,   927,   928,   930,   931,   932,   933,
     934,   935,   936,   937,   938,   939,   940,   941,   942,   943,
     944,   945,   950,   957,   957,   967,   970,   973,   973,   981,
     987,   988,   989,   990,   991,   993,   998,  1002,  1008,  1008,
    1010,  1011,  1014,  1015,  1018,  1023,  1027,  1030,  1034,  1034,
    1040,  1041,  1044,  1045,  1047,  1047,  1058,  1063,  1066,  1070,
    1071,  1072,  1077,  1081,  1087,  1088,  1094,  1101,  1104,  1107,
    1111,  1115,  1116,  1117,  1118,  1119,  1120,  1121,  1122,  1123,
    1127,  1133,  1133,  1140,  1140,  1149,  1153,  1157,  1163,  1164,
    1165,  1166,  1169,  1170,  1173,  1174,  1177,  1180,  1183,  1184,
    1185,  1186,  1193,  1194,  1199,  1203,  1208,  1209,  1216,  1217,
    1229,  1232,  1239,  1242,  1246,  1247,  1249,  1250,  1252,  1254,
    1256,  1261,  1264,  1267,  1271,  1277,  1284,  1283,  1300,  1300,
    1316,  1317,  1319,  1321,  1323,  1319,  1330,  1331,  1331,  1337,
    1340,  1343,  1350,  1359,  1369,  1379,  1381,  1379,  1393,  1395,
    1397,  1400,  1403,  1400,  1410,  1417,  1419,  1410,  1429,  1433,
    1433,  1440,  1441,  1443,  1444,  1449,  1449,  1471,  1471,  1487,
    1490,  1494,  1494,  1504,  1504,  1515,  1517,  1520,  1520,  1528,
    1539,  1545,  1546,  1551,  1555,  1560,  1561,  1565,  1568,  1573,
    1578,  1583,  1588,  1594,  1602,  1610,  1618,  1626
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "T_NAMESPACE", "T_TYPEDEF",
  "T_ENUM", "T_STRUCT", "T_REQUIRE", "T_FOR", "T_ANNOTATION", "T_NATIVE",
  "T_NEW", "T_STATIC", "T_VOID", "T_TYPE_IDENTIFIER", "T_ELLIPSIS",
  "T_IDENT", "T_NUM", "T_FLOATING_POINT_NUMBER", "T_STRING", "T_CHARACTER",
  "T_CONST", "T_TRUE", "T_FALSE", "T_NULL", "T_FUNC", "T_DOTDOT",
  "T_PLUSPLUS", "T_MINUSMINUS", "T_IF", "T_ELSE", "T_WHILE", "T_GOTO",
  "T_SH_ASSIGN_PLUS", "T_SH_ASSIGN_MINUS", "T_SH_ASSIGN_MULT",
  "T_SH_ASSIGN_DIV", "T_SH_ASSIGN_MOD", "T_SWITCH", "T_CASE", "T_DEFAULT",
  "T_BREAK", "T_CONTINUE", "T_RETURN", "T_VARIABLE", "T_NMATCH",
  "T_ASSIGN", "T_NE", "T_EQ", "T_SHIFT_LEFT", "T_SHIFT_RIGHT", "T_OR",
  "T_AND", "T_LE", "T_GE", "T_POWER_TO", "'&'", "'|'", "'^'", "'!'", "'~'",
  "'<'", "'>'", "'+'", "'-'", "'*'", "'/'", "'%'", "'['", "'.'", "';'",
  "'{'", "'}'", "','", "'('", "')'", "'?'", "']'", "':'", "$accept",
  "file_structure", "$@1", "$@2", "$@3", "header_delimiter",
  "macro_definitions", "namespace", "prerequisites", "require",
  "global_declarations", "$@4", "typedef", "struct_definition", "$@5",
  "enum_definition", "$@6", "native_type_definition", "$@7",
  "typedef_identifier", "union_type_definition", "$@8", "union_types",
  "struct_element_definitions", "struct_element", "enum_value_definitions",
  "enum_values", "enum_value", "constant_integer_expression",
  "opt_enum_assignment", "scope", "constants", "constant_list", "constdef",
  "$@9", "$@10", "constant_literal", "variable_identifier",
  "variable_reference", "macro_declaration", "macro_type", "macrostart",
  "global_var", "var_decl", "optional_description", "argument_list",
  "non_empty_arguments", "parameter_list", "non_empty_parameters",
  "type_name_optional", "argument_declaration",
  "optional_default_arg_value", "annotations", "annotation", "$@11",
  "annotation_value", "annotation_values", "native_function_definition",
  "$@12", "macro_definition", "$@13", "var_decls", "statement",
  "assignment", "$@14", "shorthand_assignment", "@15", "assignment_target",
  "shorthand_assignment_operator", "assignment_expression", "expression",
  "range_expression", "$@16", "range_increment", "minusminus_plusplus",
  "increment_expression", "simple_term", "constructor_expression", "@17",
  "constructor_arguments", "non_empty_constructor_args",
  "constructor_argument", "$@18", "type_cast", "unary_expression",
  "sub_expression", "postfix_expression", "binary_expression",
  "logical_expression", "@19", "@20", "bit_expression",
  "relational_expression", "equality_expression", "shift_expression",
  "additive_expression", "multiplicative_expression", "condition",
  "primary_expression", "string", "break", "continue", "return_expression",
  "opt_num", "case_clauses", "case_clause", "case_selector",
  "case_condition", "label", "goto_expression", "switch_expression",
  "$@21", "for_loop_expression", "$@22", "for_increment", "for_to_clause",
  "$@23", "$@24", "$@25", "opt_for_initializer", "$@26", "for_clause",
  "in_clause_begin", "in_clause", "while_expression", "$@27", "$@28",
  "local_block", "block", "if_expression", "$@29", "$@30",
  "ternary_expression", "$@31", "$@32", "$@33", "else_clause", "$@34",
  "stmntlist", "closing_paren", "call_expression", "@35", "@36",
  "array_constructor", "@37", "map_constructor", "@38", "map_associates",
  "map_associate", "@39", "function_id_or_pointer", "parameter",
  "type_name", "array_size", "boolean_literal", "null_literal",
  "float_literal", "integer_literal", "character_literal",
  "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-315)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-291)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -315,    81,    50,  -315,    72,  -315,    16,    19,    63,  -315,
    -315,   110,  -315,  -315,    71,   154,  -315,    40,  -315,   132,
    -315,    91,   143,   103,   118,    51,   162,  -315,  -315,  -315,
     124,  -315,  -315,  -315,  -315,   143,   131,   139,   150,  -315,
      18,    91,  -315,   148,  -315,    18,  -315,  -315,  -315,  -315,
     159,  -315,   165,   166,   153,  -315,     1,  -315,   140,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,   178,  -315,    68,    10,
    -315,   179,   227,  -315,   224,   143,  -315,  -315,  -315,   153,
     143,   196,  -315,   170,   171,   437,  -315,   259,  -315,   168,
    -315,   600,  -315,  -315,    62,    53,  -315,   202,   185,  -315,
     177,   188,   143,    18,  -315,  -315,   237,   140,  -315,   201,
      27,    70,   200,   210,  -315,   252,   214,   255,   255,   510,
    -315,    22,  -315,  -315,   256,     5,   219,   349,   220,  -315,
      92,   221,  -315,  -315,  -315,  -315,   226,  -315,  -315,  -315,
    -315,  -315,   225,   228,  -315,  -315,   231,  -315,  -315,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,
    -315,  -315,   227,  -315,   296,    -7,  -315,   265,   600,   600,
     600,   600,  -315,   539,   179,  -315,  -315,   238,  -315,   600,
    -315,  -315,  -315,   628,  -315,  -315,  -315,  -315,  -315,  -315,
    -315,  -315,   294,  -315,  -315,  -315,  -315,  -315,  -315,  -315,
     243,     8,  -315,   153,   224,   153,  -315,   248,  -315,  -315,
    -315,  -315,    15,  -315,  -315,  -315,  -315,  -315,   600,  -315,
     210,  -315,   600,  -315,   250,   267,  -315,   268,  -315,  -315,
     167,   308,  -315,  -315,   101,  -315,  -315,  -315,  -315,  -315,
    -315,   600,   323,  -315,  -315,  -315,  -315,  -315,  -315,   139,
    -315,   847,   872,   257,   257,   684,   270,  -315,  -315,   264,
     600,   600,   600,   600,   600,   600,  -315,  -315,   600,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     600,   600,   600,   325,  -315,    94,  -315,  -315,     8,     8,
      -9,  -315,  -315,  -315,  -315,  -315,  -315,   273,    18,   481,
     284,   713,   481,  -315,   271,  -315,  -315,  -315,  -315,   600,
     276,   269,  -315,  -315,   278,   104,  -315,  -315,  -315,  -315,
    -315,  -315,   600,   653,  -315,   284,  -315,   286,   285,  -315,
     184,   797,   872,   872,   872,   198,   198,   600,   600,   266,
     266,   128,   847,   847,   847,   872,   266,   266,   257,   257,
     128,   128,   128,   287,  -315,  -315,   291,   289,    18,  -315,
     292,  -315,    90,     8,     8,     8,     8,     8,   297,   600,
     295,   393,  -315,  -315,    25,  -315,  -315,   481,  -315,  -315,
    -315,   571,  -315,  -315,   308,  -315,   179,   179,    25,   361,
     309,  -315,   600,  -315,  -315,   356,   822,   822,  -315,   365,
      94,   339,  -315,  -315,   135,   135,    30,  -315,  -315,   600,
     311,   179,   324,  -315,  -315,  -315,   367,  -315,   327,  -315,
     108,  -315,  -315,  -315,  -315,   317,   328,   326,  -315,   742,
     322,   600,  -315,  -315,  -315,  -315,   259,  -315,   771,  -315,
    -315,  -315,  -315,  -315,   173,  -315,  -315,  -315,  -315,   361,
    -315,  -315,  -315,  -315,  -315,   481,   155,   330,   332,   173,
     349,   600,  -315,   184,    22,  -315,   376,  -315,   333,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,   194,  -315,  -315,  -315,
     388,  -315,   331,  -315,  -315
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    13,     0,     0,     3,    11,
      12,     0,    16,    14,     0,     4,    15,    35,   101,    21,
      63,     6,     0,     0,     0,     0,    99,    29,    27,    31,
       0,    24,    23,    25,    26,     0,     0,     0,    60,    61,
       0,     6,     8,   293,    79,     0,    18,    19,   111,   109,
       0,   100,     0,     0,     0,    20,     0,    37,   106,   114,
      22,    63,    68,    70,    71,    69,     0,     7,    99,     0,
     294,    81,    58,    17,    42,     0,    34,    33,    32,     0,
       0,   104,   105,   107,     0,     0,    62,     0,   112,     0,
     295,     0,    80,    59,     0,     0,   110,    56,     0,    43,
      44,     0,    39,     0,    36,    38,     0,   106,   102,     0,
       0,    73,     0,     0,   255,     0,     0,   224,   224,     0,
      72,     0,   281,   116,   114,   137,   130,     0,     0,   136,
       0,     0,   123,   124,   125,   129,     0,   122,   121,   120,
     127,   119,     0,     0,   279,   280,     0,   301,   300,    67,
     302,   297,   298,   299,    64,   307,   306,   304,   303,   305,
      66,     9,    58,   296,     0,   217,   218,   214,     0,     0,
       0,     0,   283,     0,     0,   145,   147,   174,   157,     0,
     178,   264,   177,   146,   187,   181,   185,   184,   186,   183,
     182,   155,   215,   189,   156,   216,    76,    77,    74,    75,
       0,     0,    46,     0,     0,     0,    40,     0,   103,   108,
     131,   251,   246,   249,   238,   250,   234,   275,     0,   261,
       0,   235,     0,   225,     0,     0,   222,     0,    73,   289,
       0,     0,   153,   152,     0,   132,   154,   115,   130,   272,
     118,     0,     0,   128,   126,   260,   117,   277,    65,     0,
     158,   167,   169,   170,   171,     0,     0,   190,   168,     0,
       0,     0,     0,     0,     0,     0,   193,   191,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   219,    84,    48,    47,     0,     0,
      57,    30,    45,    28,    41,   253,   242,     0,     0,     0,
       0,   213,     0,   256,     0,   220,   221,   223,    92,     0,
       0,    89,   291,    90,     0,     0,   285,   143,   144,   140,
     141,   142,     0,     0,   133,     0,   113,     0,   188,   166,
       0,   148,   180,   203,   202,   204,   205,     0,     0,   200,
     201,   209,   195,   196,   197,   179,   198,   199,   207,   206,
     211,   208,   210,     0,   176,    96,     0,    85,     0,    86,
      93,    49,     0,     0,     0,     0,     0,     0,     0,     0,
     247,     0,   258,   239,     0,   212,   262,     0,   236,   292,
     282,     0,   287,   284,     0,   138,     0,     0,     0,   160,
     217,   214,     0,   172,   265,   150,   194,   192,   175,    82,
       0,    97,    94,    55,    50,    54,    52,    51,    53,     0,
       0,     0,     0,   274,   273,   276,   268,   257,     0,    91,
       0,   286,   135,   134,   278,     0,     0,   161,   162,     0,
       0,     0,   149,    83,    78,    87,     0,    95,     0,   254,
     248,   259,   269,   263,   226,   217,   288,   164,   159,     0,
     173,   266,   151,    98,   243,     0,     0,     0,     0,   226,
       0,     0,   163,     0,     0,   270,   301,   232,     0,   231,
     230,   237,   227,   228,   165,   267,   137,   241,   240,   244,
       0,   229,     0,   233,   245
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -315,  -315,  -315,  -315,  -315,   369,  -315,  -315,  -315,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,   -60,
    -315,  -315,  -315,   313,  -315,  -315,   209,  -315,  -268,  -315,
     401,  -315,  -315,   362,  -315,  -315,   -10,   -39,   -85,  -315,
    -315,   277,  -315,     0,  -315,  -315,  -315,  -269,  -315,  -315,
      28,  -315,    -3,  -315,  -315,  -315,   320,  -315,  -315,  -315,
    -315,  -315,  -285,  -315,  -315,   -35,  -315,  -315,  -315,  -117,
     -89,  -315,  -315,  -315,  -315,   -34,  -314,  -315,  -315,  -315,
    -315,   -17,  -315,  -315,  -315,  -312,  -315,  -158,  -315,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,  -315,   213,    20,  -315,
    -315,  -315,  -315,   329,   -18,  -315,  -315,  -315,  -315,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,  -315,  -293,   -30,  -315,
    -315,  -315,  -315,  -315,  -315,  -315,  -315,  -315,  -124,    54,
     -84,  -315,  -315,  -315,  -315,  -315,  -315,  -315,    59,  -315,
    -315,    65,   -31,  -315,  -315,  -315,  -315,   -12,  -315,   -82
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    12,    21,    42,    68,     5,     8,    13,
      15,    37,    30,    31,    53,    32,    52,    33,    54,    78,
      34,    35,    56,   101,   102,    98,    99,   100,   290,   202,
      94,    23,    38,    39,    40,   248,   154,    66,   174,   200,
      95,    96,    24,   238,   434,   356,   357,   310,   311,   358,
     359,   437,    25,    26,    36,    83,    84,    50,    72,   161,
     162,    85,   127,   128,   387,   129,   234,   130,   322,    92,
     312,   176,   395,   432,   236,   131,   177,   178,   327,   426,
     427,   428,   461,   179,   180,   181,   182,   183,   184,   338,
     337,   185,   186,   187,   188,   189,   190,   219,   191,   192,
     132,   133,   134,   224,   458,   459,   460,   468,   135,   136,
     137,   418,   138,   299,   479,   213,   368,   464,   482,   296,
     411,   214,   297,   215,   139,   220,   377,   373,   140,   141,
     302,   416,   193,   259,   430,   463,   443,   455,   142,   415,
     194,   300,   325,   144,   230,   145,   231,   315,   316,   420,
     146,   313,    45,    70,   155,   156,   157,   158,   159,   195
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     125,   143,   175,   239,    57,   160,    71,    60,   235,   376,
     251,   252,   253,   254,   372,   255,   393,   372,   394,   104,
     361,   362,    44,    51,   286,   287,   413,    89,   211,    43,
     227,   374,   232,   233,    62,    63,   229,    64,   228,   -73,
     363,   364,   125,   143,   103,    27,    28,    79,   365,   105,
      29,    91,    48,     4,   366,   367,   388,   257,    80,   295,
     301,    49,    65,   197,   207,    88,   120,  -290,    -5,   198,
      11,   103,   288,  -139,  -139,   196,    43,    18,   199,   363,
     364,     3,   289,   323,   417,   126,     9,    90,     6,    10,
     258,     7,   372,   366,   367,   404,   405,   406,   407,   408,
     414,   212,   331,   332,   333,   334,   335,   336,    43,   355,
     339,   340,   341,   342,   343,   344,   345,   346,   347,   348,
     349,   350,   351,   352,   445,   147,   148,   166,   150,    14,
     151,   152,   153,   304,   317,   318,   319,   320,   321,   363,
     364,    16,   256,   291,  -290,   293,   -59,   365,   216,   393,
      41,   475,   391,   366,   367,   -99,    81,    43,    17,    82,
     241,   242,   465,    18,   -99,   403,    19,    76,   308,    77,
     372,    18,   466,    46,   467,    20,   383,   384,   164,   396,
     397,   298,   309,   165,   147,   148,   166,   150,    47,   151,
     152,   153,   112,   353,    55,   164,   282,   283,   366,   367,
     390,   147,   148,   166,   150,    58,   151,   152,   153,   112,
      59,   167,   456,   457,   125,   143,    69,   125,   143,   326,
     379,   232,   233,    61,    87,    91,   168,   169,   391,    73,
     170,   171,   121,   385,   429,   122,    74,    75,   172,    93,
      97,   173,   106,   107,   -88,   163,   108,   412,   201,   121,
     204,   438,   122,   270,   360,   172,   208,   203,   392,   370,
     205,   277,   278,   279,   280,   281,   282,   283,   221,   422,
     423,   210,   223,   452,   217,  -283,   147,   148,   149,   150,
     410,   151,   152,   153,   218,   308,   125,   143,   222,   237,
     240,   243,   125,   143,   440,   164,   244,   245,   246,   309,
     165,   147,   148,   166,   150,   247,   151,   152,   153,   112,
     250,   -72,   270,   284,  -172,   264,   265,   285,   294,   401,
     305,   270,   279,   280,   281,   282,   283,   314,   167,   277,
     278,   279,   280,   281,   282,   283,   473,   306,   307,   324,
     330,   354,   381,   168,   169,   329,   378,   170,   171,   121,
     109,   369,   122,   380,   160,   172,   382,   110,   173,   -88,
     389,  -173,   400,    43,   398,   111,   399,   409,   402,   360,
     125,   143,   474,  -252,   112,   125,   143,   425,   113,   476,
     114,   115,   431,  -290,   433,   436,   439,   116,  -271,  -271,
     117,   118,   119,   120,   109,   447,   441,   442,   444,   449,
     451,   110,   480,   448,   471,   483,   484,    43,   470,   111,
      67,   481,  -283,   292,   121,   206,    22,   122,   112,   123,
     124,  -271,   113,    86,   114,   115,   453,   209,   435,   477,
     478,   116,   462,   303,   117,   118,   119,   120,   109,   249,
     446,   472,   424,   421,   469,   110,   419,   225,     0,     0,
       0,    43,     0,   111,     0,     0,     0,     0,   121,     0,
       0,   122,   112,   123,   124,  -114,   113,     0,   114,   115,
       0,     0,     0,     0,     0,   116,     0,     0,   117,   118,
     119,   120,   109,     0,     0,     0,     0,     0,     0,   110,
       0,     0,     0,     0,     0,    43,     0,   111,     0,     0,
       0,     0,   121,     0,     0,   122,   112,   123,   124,  -271,
     113,     0,   114,   115,     0,     0,     0,     0,     0,   116,
       0,   164,   117,   118,   119,   120,   165,   147,   148,   166,
     150,     0,   151,   152,   153,   112,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   121,     0,     0,   122,
     164,   123,   371,    43,   167,   165,   147,   148,   166,   150,
       0,   151,   152,   153,   112,     0,     0,     0,     0,   168,
     169,     0,     0,   170,   171,   121,     0,     0,   122,     0,
     226,   172,   164,   167,   173,     0,   309,   165,   147,   148,
     166,   150,     0,   151,   152,   153,   112,     0,   168,   169,
       0,     0,   170,   171,   121,     0,     0,   122,     0,     0,
     172,   164,     0,   173,     0,   167,   165,   147,   148,   166,
     150,     0,   151,   152,   153,   112,     0,     0,     0,     0,
     168,   169,     0,     0,   170,   171,   121,     0,     0,   122,
       0,     0,   172,     0,   167,   173,     0,     0,     0,     0,
       0,     0,     0,     0,   260,     0,     0,     0,     0,   168,
     169,     0,     0,   170,   171,   121,     0,     0,   122,     0,
       0,   172,     0,   261,   173,   262,   263,   264,   265,   266,
     267,   268,   269,   270,   271,   272,   273,     0,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   261,     0,
     262,   263,   264,   265,   266,   267,   268,   269,   270,   271,
     272,   273,     0,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,     0,     0,     0,     0,     0,     0,   261,
     386,   262,   263,   264,   265,   266,   267,   268,   269,   270,
     271,   272,   273,     0,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,     0,     0,     0,     0,   261,   328,
     262,   263,   264,   265,   266,   267,   268,   269,   270,   271,
     272,   273,     0,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,     0,     0,     0,     0,   261,   375,   262,
     263,   264,   265,   266,   267,   268,   269,   270,   271,   272,
     273,     0,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,     0,     0,     0,     0,   261,   450,   262,   263,
     264,   265,   266,   267,   268,   269,   270,   271,   272,   273,
       0,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   454,   261,     0,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   271,   272,   273,     0,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   261,     0,   262,
     263,   264,   265,     0,     0,   268,   269,   270,   271,   272,
     273,     0,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   261,     0,   262,   263,   264,   265,     0,     0,
     268,   269,   270,     0,     0,     0,     0,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,  -291,     0,  -291,
    -291,   264,   265,     0,     0,   268,   269,   270,     0,     0,
       0,     0,  -291,   275,   276,   277,   278,   279,   280,   281,
     282,   283
};

static const yytype_int16 yycheck[] =
{
      85,    85,    91,   127,    35,    87,    45,    37,   125,   302,
     168,   169,   170,   171,   299,   173,   330,   302,   330,    79,
     288,   289,    22,    26,    16,    17,     1,    17,     1,    14,
     119,   300,    27,    28,    16,    17,   121,    19,    16,    46,
      49,    50,   127,   127,    75,     5,     6,    46,    57,    80,
      10,    46,     1,     3,    63,    64,   325,   174,    57,    44,
     218,    10,    44,    94,   103,    68,    44,    74,     0,    16,
       7,   102,    64,    68,    69,    13,    14,     9,    25,    49,
      50,     0,    74,   241,   377,    85,    70,    77,    16,    70,
     179,    19,   377,    63,    64,   363,   364,   365,   366,   367,
      75,    74,   260,   261,   262,   263,   264,   265,    14,    15,
     268,   269,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,    16,    17,    18,    19,    20,    19,
      22,    23,    24,   222,    33,    34,    35,    36,    37,    49,
      50,    70,   173,   203,    74,   205,    14,    57,    78,   463,
      59,   463,    44,    63,    64,     1,    16,    14,     4,    19,
      68,    69,   455,     9,    10,    75,    12,    14,     1,    16,
     455,     9,    17,    70,    19,    21,    72,    73,    11,   337,
     338,   212,    15,    16,    17,    18,    19,    20,    70,    22,
      23,    24,    25,   282,    70,    11,    68,    69,    63,    64,
      16,    17,    18,    19,    20,    74,    22,    23,    24,    25,
      71,    44,    39,    40,   299,   299,    68,   302,   302,   249,
     309,    27,    28,    73,    46,    46,    59,    60,    44,    70,
      63,    64,    65,   322,   392,    68,    71,    71,    71,    12,
      16,    74,    46,    73,    77,    77,    75,   371,    46,    65,
      73,   409,    68,    55,   285,    71,    19,    72,    74,   298,
      72,    63,    64,    65,    66,    67,    68,    69,    16,   386,
     387,    70,    17,   431,    74,    19,    17,    18,    19,    20,
     369,    22,    23,    24,    74,     1,   371,   371,    74,    70,
      70,    70,   377,   377,   411,    11,    70,    72,    70,    15,
      16,    17,    18,    19,    20,    74,    22,    23,    24,    25,
      14,    46,    55,    19,    76,    49,    50,    74,    70,   358,
      70,    55,    65,    66,    67,    68,    69,    19,    44,    63,
      64,    65,    66,    67,    68,    69,   460,    70,    70,    16,
      76,    16,    73,    59,    60,    75,    75,    63,    64,    65,
       1,    78,    68,    77,   436,    71,    78,     8,    74,    75,
      74,    76,    73,    14,    77,    16,    75,    70,    76,   400,
     455,   455,   461,    78,    25,   460,   460,    16,    29,   464,
      31,    32,    26,    74,    19,    46,    75,    38,    39,    40,
      41,    42,    43,    44,     1,    78,    72,    30,    71,    73,
      78,     8,    26,    75,    72,    17,    75,    14,    78,    16,
      41,    78,    19,   204,    65,   102,    15,    68,    25,    70,
      71,    72,    29,    61,    31,    32,   436,   107,   400,   464,
     464,    38,   449,   220,    41,    42,    43,    44,     1,   162,
     420,   459,   388,   384,   456,     8,   381,   118,    -1,    -1,
      -1,    14,    -1,    16,    -1,    -1,    -1,    -1,    65,    -1,
      -1,    68,    25,    70,    71,    72,    29,    -1,    31,    32,
      -1,    -1,    -1,    -1,    -1,    38,    -1,    -1,    41,    42,
      43,    44,     1,    -1,    -1,    -1,    -1,    -1,    -1,     8,
      -1,    -1,    -1,    -1,    -1,    14,    -1,    16,    -1,    -1,
      -1,    -1,    65,    -1,    -1,    68,    25,    70,    71,    72,
      29,    -1,    31,    32,    -1,    -1,    -1,    -1,    -1,    38,
      -1,    11,    41,    42,    43,    44,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    65,    -1,    -1,    68,
      11,    70,    71,    14,    44,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    -1,    -1,    -1,    -1,    59,
      60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,
      70,    71,    11,    44,    74,    -1,    15,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    -1,    59,    60,
      -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,    -1,
      71,    11,    -1,    74,    -1,    44,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    -1,    -1,    -1,    -1,
      59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,
      -1,    -1,    71,    -1,    44,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    26,    -1,    -1,    -1,    -1,    59,
      60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,
      -1,    71,    -1,    45,    74,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    45,    -1,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    -1,    -1,    -1,    -1,    -1,    -1,    45,
      77,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    -1,    -1,    -1,    -1,    45,    75,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    -1,    -1,    -1,    -1,    45,    75,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    -1,    -1,    -1,    -1,    45,    75,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    45,    -1,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    45,    -1,    47,
      48,    49,    50,    -1,    -1,    53,    54,    55,    56,    57,
      58,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    45,    -1,    47,    48,    49,    50,    -1,    -1,
      53,    54,    55,    -1,    -1,    -1,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    45,    -1,    47,
      48,    49,    50,    -1,    -1,    53,    54,    55,    -1,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    80,    81,     0,     3,    86,    16,    19,    87,    70,
      70,     7,    82,    88,    19,    89,    70,     4,     9,    12,
      21,    83,   109,   110,   121,   131,   132,     5,     6,    10,
      91,    92,    94,    96,    99,   100,   133,    90,   111,   112,
     113,    59,    84,    14,   122,   231,    70,    70,     1,    10,
     136,   131,    95,    93,    97,    70,   101,   231,    74,    71,
     207,    73,    16,    17,    19,    44,   116,    84,    85,    68,
     232,   116,   137,    70,    71,    71,    14,    16,    98,    46,
      57,    16,    19,   134,   135,   140,   112,    46,   131,    17,
      77,    46,   148,    12,   109,   119,   120,    16,   104,   105,
     106,   102,   103,   231,    98,   231,    46,    73,    75,     1,
       8,    16,    25,    29,    31,    32,    38,    41,    42,    43,
      44,    65,    68,    70,    71,   117,   122,   141,   142,   144,
     146,   154,   179,   180,   181,   187,   188,   189,   191,   203,
     207,   208,   217,   219,   222,   224,   229,    17,    18,    19,
      20,    22,    23,    24,   115,   233,   234,   235,   236,   237,
     238,   138,   139,    77,    11,    16,    19,    44,    59,    60,
      63,    64,    71,    74,   117,   149,   150,   155,   156,   162,
     163,   164,   165,   166,   167,   170,   171,   172,   173,   174,
     175,   177,   178,   211,   219,   238,    13,   231,    16,    25,
     118,    46,   108,    72,    73,    72,   102,   116,    19,   135,
      70,     1,    74,   194,   200,   202,    78,    74,    74,   176,
     204,    16,    74,    17,   182,   182,    70,   149,    16,   117,
     223,   225,    27,    28,   145,   148,   153,    70,   122,   217,
      70,    68,    69,    70,    70,    72,    70,    74,   114,   120,
      14,   166,   166,   166,   166,   166,   231,   148,   149,   212,
      26,    45,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    19,    74,    16,    17,    64,    74,
     107,    98,   105,    98,    70,    44,   198,   201,   231,   192,
     220,   166,   209,   176,   149,    70,    70,    70,     1,    15,
     126,   127,   149,   230,    19,   226,   227,    33,    34,    35,
      36,    37,   147,   166,    16,   221,   207,   157,    75,    75,
      76,   166,   166,   166,   166,   166,   166,   169,   168,   166,
     166,   166,   166,   166,   166,   166,   166,   166,   166,   166,
     166,   166,   166,   149,    16,    15,   124,   125,   128,   129,
     231,   107,   107,    49,    50,    57,    63,    64,   195,    78,
     116,    71,   141,   206,   126,    75,   206,   205,    75,   149,
      77,    73,    78,    72,    73,   149,    77,   143,   126,    74,
      16,    44,    74,   155,   164,   151,   166,   166,    77,    75,
      73,   116,    76,    75,   107,   107,   107,   107,   107,    70,
     149,   199,   217,     1,    75,   218,   210,   206,   190,   230,
     228,   227,   148,   148,   218,    16,   158,   159,   160,   166,
     213,    26,   152,    19,   123,   129,    46,   130,   166,    75,
     148,    72,    30,   215,    71,    16,   177,    78,    75,    73,
      75,    78,   166,   115,    70,   216,    39,    40,   183,   184,
     185,   161,   160,   214,   196,   206,    17,    19,   186,   236,
      78,    72,   183,   217,   149,   164,   117,   144,   154,   193,
      26,    78,   197,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    79,    81,    82,    83,    80,    84,    84,    85,    85,
      86,    86,    86,    87,    87,    88,    89,    89,    89,    89,
      89,    90,    89,    91,    91,    91,    91,    93,    92,    95,
      94,    97,    96,    98,    98,   100,    99,   101,   101,   102,
     102,   103,   104,   104,   105,   105,   106,   107,   107,   107,
     107,   107,   107,   107,   107,   107,   108,   108,   109,   109,
     110,   111,   111,   113,   114,   112,   115,   115,   116,   116,
     116,   116,   117,   117,   118,   118,   119,   119,   120,   121,
     122,   122,   123,   123,   124,   124,   125,   125,   126,   126,
     127,   127,   127,   128,   128,   129,   129,   130,   130,   131,
     131,   133,   132,   134,   134,   134,   135,   135,   135,   137,
     136,   136,   139,   138,   140,   140,   141,   141,   141,   141,
     141,   141,   141,   141,   141,   141,   141,   141,   141,   141,
     141,   141,   142,   143,   142,   142,   142,   145,   144,   146,
     147,   147,   147,   147,   147,   148,   149,   149,   151,   150,
     152,   152,   153,   153,   154,   155,   155,   155,   157,   156,
     158,   158,   159,   159,   161,   160,   162,   163,   163,   163,
     163,   163,   164,   164,   165,   165,   165,   166,   166,   166,
     166,   166,   166,   166,   166,   166,   166,   166,   166,   166,
     166,   168,   167,   169,   167,   170,   170,   170,   171,   171,
     171,   171,   172,   172,   173,   173,   174,   174,   175,   175,
     175,   175,   176,   176,   177,   177,   177,   177,   178,   178,
     179,   180,   181,   181,   182,   182,   183,   183,   184,   185,
     185,   186,   186,   186,   187,   188,   190,   189,   192,   191,
     193,   193,   195,   196,   197,   194,   198,   199,   198,   200,
     200,   200,   201,   201,   202,   204,   205,   203,   206,   206,
     207,   209,   210,   208,   212,   213,   214,   211,   215,   216,
     215,   217,   217,   218,   218,   220,   219,   221,   219,   219,
     219,   223,   222,   225,   224,   226,   226,   228,   227,   229,
     229,   230,   230,   231,   231,   232,   232,   233,   233,   234,
     235,   236,   237,   238,   238,   238,   238,   238
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,     8,     0,     2,     0,     3,
       0,     3,     3,     0,     2,     3,     0,     4,     3,     3,
       4,     0,     4,     1,     1,     1,     1,     0,     6,     0,
       6,     0,     3,     1,     1,     0,     4,     1,     3,     1,
       2,     3,     0,     1,     1,     3,     2,     1,     1,     2,
       3,     3,     3,     3,     3,     3,     0,     2,     0,     1,
       2,     1,     3,     0,     0,     5,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     2,     2,     6,     2,
       3,     2,     0,     1,     0,     1,     1,     3,     0,     1,
       1,     3,     1,     1,     2,     3,     1,     0,     2,     0,
       2,     0,     5,     3,     1,     1,     0,     1,     3,     0,
       3,     1,     0,     3,     0,     3,     1,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     2,     1,     2,     1,
       1,     2,     2,     0,     5,     5,     1,     0,     4,     1,
       1,     1,     1,     1,     1,     2,     1,     1,     0,     5,
       0,     2,     1,     1,     2,     1,     1,     1,     0,     6,
       0,     1,     1,     3,     0,     4,     3,     2,     2,     2,
       2,     2,     1,     3,     1,     4,     3,     1,     1,     3,
       3,     1,     1,     1,     1,     1,     1,     1,     3,     1,
       2,     0,     4,     0,     4,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     2,     1,     1,     1,     1,     1,     2,
       3,     3,     2,     3,     0,     1,     0,     2,     2,     3,
       2,     1,     1,     3,     2,     2,     0,     8,     0,     4,
       1,     1,     0,     0,     0,    10,     0,     0,     4,     1,
       1,     1,     2,     1,     5,     0,     0,     5,     1,     3,
       4,     0,     0,     6,     0,     0,     0,     8,     0,     0,
       3,     0,     2,     1,     1,     0,     5,     0,     5,     1,
       1,     0,     4,     0,     4,     1,     3,     0,     4,     2,
       1,     1,     2,     1,     2,     2,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif



static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yystrlen (yysymbol_name (yyarg[yyi]));
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp = yystpcpy (yyp, yysymbol_name (yyarg[yyi++]));
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 544 "Parser.y"
                {
				init_header();
			}
#line 2527 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 547 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2537 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 552 "Parser.y"
                                            {
				finalize_header();
			}
#line 2545 "parser.c"
    break;

  case 10: /* namespace: %empty  */
#line 565 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
#line 2553 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 568 "Parser.y"
                                                  {
				define_namespace(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2562 "parser.c"
    break;

  case 12: /* namespace: T_NAMESPACE T_STRING ';'  */
#line 572 "Parser.y"
                                                   {
				define_namespace(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2571 "parser.c"
    break;

  case 15: /* require: T_REQUIRE T_STRING ';'  */
#line 580 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2583 "parser.c"
    break;

  case 21: /* $@4: %empty  */
#line 593 "Parser.y"
                                                       { 
				_bInHeaderDeclaration = FALSE; 
				init_anonymousContext();
			}
#line 2592 "parser.c"
    break;

  case 22: /* global_declarations: global_declarations T_STATIC $@4 block  */
#line 596 "Parser.y"
                                { 
				_bInHeaderDeclaration = TRUE; 
				finalize_anonymousContext();
			}
#line 2601 "parser.c"
    break;

  case 27: /* $@5: %empty  */
#line 606 "Parser.y"
                            { parser_startTypeDescriptor(tc_struct); }
#line 2607 "parser.c"
    break;

  case 29: /* $@6: %empty  */
#line 608 "Parser.y"
                        { parser_startTypeDescriptor(tc_enum); }
#line 2613 "parser.c"
    break;

  case 31: /* $@7: %empty  */
#line 610 "Parser.y"
                                 { parser_startTypeDescriptor(tc_struct); }
#line 2619 "parser.c"
    break;

  case 33: /* typedef_identifier: T_IDENT  */
#line 612 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2627 "parser.c"
    break;

  case 34: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 616 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2635 "parser.c"
    break;

  case 35: /* $@8: %empty  */
#line 620 "Parser.y"
                       { parser_startTypeDescriptor(tc_union); }
#line 2641 "parser.c"
    break;

  case 37: /* union_types: type_name  */
#line 622 "Parser.y"
                       {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2649 "parser.c"
    break;

  case 38: /* union_types: union_types '|' type_name  */
#line 625 "Parser.y"
                                                    {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2657 "parser.c"
    break;

  case 41: /* struct_element: type_name variable_identifier ';'  */
#line 632 "Parser.y"
                                                  {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num, yyvsp[-2].ident.type);
			}
#line 2665 "parser.c"
    break;

  case 46: /* enum_value: T_IDENT opt_enum_assignment  */
#line 642 "Parser.y"
                                            {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num, PKS_VT_NUMBER);
			}
#line 2673 "parser.c"
    break;

  case 47: /* constant_integer_expression: T_NUM  */
#line 646 "Parser.y"
                                   {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2681 "parser.c"
    break;

  case 48: /* constant_integer_expression: T_IDENT  */
#line 649 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2690 "parser.c"
    break;

  case 49: /* constant_integer_expression: '-' constant_integer_expression  */
#line 653 "Parser.y"
                                                          {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2698 "parser.c"
    break;

  case 50: /* constant_integer_expression: constant_integer_expression T_SHIFT_LEFT constant_integer_expression  */
#line 656 "Parser.y"
                                                                                               {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2706 "parser.c"
    break;

  case 51: /* constant_integer_expression: constant_integer_expression '+' constant_integer_expression  */
#line 659 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num + yyvsp[0].payload.num;
			}
#line 2714 "parser.c"
    break;

  case 52: /* constant_integer_expression: constant_integer_expression '|' constant_integer_expression  */
#line 662 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num | yyvsp[0].payload.num;
			}
#line 2722 "parser.c"
    break;

  case 53: /* constant_integer_expression: constant_integer_expression '-' constant_integer_expression  */
#line 665 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num - yyvsp[0].payload.num;
			}
#line 2730 "parser.c"
    break;

  case 54: /* constant_integer_expression: constant_integer_expression T_SHIFT_RIGHT constant_integer_expression  */
#line 668 "Parser.y"
                                                                                                {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2738 "parser.c"
    break;

  case 55: /* constant_integer_expression: '(' constant_integer_expression ')'  */
#line 672 "Parser.y"
                        { 
				yyval.payload.num = yyvsp[-1].payload.num; 
			}
#line 2746 "parser.c"
    break;

  case 56: /* opt_enum_assignment: %empty  */
#line 676 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2754 "parser.c"
    break;

  case 57: /* opt_enum_assignment: T_ASSIGN constant_integer_expression  */
#line 679 "Parser.y"
                                                               {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2762 "parser.c"
    break;

  case 58: /* scope: %empty  */
#line 683 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2768 "parser.c"
    break;

  case 59: /* scope: T_STATIC  */
#line 684 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2774 "parser.c"
    break;

  case 63: /* $@9: %empty  */
#line 694 "Parser.y"
                { _bDefiningConst = 1; }
#line 2780 "parser.c"
    break;

  case 64: /* $@10: %empty  */
#line 694 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2786 "parser.c"
    break;

  case 65: /* constdef: $@9 variable_identifier T_ASSIGN constant_literal $@10  */
#line 695 "Parser.y"
                        {
				if (yyvsp[-3].ident.s != 0) {
					compiler_addCrossReference(_compilerConfiguration, yyvsp[-3].ident.s, yylineno, TK_CONSTANT);
					sym_createSymbol(_currentIdentifierContext, yyvsp[-3].ident.s,
						S_CONSTANT, yyvsp[-1].payload.v.type, yyvsp[-1].payload.v.data, 0);
					freeident(&yyvsp[-3].ident);
				}
				BOOL bString = (yyvsp[-1].payload.v.type == PKS_VT_STRING);
				if (bString) {
					freeitem(&yyvsp[-1].payload.v.data.string);
				}
			}
#line 2803 "parser.c"
    break;

  case 66: /* constant_literal: simple_literal  */
#line 709 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2811 "parser.c"
    break;

  case 67: /* constant_literal: T_STRING  */
#line 712 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2820 "parser.c"
    break;

  case 68: /* variable_identifier: T_IDENT  */
#line 718 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2830 "parser.c"
    break;

  case 69: /* variable_identifier: T_VARIABLE  */
#line 723 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2841 "parser.c"
    break;

  case 70: /* variable_identifier: T_NUM  */
#line 729 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2852 "parser.c"
    break;

  case 71: /* variable_identifier: T_STRING  */
#line 735 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2861 "parser.c"
    break;

  case 72: /* variable_reference: T_VARIABLE  */
#line 741 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2869 "parser.c"
    break;

  case 73: /* variable_reference: T_IDENT  */
#line 744 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2880 "parser.c"
    break;

  case 74: /* macro_declaration: T_IDENT  */
#line 753 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2888 "parser.c"
    break;

  case 75: /* macro_declaration: T_FUNC  */
#line 756 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2898 "parser.c"
    break;

  case 76: /* macro_type: scope T_VOID  */
#line 762 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2911 "parser.c"
    break;

  case 77: /* macro_type: scope type_name  */
#line 771 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2924 "parser.c"
    break;

  case 78: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 781 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				compiler_addCrossReference(_compilerConfiguration, yyvsp[-4].ident.s, yylineno, TK_FUNCTION);
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2935 "parser.c"
    break;

  case 80: /* var_decl: type_name variable_identifier assignment_expression  */
#line 790 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2947 "parser.c"
    break;

  case 81: /* var_decl: type_name variable_identifier  */
#line 796 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2957 "parser.c"
    break;

  case 83: /* optional_description: T_STRING  */
#line 804 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2966 "parser.c"
    break;

  case 92: /* non_empty_parameters: error  */
#line 822 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2974 "parser.c"
    break;

  case 93: /* type_name_optional: type_name  */
#line 826 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2983 "parser.c"
    break;

  case 94: /* type_name_optional: type_name '?'  */
#line 830 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2992 "parser.c"
    break;

  case 95: /* argument_declaration: type_name_optional variable_identifier optional_default_arg_value  */
#line 835 "Parser.y"
                                                                                        {
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[-2].ident.type, yyvsp[-1].ident.s, yyvsp[-2].ident.isOptional);
					if (typesAreAssignmentIncompatible(yyvsp[-2].ident.type, yyvsp[0].ident.type)) {
						yywarning("Incompatible default value of type %s for argument of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-2].ident.type));
					}
				} else {
					sym_createSymbol(_currentIdentifierContext, yyvsp[-1].ident.s, S_METHOD_ARGUMENT, yyvsp[-2].ident.type, (GENERIC_DATA) {_nparam}, _localVariableIndex);
					bytecode_defineVariable(_currentBytecodeBuffer, yyvsp[-1].ident.s,C_DEFINE_PARAMETER, yyvsp[-2].ident.type,_nparam, _localVariableIndex++);
				}
				freeident(&yyvsp[-1].ident);
				BOOL bString = (yyvsp[0].payload.v.type == PKS_VT_STRING);
				if (bString) {
					freeitem(&yyvsp[0].payload.v.data.string);
				}
				_nparam++;
			}
#line 3014 "parser.c"
    break;

  case 96: /* argument_declaration: T_ELLIPSIS  */
#line 851 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 3024 "parser.c"
    break;

  case 97: /* optional_default_arg_value: %empty  */
#line 857 "Parser.y"
                            {
				yyval.payload.v.type = PKS_VT_AUTO;
				yyval.ident.stringIsAlloced = 0;
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3034 "parser.c"
    break;

  case 98: /* optional_default_arg_value: T_ASSIGN constant_literal  */
#line 863 "Parser.y"
                                                  {
				yyval.payload = yyvsp[0].payload;
				yyval.ident = yyvsp[0].ident;
			}
#line 3043 "parser.c"
    break;

  case 101: /* $@11: %empty  */
#line 871 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 3052 "parser.c"
    break;

  case 103: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 876 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 3060 "parser.c"
    break;

  case 104: /* annotation_value: T_IDENT  */
#line 878 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 3068 "parser.c"
    break;

  case 105: /* annotation_value: T_STRING  */
#line 880 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 3076 "parser.c"
    break;

  case 109: /* $@12: %empty  */
#line 889 "Parser.y"
                                         {
					init_native();
				}
#line 3084 "parser.c"
    break;

  case 110: /* native_function_definition: T_NATIVE $@12 macrostart  */
#line 891 "Parser.y"
                                             {
					char* pszLib;
					char* pszMacroCName;
					char* pszSignature;
					parser_processNativeMethodAnnotations(&pszLib, &pszMacroCName, &pszSignature);
					char* pszArgs = stringbuf_getString(_nativeMethodArgs);
					if (!pszMacroCName) {
						pszMacroCName = yyvsp[0].ident.s;
					}
					// register right away as well, so we can use it.
					if (!pszLib) {
						pszLib = "PKSEDIT";
					}
					if (function_registerNativeFunctionWithHandler(pszMacroCName, yyvsp[0].ident.s, pszLib, pszSignature, stringbuf_getString(_yyCurrentComment), pszArgs, yyerror)) {
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszMacroCName});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszLib});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszSignature});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=stringbuf_getString(_yyCurrentComment)});
						YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszArgs});
						_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
								C_0FUNC, (GENERIC_DATA){ FUNC_RegisterNative}, 6);
					}
					compiler_addCrossReference(_compilerConfiguration, pszMacroCName, yylineno, TK_FUNCTION);
					freeident(&yyvsp[0].ident);
					finalize_native();
				}
#line 3116 "parser.c"
    break;

  case 111: /* native_function_definition: error  */
#line 917 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 3125 "parser.c"
    break;

  case 112: /* $@13: %empty  */
#line 922 "Parser.y"
                  { init_macroDefinition(); }
#line 3131 "parser.c"
    break;

  case 113: /* macro_definition: $@13 macrostart block  */
#line 923 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 3139 "parser.c"
    break;

  case 117: /* statement: call_expression ';'  */
#line 931 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3145 "parser.c"
    break;

  case 118: /* statement: assignment ';'  */
#line 932 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3151 "parser.c"
    break;

  case 119: /* statement: if_expression  */
#line 933 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3157 "parser.c"
    break;

  case 120: /* statement: while_expression  */
#line 934 "Parser.y"
                                           { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3163 "parser.c"
    break;

  case 121: /* statement: for_loop_expression  */
#line 935 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3169 "parser.c"
    break;

  case 122: /* statement: switch_expression  */
#line 936 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3175 "parser.c"
    break;

  case 127: /* statement: block  */
#line 941 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3181 "parser.c"
    break;

  case 128: /* statement: increment_expression ';'  */
#line 942 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3187 "parser.c"
    break;

  case 131: /* statement: error ';'  */
#line 945 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 3196 "parser.c"
    break;

  case 132: /* assignment: variable_reference assignment_expression  */
#line 950 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 3207 "parser.c"
    break;

  case 133: /* $@14: %empty  */
#line 957 "Parser.y"
                                                      {
				_assignedSlotType = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 3215 "parser.c"
    break;

  case 134: /* assignment: assignment_target '.' T_IDENT $@14 assignment_expression  */
#line 959 "Parser.y"
                                                      {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
				if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-2].ident.s, types_nameFor(_assignedSlotType));
				}
				freeident(&yyvsp[-2].ident);
			}
#line 3227 "parser.c"
    break;

  case 135: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 967 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3235 "parser.c"
    break;

  case 137: /* @15: %empty  */
#line 973 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3244 "parser.c"
    break;

  case 138: /* shorthand_assignment: variable_reference @15 shorthand_assignment_operator expression  */
#line 976 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3253 "parser.c"
    break;

  case 139: /* assignment_target: variable_reference  */
#line 981 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3262 "parser.c"
    break;

  case 140: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 987 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3268 "parser.c"
    break;

  case 141: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 988 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3274 "parser.c"
    break;

  case 142: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 989 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3280 "parser.c"
    break;

  case 143: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 990 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3286 "parser.c"
    break;

  case 144: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 991 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3292 "parser.c"
    break;

  case 145: /* assignment_expression: T_ASSIGN expression  */
#line 993 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3301 "parser.c"
    break;

  case 146: /* expression: binary_expression  */
#line 998 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3310 "parser.c"
    break;

  case 147: /* expression: range_expression  */
#line 1002 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3319 "parser.c"
    break;

  case 148: /* $@16: %empty  */
#line 1008 "Parser.y"
                                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3325 "parser.c"
    break;

  case 151: /* range_increment: T_DOTDOT binary_expression  */
#line 1011 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3331 "parser.c"
    break;

  case 152: /* minusminus_plusplus: T_MINUSMINUS  */
#line 1014 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3337 "parser.c"
    break;

  case 153: /* minusminus_plusplus: T_PLUSPLUS  */
#line 1015 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3343 "parser.c"
    break;

  case 154: /* increment_expression: variable_reference minusminus_plusplus  */
#line 1018 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3352 "parser.c"
    break;

  case 155: /* simple_term: primary_expression  */
#line 1023 "Parser.y"
                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3361 "parser.c"
    break;

  case 156: /* simple_term: call_expression  */
#line 1027 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3369 "parser.c"
    break;

  case 157: /* simple_term: constructor_expression  */
#line 1030 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3377 "parser.c"
    break;

  case 158: /* @17: %empty  */
#line 1034 "Parser.y"
                                                {
				_currentStructConstructorType = yyvsp[0].ident.type;
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){_currentStructConstructorType});
				yyval.ident.type = _currentStructConstructorType;
			}
#line 3387 "parser.c"
    break;

  case 164: /* $@18: %empty  */
#line 1047 "Parser.y"
                                  {
					_assignedSlotType = parser_pushFieldIndexWithError(_currentStructConstructorType, yyvsp[-1].ident.s);
				}
#line 3395 "parser.c"
    break;

  case 165: /* constructor_argument: T_IDENT ':' $@18 expression  */
#line 1049 "Parser.y"
                                                   {
					_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
					if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
						yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-3].ident.s, 
						types_nameFor(_assignedSlotType));
					}
					freeident(&yyvsp[-3].ident);
				}
#line 3408 "parser.c"
    break;

  case 166: /* type_cast: '(' type_name ')'  */
#line 1058 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3417 "parser.c"
    break;

  case 167: /* unary_expression: '!' binary_expression  */
#line 1063 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3425 "parser.c"
    break;

  case 168: /* unary_expression: type_cast expression  */
#line 1066 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3434 "parser.c"
    break;

  case 169: /* unary_expression: '~' binary_expression  */
#line 1070 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = yyvsp[0].ident.type; }
#line 3440 "parser.c"
    break;

  case 170: /* unary_expression: '+' binary_expression  */
#line 1071 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3446 "parser.c"
    break;

  case 171: /* unary_expression: '-' binary_expression  */
#line 1072 "Parser.y"
                                                { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3455 "parser.c"
    break;

  case 172: /* sub_expression: simple_term  */
#line 1077 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3464 "parser.c"
    break;

  case 173: /* sub_expression: '(' binary_expression ')'  */
#line 1081 "Parser.y"
                                                    {
				yyval.payload.v = yyvsp[-1].payload.v;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3473 "parser.c"
    break;

  case 174: /* postfix_expression: simple_term  */
#line 1087 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3479 "parser.c"
    break;

  case 175: /* postfix_expression: binary_expression '[' expression ']'  */
#line 1088 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3489 "parser.c"
    break;

  case 176: /* postfix_expression: binary_expression '.' T_IDENT  */
#line 1094 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3499 "parser.c"
    break;

  case 177: /* binary_expression: postfix_expression  */
#line 1101 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3507 "parser.c"
    break;

  case 178: /* binary_expression: unary_expression  */
#line 1104 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3515 "parser.c"
    break;

  case 179: /* binary_expression: binary_expression '~' binary_expression  */
#line 1107 "Parser.y"
                                                                    { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); 
			}
#line 3524 "parser.c"
    break;

  case 180: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 1111 "Parser.y"
                                                                         { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); 
			}
#line 3533 "parser.c"
    break;

  case 181: /* binary_expression: bit_expression  */
#line 1115 "Parser.y"
                                         { yyval.ident.type = yyvsp[0].ident.type; }
#line 3539 "parser.c"
    break;

  case 182: /* binary_expression: multiplicative_expression  */
#line 1116 "Parser.y"
                                                    { yyval.ident.type = yyvsp[0].ident.type; }
#line 3545 "parser.c"
    break;

  case 183: /* binary_expression: additive_expression  */
#line 1117 "Parser.y"
                                              { yyval.ident.type = yyvsp[0].ident.type; }
#line 3551 "parser.c"
    break;

  case 184: /* binary_expression: equality_expression  */
#line 1118 "Parser.y"
                                              { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3557 "parser.c"
    break;

  case 185: /* binary_expression: relational_expression  */
#line 1119 "Parser.y"
                                                { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3563 "parser.c"
    break;

  case 186: /* binary_expression: shift_expression  */
#line 1120 "Parser.y"
                                           { yyval.ident.type = yyvsp[0].ident.type; }
#line 3569 "parser.c"
    break;

  case 187: /* binary_expression: logical_expression  */
#line 1121 "Parser.y"
                                             { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3575 "parser.c"
    break;

  case 188: /* binary_expression: '(' binary_expression ')'  */
#line 1122 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3581 "parser.c"
    break;

  case 189: /* binary_expression: ternary_expression  */
#line 1123 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3590 "parser.c"
    break;

  case 190: /* binary_expression: variable_reference assignment_expression  */
#line 1127 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3599 "parser.c"
    break;

  case 191: /* @19: %empty  */
#line 1133 "Parser.y"
                                                {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3608 "parser.c"
    break;

  case 192: /* logical_expression: binary_expression T_AND @19 binary_expression  */
#line 1136 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3617 "parser.c"
    break;

  case 193: /* @20: %empty  */
#line 1140 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3626 "parser.c"
    break;

  case 194: /* logical_expression: binary_expression T_OR @20 binary_expression  */
#line 1143 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3635 "parser.c"
    break;

  case 195: /* bit_expression: binary_expression '&' binary_expression  */
#line 1149 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type;
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); 
			}
#line 3644 "parser.c"
    break;

  case 196: /* bit_expression: binary_expression '|' binary_expression  */
#line 1153 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); 
			}
#line 3653 "parser.c"
    break;

  case 197: /* bit_expression: binary_expression '^' binary_expression  */
#line 1157 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); 
			}
#line 3662 "parser.c"
    break;

  case 198: /* relational_expression: binary_expression '<' binary_expression  */
#line 1163 "Parser.y"
                                                                { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3668 "parser.c"
    break;

  case 199: /* relational_expression: binary_expression '>' binary_expression  */
#line 1164 "Parser.y"
                                                                  { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3674 "parser.c"
    break;

  case 200: /* relational_expression: binary_expression T_LE binary_expression  */
#line 1165 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3680 "parser.c"
    break;

  case 201: /* relational_expression: binary_expression T_GE binary_expression  */
#line 1166 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3686 "parser.c"
    break;

  case 202: /* equality_expression: binary_expression T_EQ binary_expression  */
#line 1169 "Parser.y"
                                                                 { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3692 "parser.c"
    break;

  case 203: /* equality_expression: binary_expression T_NE binary_expression  */
#line 1170 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3698 "parser.c"
    break;

  case 204: /* shift_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 1173 "Parser.y"
                                                                                { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3704 "parser.c"
    break;

  case 205: /* shift_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 1174 "Parser.y"
                                                                            { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3710 "parser.c"
    break;

  case 206: /* additive_expression: binary_expression '-' binary_expression  */
#line 1177 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); 
			}
#line 3718 "parser.c"
    break;

  case 207: /* additive_expression: binary_expression '+' binary_expression  */
#line 1180 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3724 "parser.c"
    break;

  case 208: /* multiplicative_expression: binary_expression '/' binary_expression  */
#line 1183 "Parser.y"
                                                                        { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3730 "parser.c"
    break;

  case 209: /* multiplicative_expression: binary_expression T_POWER_TO binary_expression  */
#line 1184 "Parser.y"
                                                                         { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3736 "parser.c"
    break;

  case 210: /* multiplicative_expression: binary_expression '%' binary_expression  */
#line 1185 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3742 "parser.c"
    break;

  case 211: /* multiplicative_expression: binary_expression '*' binary_expression  */
#line 1186 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3751 "parser.c"
    break;

  case 213: /* condition: '(' binary_expression  */
#line 1194 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3759 "parser.c"
    break;

  case 214: /* primary_expression: T_VARIABLE  */
#line 1199 "Parser.y"
                                   {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3768 "parser.c"
    break;

  case 215: /* primary_expression: string  */
#line 1203 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3778 "parser.c"
    break;

  case 216: /* primary_expression: simple_literal  */
#line 1208 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3784 "parser.c"
    break;

  case 217: /* primary_expression: T_IDENT  */
#line 1209 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3795 "parser.c"
    break;

  case 218: /* string: T_STRING  */
#line 1216 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3801 "parser.c"
    break;

  case 219: /* string: string T_STRING  */
#line 1217 "Parser.y"
                                          { 
				if ((yyval.ident.s = malloc(strlen(yyvsp[-1].ident.s)+strlen(yyvsp[0].ident.s)+1)) != 0) {
					strcat(strcpy(yyval.ident.s,yyvsp[-1].ident.s),yyvsp[0].ident.s);
					freeident(&yyvsp[-1].ident);
					freeident(&yyvsp[0].ident);
				} else {
					yyerror("String too long: buffer overflow");
					freeident(&yyvsp[-1].ident);
					yyval.ident = yyvsp[0].ident;
				}
			}
#line 3817 "parser.c"
    break;

  case 220: /* break: T_BREAK opt_num ';'  */
#line 1230 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3823 "parser.c"
    break;

  case 221: /* continue: T_CONTINUE opt_num ';'  */
#line 1232 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3833 "parser.c"
    break;

  case 222: /* return_expression: T_RETURN ';'  */
#line 1239 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3841 "parser.c"
    break;

  case 223: /* return_expression: T_RETURN expression ';'  */
#line 1242 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3849 "parser.c"
    break;

  case 224: /* opt_num: %empty  */
#line 1246 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3855 "parser.c"
    break;

  case 225: /* opt_num: T_NUM  */
#line 1247 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3861 "parser.c"
    break;

  case 230: /* case_selector: T_DEFAULT ':'  */
#line 1256 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3869 "parser.c"
    break;

  case 231: /* case_condition: integer_literal  */
#line 1261 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3877 "parser.c"
    break;

  case 232: /* case_condition: T_STRING  */
#line 1264 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3885 "parser.c"
    break;

  case 233: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1267 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3893 "parser.c"
    break;

  case 234: /* label: T_IDENT ':'  */
#line 1271 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3902 "parser.c"
    break;

  case 235: /* goto_expression: T_GOTO T_IDENT  */
#line 1277 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3911 "parser.c"
    break;

  case 236: /* $@21: %empty  */
#line 1284 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3921 "parser.c"
    break;

  case 237: /* switch_expression: T_SWITCH '(' expression ')' $@21 '{' case_clauses '}'  */
#line 1290 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3934 "parser.c"
    break;

  case 238: /* $@22: %empty  */
#line 1300 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3943 "parser.c"
    break;

  case 239: /* for_loop_expression: T_FOR for_clause $@22 local_block  */
#line 1303 "Parser.y"
                                      {
				if (yyvsp[-2].ident.s && yyvsp[-2].ident.stringIsAlloced) {
					sym_remove(_currentIdentifierContext, yyvsp[-2].ident.s);
					freeident(&yyvsp[-2].ident);
				}
				parser_flushBuffer(_breaklevel);
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3960 "parser.c"
    break;

  case 242: /* $@23: %empty  */
#line 1319 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3968 "parser.c"
    break;

  case 243: /* $@24: %empty  */
#line 1321 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3976 "parser.c"
    break;

  case 244: /* $@25: %empty  */
#line 1323 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3985 "parser.c"
    break;

  case 245: /* for_to_clause: '(' opt_for_initializer $@23 ';' binary_expression ';' $@24 for_increment $@25 ')'  */
#line 1326 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3993 "parser.c"
    break;

  case 247: /* $@26: %empty  */
#line 1331 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 4001 "parser.c"
    break;

  case 248: /* opt_for_initializer: type_name variable_identifier $@26 assignment_expression  */
#line 1333 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 4009 "parser.c"
    break;

  case 249: /* for_clause: for_to_clause  */
#line 1337 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 4017 "parser.c"
    break;

  case 250: /* for_clause: in_clause  */
#line 1340 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 4025 "parser.c"
    break;

  case 251: /* for_clause: error  */
#line 1343 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 4036 "parser.c"
    break;

  case 252: /* in_clause_begin: type_name variable_identifier  */
#line 1350 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 4049 "parser.c"
    break;

  case 253: /* in_clause_begin: T_VARIABLE  */
#line 1359 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 4063 "parser.c"
    break;

  case 254: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1369 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 4076 "parser.c"
    break;

  case 255: /* $@27: %empty  */
#line 1379 "Parser.y"
                                {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 4084 "parser.c"
    break;

  case 256: /* $@28: %empty  */
#line 1381 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 4093 "parser.c"
    break;

  case 257: /* while_expression: T_WHILE $@27 condition $@28 local_block  */
#line 1384 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 4105 "parser.c"
    break;

  case 261: /* $@29: %empty  */
#line 1400 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 4114 "parser.c"
    break;

  case 262: /* $@30: %empty  */
#line 1403 "Parser.y"
                                      {
				_iflevel--;
			}
#line 4122 "parser.c"
    break;

  case 263: /* if_expression: T_IF condition $@29 local_block $@30 else_clause  */
#line 1405 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4131 "parser.c"
    break;

  case 264: /* $@31: %empty  */
#line 1410 "Parser.y"
                                   {
				if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor(yyvsp[0].ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			}
#line 4144 "parser.c"
    break;

  case 265: /* $@32: %empty  */
#line 1417 "Parser.y"
                                             {
				_iflevel--;
			}
#line 4152 "parser.c"
    break;

  case 266: /* $@33: %empty  */
#line 1419 "Parser.y"
                              {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			}
#line 4161 "parser.c"
    break;

  case 267: /* ternary_expression: sub_expression $@31 '?' sub_expression $@32 ':' $@33 sub_expression  */
#line 1422 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4172 "parser.c"
    break;

  case 268: /* else_clause: %empty  */
#line 1429 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4181 "parser.c"
    break;

  case 269: /* $@34: %empty  */
#line 1433 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4191 "parser.c"
    break;

  case 274: /* closing_paren: error  */
#line 1444 "Parser.y"
                                {
				yyerror("Missing closing parenthesis )");
				yyerrok;
			}
#line 4200 "parser.c"
    break;

  case 275: /* @35: %empty  */
#line 1449 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 4212 "parser.c"
    break;

  case 276: /* call_expression: T_FUNC '(' @35 parameter_list closing_paren  */
#line 1455 "Parser.y"
                                                       {
			     int nParams = *_currentFunctionCallParamIndexP;
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction(yyvsp[-4].payload.funcp)}, 
						nParams);
                API_SIGNATURE signature = function_getSignature(yyvsp[-4].payload.funcp);
				if (signature.as_maxParameters < nParams || signature.as_minParameters > nParams) {
					yyerror("Function %s expects between %d and %d parameters, but got %d.", 
						((NATIVE_FUNCTION*)yyvsp[-4].payload.funcp)->nf_name, signature.as_minParameters, signature.as_maxParameters, nParams);
				}
				_currentFunctionCallParamIndexP--;
				_currentNativeMethodCalled = 0;
				PARAMETER_TYPE_DESCRIPTOR* descriptor = signature.as_returnType;
				yyval.ident.type = descriptor ? descriptor->pt_valueType : PKS_VT_AUTO;
				yyval.ident.isOptional = descriptor ? descriptor->pt_isOptional : 0;
			}
#line 4233 "parser.c"
    break;

  case 277: /* @36: %empty  */
#line 1471 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 4244 "parser.c"
    break;

  case 278: /* call_expression: function_id_or_pointer '(' @36 parameter_list closing_paren  */
#line 1476 "Parser.y"
                                                       {
				if (yyvsp[-4].ident.operation == C_MACRO_REF_LOCAL) {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, yyvsp[-4].ident.operation,
						(GENERIC_DATA){.intValue = yyvsp[-4].payload.heapIndex}, *_currentFunctionCallParamIndexP);
				} else {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, yyvsp[-4].ident.operation,(GENERIC_DATA){.string = yyvsp[-4].ident.s}, *_currentFunctionCallParamIndexP);
					freeident(&yyvsp[-4].ident);
				}
				_currentFunctionCallParamIndexP--;
				yyval.ident.type = yyvsp[-4].ident.type;
			}
#line 4260 "parser.c"
    break;

  case 279: /* call_expression: array_constructor  */
#line 1487 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 4268 "parser.c"
    break;

  case 280: /* call_expression: map_constructor  */
#line 1490 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 4276 "parser.c"
    break;

  case 281: /* @37: %empty  */
#line 1494 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 4286 "parser.c"
    break;

  case 282: /* array_constructor: '[' @37 parameter_list ']'  */
#line 1498 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 4296 "parser.c"
    break;

  case 283: /* @38: %empty  */
#line 1504 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 4306 "parser.c"
    break;

  case 284: /* map_constructor: '{' @38 map_associates '}'  */
#line 1508 "Parser.y"
                             {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 4316 "parser.c"
    break;

  case 287: /* @39: %empty  */
#line 1520 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 4327 "parser.c"
    break;

  case 289: /* function_id_or_pointer: '*' variable_reference  */
#line 1528 "Parser.y"
                                               {
				yyval.ident.operation =  yyvsp[0].ident.isLocalVar ? C_MACRO_REF_LOCAL : C_MACRO_REF;
				if (yyvsp[0].ident.isLocalVar) {
					yyval.payload.heapIndex = yyvsp[0].payload.heapIndex;
				} else {
					yyval.ident = yyvsp[0].ident;
				}
				// cannot tell yet.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 4342 "parser.c"
    break;

  case 290: /* function_id_or_pointer: T_IDENT  */
#line 1539 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 4352 "parser.c"
    break;

  case 291: /* parameter: expression  */
#line 1545 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4358 "parser.c"
    break;

  case 292: /* parameter: T_ELLIPSIS expression  */
#line 1546 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4367 "parser.c"
    break;

  case 293: /* type_name: T_TYPE_IDENTIFIER  */
#line 1551 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4376 "parser.c"
    break;

  case 294: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1555 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4385 "parser.c"
    break;

  case 296: /* array_size: '[' T_NUM ']'  */
#line 1561 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4393 "parser.c"
    break;

  case 297: /* boolean_literal: T_TRUE  */
#line 1565 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4402 "parser.c"
    break;

  case 298: /* boolean_literal: T_FALSE  */
#line 1568 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4411 "parser.c"
    break;

  case 299: /* null_literal: T_NULL  */
#line 1573 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4420 "parser.c"
    break;

  case 300: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1578 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4429 "parser.c"
    break;

  case 301: /* integer_literal: T_NUM  */
#line 1583 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4438 "parser.c"
    break;

  case 302: /* character_literal: T_CHARACTER  */
#line 1588 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4448 "parser.c"
    break;

  case 303: /* simple_literal: integer_literal  */
#line 1594 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4461 "parser.c"
    break;

  case 304: /* simple_literal: float_literal  */
#line 1602 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4474 "parser.c"
    break;

  case 305: /* simple_literal: character_literal  */
#line 1610 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4487 "parser.c"
    break;

  case 306: /* simple_literal: null_literal  */
#line 1618 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4500 "parser.c"
    break;

  case 307: /* simple_literal: boolean_literal  */
#line 1626 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4513 "parser.c"
    break;


#line 4517 "parser.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 1634 "Parser.y"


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

