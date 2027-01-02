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


#line 576 "parser.c"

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
#define YYNRULES  306
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  483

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
       0,   533,   533,   536,   541,   533,   547,   548,   550,   551,
     554,   557,   565,   566,   568,   576,   577,   578,   579,   580,
     581,   581,   589,   590,   591,   592,   594,   594,   596,   596,
     598,   598,   600,   604,   608,   608,   610,   613,   617,   618,
     620,   624,   625,   627,   628,   630,   634,   637,   641,   644,
     647,   650,   653,   656,   659,   664,   667,   671,   672,   676,
     679,   680,   682,   682,   682,   697,   700,   706,   711,   717,
     723,   729,   732,   741,   744,   750,   759,   768,   776,   778,
     784,   790,   792,   797,   798,   801,   803,   805,   806,   808,
     809,   810,   814,   818,   823,   839,   845,   851,   856,   857,
     859,   859,   864,   866,   868,   872,   873,   874,   877,   877,
     905,   910,   910,   915,   916,   918,   919,   920,   921,   922,
     923,   924,   925,   926,   927,   928,   929,   930,   931,   932,
     933,   938,   945,   945,   955,   958,   961,   961,   969,   975,
     976,   977,   978,   979,   981,   986,   990,   996,   996,   998,
     999,  1002,  1003,  1006,  1011,  1015,  1018,  1022,  1022,  1028,
    1029,  1032,  1033,  1035,  1035,  1046,  1051,  1054,  1058,  1059,
    1060,  1065,  1069,  1075,  1076,  1082,  1089,  1092,  1095,  1099,
    1103,  1104,  1105,  1106,  1107,  1108,  1109,  1110,  1111,  1115,
    1121,  1121,  1128,  1128,  1137,  1141,  1145,  1151,  1152,  1153,
    1154,  1157,  1158,  1161,  1162,  1165,  1168,  1171,  1172,  1173,
    1174,  1181,  1182,  1187,  1191,  1196,  1197,  1204,  1205,  1217,
    1220,  1227,  1230,  1234,  1235,  1237,  1238,  1240,  1242,  1244,
    1249,  1252,  1255,  1259,  1265,  1272,  1271,  1288,  1288,  1304,
    1305,  1307,  1309,  1311,  1307,  1318,  1319,  1319,  1325,  1328,
    1331,  1338,  1347,  1357,  1367,  1369,  1367,  1381,  1383,  1385,
    1388,  1391,  1388,  1398,  1405,  1407,  1398,  1417,  1421,  1421,
    1428,  1429,  1431,  1432,  1437,  1437,  1459,  1459,  1475,  1478,
    1482,  1482,  1492,  1492,  1503,  1505,  1508,  1508,  1516,  1527,
    1533,  1534,  1539,  1543,  1548,  1549,  1553,  1556,  1561,  1566,
    1571,  1576,  1582,  1590,  1598,  1606,  1614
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

#define YYPACT_NINF (-313)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-290)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -313,    81,    50,  -313,    54,  -313,    16,    82,  -313,   110,
    -313,  -313,    71,   154,  -313,    40,  -313,   132,  -313,    91,
     142,   118,   124,    51,   196,  -313,  -313,  -313,   140,  -313,
    -313,  -313,  -313,   142,   138,   145,   148,  -313,    18,    91,
    -313,   155,  -313,    18,  -313,  -313,  -313,  -313,   152,  -313,
     153,   158,   143,  -313,     1,  -313,    72,  -313,  -313,  -313,
    -313,  -313,  -313,  -313,   179,  -313,    68,    10,  -313,   190,
     201,  -313,   221,   142,  -313,  -313,  -313,   143,   142,   193,
    -313,   169,   165,   437,  -313,   259,  -313,   166,  -313,   600,
    -313,  -313,    62,    53,  -313,   199,   174,  -313,   175,   178,
     142,    18,  -313,  -313,   237,    72,  -313,   187,    27,    70,
     186,   194,  -313,   255,   200,   258,   258,   510,  -313,    22,
    -313,  -313,   253,     5,   214,   349,   218,  -313,    92,   219,
    -313,  -313,  -313,  -313,   220,  -313,  -313,  -313,  -313,  -313,
     224,   227,  -313,  -313,   217,  -313,  -313,  -313,  -313,  -313,
    -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,
     201,  -313,   291,    -7,  -313,   252,   600,   600,   600,   600,
    -313,   539,   190,  -313,  -313,   234,  -313,   600,  -313,  -313,
    -313,   628,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,
     292,  -313,  -313,  -313,  -313,  -313,  -313,  -313,   239,     8,
    -313,   143,   221,   143,  -313,   244,  -313,  -313,  -313,  -313,
      15,  -313,  -313,  -313,  -313,  -313,   600,  -313,   194,  -313,
     600,  -313,   247,   248,  -313,   250,  -313,  -313,   167,   308,
    -313,  -313,   101,  -313,  -313,  -313,  -313,  -313,  -313,   600,
     321,  -313,  -313,  -313,  -313,  -313,  -313,   145,  -313,   847,
     872,   257,   257,   684,   263,  -313,  -313,   264,   600,   600,
     600,   600,   600,   600,  -313,  -313,   600,   600,   600,   600,
     600,   600,   600,   600,   600,   600,   600,   600,   600,   600,
     600,   323,  -313,    94,  -313,  -313,     8,     8,    -9,  -313,
    -313,  -313,  -313,  -313,  -313,   267,    18,   481,   284,   713,
     481,  -313,   271,  -313,  -313,  -313,  -313,   600,   265,   268,
    -313,  -313,   273,    99,  -313,  -313,  -313,  -313,  -313,  -313,
     600,   653,  -313,   284,  -313,   279,   280,  -313,   184,   797,
     872,   872,   872,   198,   198,   600,   600,   266,   266,   105,
     847,   847,   847,   872,   266,   266,   257,   257,   105,   105,
     105,   283,  -313,  -313,   286,   289,    18,  -313,   288,  -313,
      90,     8,     8,     8,     8,     8,   296,   600,   290,   393,
    -313,  -313,    25,  -313,  -313,   481,  -313,  -313,  -313,   571,
    -313,  -313,   308,  -313,   190,   190,    25,   351,   299,  -313,
     600,  -313,  -313,   356,   822,   822,  -313,   358,    94,   337,
    -313,  -313,   113,   113,    30,  -313,  -313,   600,   309,   190,
     313,  -313,  -313,  -313,   365,  -313,   315,  -313,   108,  -313,
    -313,  -313,  -313,   318,   322,   325,  -313,   742,   324,   600,
    -313,  -313,  -313,  -313,   259,  -313,   771,  -313,  -313,  -313,
    -313,  -313,   157,  -313,  -313,  -313,  -313,   351,  -313,  -313,
    -313,  -313,  -313,   481,   150,   326,   327,   157,   349,   600,
    -313,   184,    22,  -313,   374,  -313,   328,  -313,  -313,  -313,
    -313,  -313,  -313,  -313,   171,  -313,  -313,  -313,   386,  -313,
     330,  -313,  -313
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    12,     0,     3,    11,     0,
      15,    13,     0,     4,    14,    34,   100,    20,    62,     6,
       0,     0,     0,     0,    98,    28,    26,    30,     0,    23,
      22,    24,    25,     0,     0,     0,    59,    60,     0,     6,
       8,   292,    78,     0,    17,    18,   110,   108,     0,    99,
       0,     0,     0,    19,     0,    36,   105,   113,    21,    62,
      67,    69,    70,    68,     0,     7,    98,     0,   293,    80,
      57,    16,    41,     0,    33,    32,    31,     0,     0,   103,
     104,   106,     0,     0,    61,     0,   111,     0,   294,     0,
      79,    58,     0,     0,   109,    55,     0,    42,    43,     0,
      38,     0,    35,    37,     0,   105,   101,     0,     0,    72,
       0,     0,   254,     0,     0,   223,   223,     0,    71,     0,
     280,   115,   113,   136,   129,     0,     0,   135,     0,     0,
     122,   123,   124,   128,     0,   121,   120,   119,   126,   118,
       0,     0,   278,   279,     0,   300,   299,    66,   301,   296,
     297,   298,    63,   306,   305,   303,   302,   304,    65,     9,
      57,   295,     0,   216,   217,   213,     0,     0,     0,     0,
     282,     0,     0,   144,   146,   173,   156,     0,   177,   263,
     176,   145,   186,   180,   184,   183,   185,   182,   181,   154,
     214,   188,   155,   215,    75,    76,    73,    74,     0,     0,
      45,     0,     0,     0,    39,     0,   102,   107,   130,   250,
     245,   248,   237,   249,   233,   274,     0,   260,     0,   234,
       0,   224,     0,     0,   221,     0,    72,   288,     0,     0,
     152,   151,     0,   131,   153,   114,   129,   271,   117,     0,
       0,   127,   125,   259,   116,   276,    64,     0,   157,   166,
     168,   169,   170,     0,     0,   189,   167,     0,     0,     0,
       0,     0,     0,     0,   192,   190,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   218,    83,    47,    46,     0,     0,    56,    29,
      44,    27,    40,   252,   241,     0,     0,     0,     0,   212,
       0,   255,     0,   219,   220,   222,    91,     0,     0,    88,
     290,    89,     0,     0,   284,   142,   143,   139,   140,   141,
       0,     0,   132,     0,   112,     0,   187,   165,     0,   147,
     179,   202,   201,   203,   204,     0,     0,   199,   200,   208,
     194,   195,   196,   178,   197,   198,   206,   205,   210,   207,
     209,     0,   175,    95,     0,    84,     0,    85,    92,    48,
       0,     0,     0,     0,     0,     0,     0,     0,   246,     0,
     257,   238,     0,   211,   261,     0,   235,   291,   281,     0,
     286,   283,     0,   137,     0,     0,     0,   159,   216,   213,
       0,   171,   264,   149,   193,   191,   174,    81,     0,    96,
      93,    54,    49,    53,    51,    50,    52,     0,     0,     0,
       0,   273,   272,   275,   267,   256,     0,    90,     0,   285,
     134,   133,   277,     0,     0,   160,   161,     0,     0,     0,
     148,    82,    77,    86,     0,    94,     0,   253,   247,   258,
     268,   262,   225,   216,   287,   163,   158,     0,   172,   265,
     150,    97,   242,     0,     0,     0,     0,   225,     0,     0,
     162,     0,     0,   269,   300,   231,     0,   230,   229,   236,
     226,   227,   164,   266,   136,   240,   239,   243,     0,   228,
       0,   232,   244
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -313,  -313,  -313,  -313,  -313,   369,  -313,  -313,  -313,  -313,
    -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,   -58,
    -313,  -313,  -313,   310,  -313,  -313,   209,  -313,  -266,  -313,
     400,  -313,  -313,   357,  -313,  -313,   -19,   -37,   -83,  -313,
    -313,   269,  -313,     2,  -313,  -313,  -313,  -267,  -313,  -313,
      28,  -313,    -1,  -313,  -313,  -313,   334,  -313,  -313,  -313,
    -313,  -313,  -283,  -313,  -313,   -39,  -313,  -313,  -313,  -115,
     -87,  -313,  -313,  -313,  -313,   -35,  -312,  -313,  -313,  -313,
    -313,   -17,  -313,  -313,  -313,  -310,  -313,  -156,  -313,  -313,
    -313,  -313,  -313,  -313,  -313,  -313,  -313,   210,    14,  -313,
    -313,  -313,  -313,   317,   -16,  -313,  -313,  -313,  -313,  -313,
    -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,
    -313,  -313,  -313,  -313,  -313,  -313,  -313,  -291,   -28,  -313,
    -313,  -313,  -313,  -313,  -313,  -313,  -313,  -313,  -122,    56,
     -82,  -313,  -313,  -313,  -313,  -313,  -313,  -313,    58,  -313,
    -313,    64,   -29,  -313,  -313,  -313,  -313,   -10,  -313,   -80
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    40,    66,     5,     7,    11,
      13,    35,    28,    29,    51,    30,    50,    31,    52,    76,
      32,    33,    54,    99,   100,    96,    97,    98,   288,   200,
      92,    21,    36,    37,    38,   246,   152,    64,   172,   198,
      93,    94,    22,   236,   432,   354,   355,   308,   309,   356,
     357,   435,    23,    24,    34,    81,    82,    48,    70,   159,
     160,    83,   125,   126,   385,   127,   232,   128,   320,    90,
     310,   174,   393,   430,   234,   129,   175,   176,   325,   424,
     425,   426,   459,   177,   178,   179,   180,   181,   182,   336,
     335,   183,   184,   185,   186,   187,   188,   217,   189,   190,
     130,   131,   132,   222,   456,   457,   458,   466,   133,   134,
     135,   416,   136,   297,   477,   211,   366,   462,   480,   294,
     409,   212,   295,   213,   137,   218,   375,   371,   138,   139,
     300,   414,   191,   257,   428,   461,   441,   453,   140,   413,
     192,   298,   323,   142,   228,   143,   229,   313,   314,   418,
     144,   311,    43,    68,   153,   154,   155,   156,   157,   193
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     123,   141,   173,   237,    55,   158,    69,    58,   233,   374,
     249,   250,   251,   252,   370,   253,   391,   370,   392,   102,
     359,   360,    42,    49,   284,   285,   411,    87,   209,    41,
     225,   372,   230,   231,    60,    61,   227,    62,   226,   -72,
     361,   362,   123,   141,   101,    25,    26,    77,   363,   103,
      27,    89,    46,     4,   364,   365,   386,   255,    78,   293,
     299,    47,    63,   195,   205,    86,   118,  -289,    -5,   196,
       6,   101,   286,  -138,  -138,   194,    41,    16,   197,   361,
     362,     3,   287,   321,   415,   124,     8,    88,    79,     9,
     256,    80,   370,   364,   365,   402,   403,   404,   405,   406,
     412,   210,   329,   330,   331,   332,   333,   334,    41,   353,
     337,   338,   339,   340,   341,   342,   343,   344,   345,   346,
     347,   348,   349,   350,   443,   145,   146,   164,   148,    12,
     149,   150,   151,   302,   315,   316,   317,   318,   319,   361,
     362,    14,   254,   289,  -289,   291,   -58,   363,   214,   391,
      39,   473,   389,   364,   365,   -98,    41,    74,    15,    75,
     239,   240,   463,    16,   -98,   401,    17,   464,   306,   465,
     370,   381,   382,   280,   281,    18,   364,   365,   162,   394,
     395,   296,   307,   163,   145,   146,   164,   148,    44,   149,
     150,   151,   110,   351,    45,   162,   454,   455,   230,   231,
     388,   145,   146,   164,   148,    16,   149,   150,   151,   110,
      53,   165,    56,    91,   123,   141,    57,   123,   141,   324,
     377,    59,    71,    67,    72,    85,   166,   167,   389,    73,
     168,   169,   119,   383,   427,   120,    89,    95,   170,   104,
     106,   171,   105,   161,   -87,   199,   201,   410,   202,   119,
     203,   436,   120,   268,   358,   170,   206,   208,   390,   368,
     215,   275,   276,   277,   278,   279,   280,   281,   216,   420,
     421,   219,  -282,   450,   220,   221,   145,   146,   147,   148,
     408,   149,   150,   151,   235,   306,   123,   141,   238,   241,
     242,   245,   123,   141,   438,   162,   243,   244,   -71,   307,
     163,   145,   146,   164,   148,   248,   149,   150,   151,   110,
    -171,   282,   268,   283,   292,   262,   263,   303,   304,   399,
     305,   268,   277,   278,   279,   280,   281,   312,   165,   275,
     276,   277,   278,   279,   280,   281,   471,   322,   327,   352,
     328,   379,   378,   166,   167,   367,   376,   168,   169,   119,
     107,   380,   120,   387,   158,   170,  -172,   108,   171,   -87,
     396,   397,   398,    41,   400,   109,   407,   423,  -251,   358,
     123,   141,   472,  -289,   110,   123,   141,   431,   111,   474,
     112,   113,   429,   434,   437,   439,   442,   114,  -270,  -270,
     115,   116,   117,   118,   107,   440,   445,   446,   447,   469,
     478,   108,   449,   481,   468,   482,   479,    41,    65,   109,
     204,   290,  -282,    20,   119,   451,    84,   120,   110,   121,
     122,  -270,   111,   475,   112,   113,   433,   476,   301,   247,
     460,   114,   444,   223,   115,   116,   117,   118,   107,   207,
     419,   470,   422,   417,   467,   108,     0,     0,     0,     0,
       0,    41,     0,   109,     0,     0,     0,     0,   119,     0,
       0,   120,   110,   121,   122,  -113,   111,     0,   112,   113,
       0,     0,     0,     0,     0,   114,     0,     0,   115,   116,
     117,   118,   107,     0,     0,     0,     0,     0,     0,   108,
       0,     0,     0,     0,     0,    41,     0,   109,     0,     0,
       0,     0,   119,     0,     0,   120,   110,   121,   122,  -270,
     111,     0,   112,   113,     0,     0,     0,     0,     0,   114,
       0,   162,   115,   116,   117,   118,   163,   145,   146,   164,
     148,     0,   149,   150,   151,   110,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   119,     0,     0,   120,
     162,   121,   369,    41,   165,   163,   145,   146,   164,   148,
       0,   149,   150,   151,   110,     0,     0,     0,     0,   166,
     167,     0,     0,   168,   169,   119,     0,     0,   120,     0,
     224,   170,   162,   165,   171,     0,   307,   163,   145,   146,
     164,   148,     0,   149,   150,   151,   110,     0,   166,   167,
       0,     0,   168,   169,   119,     0,     0,   120,     0,     0,
     170,   162,     0,   171,     0,   165,   163,   145,   146,   164,
     148,     0,   149,   150,   151,   110,     0,     0,     0,     0,
     166,   167,     0,     0,   168,   169,   119,     0,     0,   120,
       0,     0,   170,     0,   165,   171,     0,     0,     0,     0,
       0,     0,     0,     0,   258,     0,     0,     0,     0,   166,
     167,     0,     0,   168,   169,   119,     0,     0,   120,     0,
       0,   170,     0,   259,   171,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,     0,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   259,     0,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,     0,     0,     0,     0,     0,     0,   259,
     384,   260,   261,   262,   263,   264,   265,   266,   267,   268,
     269,   270,   271,     0,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,     0,     0,     0,     0,   259,   326,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,     0,     0,     0,     0,   259,   373,   260,
     261,   262,   263,   264,   265,   266,   267,   268,   269,   270,
     271,     0,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,     0,     0,     0,     0,   259,   448,   260,   261,
     262,   263,   264,   265,   266,   267,   268,   269,   270,   271,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   452,   259,     0,   260,   261,   262,   263,   264,   265,
     266,   267,   268,   269,   270,   271,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   259,     0,   260,
     261,   262,   263,     0,     0,   266,   267,   268,   269,   270,
     271,     0,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   259,     0,   260,   261,   262,   263,     0,     0,
     266,   267,   268,     0,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,  -290,     0,  -290,
    -290,   262,   263,     0,     0,   266,   267,   268,     0,     0,
       0,     0,  -290,   273,   274,   275,   276,   277,   278,   279,
     280,   281
};

static const yytype_int16 yycheck[] =
{
      83,    83,    89,   125,    33,    85,    43,    35,   123,   300,
     166,   167,   168,   169,   297,   171,   328,   300,   328,    77,
     286,   287,    20,    24,    16,    17,     1,    17,     1,    14,
     117,   298,    27,    28,    16,    17,   119,    19,    16,    46,
      49,    50,   125,   125,    73,     5,     6,    46,    57,    78,
      10,    46,     1,     3,    63,    64,   323,   172,    57,    44,
     216,    10,    44,    92,   101,    66,    44,    74,     0,    16,
      16,   100,    64,    68,    69,    13,    14,     9,    25,    49,
      50,     0,    74,   239,   375,    83,    70,    77,    16,     7,
     177,    19,   375,    63,    64,   361,   362,   363,   364,   365,
      75,    74,   258,   259,   260,   261,   262,   263,    14,    15,
     266,   267,   268,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,    16,    17,    18,    19,    20,    19,
      22,    23,    24,   220,    33,    34,    35,    36,    37,    49,
      50,    70,   171,   201,    74,   203,    14,    57,    78,   461,
      59,   461,    44,    63,    64,     1,    14,    14,     4,    16,
      68,    69,   453,     9,    10,    75,    12,    17,     1,    19,
     453,    72,    73,    68,    69,    21,    63,    64,    11,   335,
     336,   210,    15,    16,    17,    18,    19,    20,    70,    22,
      23,    24,    25,   280,    70,    11,    39,    40,    27,    28,
      16,    17,    18,    19,    20,     9,    22,    23,    24,    25,
      70,    44,    74,    12,   297,   297,    71,   300,   300,   247,
     307,    73,    70,    68,    71,    46,    59,    60,    44,    71,
      63,    64,    65,   320,   390,    68,    46,    16,    71,    46,
      75,    74,    73,    77,    77,    46,    72,   369,    73,    65,
      72,   407,    68,    55,   283,    71,    19,    70,    74,   296,
      74,    63,    64,    65,    66,    67,    68,    69,    74,   384,
     385,    16,    19,   429,    74,    17,    17,    18,    19,    20,
     367,    22,    23,    24,    70,     1,   369,   369,    70,    70,
      70,    74,   375,   375,   409,    11,    72,    70,    46,    15,
      16,    17,    18,    19,    20,    14,    22,    23,    24,    25,
      76,    19,    55,    74,    70,    49,    50,    70,    70,   356,
      70,    55,    65,    66,    67,    68,    69,    19,    44,    63,
      64,    65,    66,    67,    68,    69,   458,    16,    75,    16,
      76,    73,    77,    59,    60,    78,    75,    63,    64,    65,
       1,    78,    68,    74,   434,    71,    76,     8,    74,    75,
      77,    75,    73,    14,    76,    16,    70,    16,    78,   398,
     453,   453,   459,    74,    25,   458,   458,    19,    29,   462,
      31,    32,    26,    46,    75,    72,    71,    38,    39,    40,
      41,    42,    43,    44,     1,    30,    78,    75,    73,    72,
      26,     8,    78,    17,    78,    75,    78,    14,    39,    16,
     100,   202,    19,    13,    65,   434,    59,    68,    25,    70,
      71,    72,    29,   462,    31,    32,   398,   462,   218,   160,
     447,    38,   418,   116,    41,    42,    43,    44,     1,   105,
     382,   457,   386,   379,   454,     8,    -1,    -1,    -1,    -1,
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
       0,    80,    81,     0,     3,    86,    16,    87,    70,     7,
      82,    88,    19,    89,    70,     4,     9,    12,    21,    83,
     109,   110,   121,   131,   132,     5,     6,    10,    91,    92,
      94,    96,    99,   100,   133,    90,   111,   112,   113,    59,
      84,    14,   122,   231,    70,    70,     1,    10,   136,   131,
      95,    93,    97,    70,   101,   231,    74,    71,   207,    73,
      16,    17,    19,    44,   116,    84,    85,    68,   232,   116,
     137,    70,    71,    71,    14,    16,    98,    46,    57,    16,
      19,   134,   135,   140,   112,    46,   131,    17,    77,    46,
     148,    12,   109,   119,   120,    16,   104,   105,   106,   102,
     103,   231,    98,   231,    46,    73,    75,     1,     8,    16,
      25,    29,    31,    32,    38,    41,    42,    43,    44,    65,
      68,    70,    71,   117,   122,   141,   142,   144,   146,   154,
     179,   180,   181,   187,   188,   189,   191,   203,   207,   208,
     217,   219,   222,   224,   229,    17,    18,    19,    20,    22,
      23,    24,   115,   233,   234,   235,   236,   237,   238,   138,
     139,    77,    11,    16,    19,    44,    59,    60,    63,    64,
      71,    74,   117,   149,   150,   155,   156,   162,   163,   164,
     165,   166,   167,   170,   171,   172,   173,   174,   175,   177,
     178,   211,   219,   238,    13,   231,    16,    25,   118,    46,
     108,    72,    73,    72,   102,   116,    19,   135,    70,     1,
      74,   194,   200,   202,    78,    74,    74,   176,   204,    16,
      74,    17,   182,   182,    70,   149,    16,   117,   223,   225,
      27,    28,   145,   148,   153,    70,   122,   217,    70,    68,
      69,    70,    70,    72,    70,    74,   114,   120,    14,   166,
     166,   166,   166,   166,   231,   148,   149,   212,    26,    45,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    19,    74,    16,    17,    64,    74,   107,    98,
     105,    98,    70,    44,   198,   201,   231,   192,   220,   166,
     209,   176,   149,    70,    70,    70,     1,    15,   126,   127,
     149,   230,    19,   226,   227,    33,    34,    35,    36,    37,
     147,   166,    16,   221,   207,   157,    75,    75,    76,   166,
     166,   166,   166,   166,   166,   169,   168,   166,   166,   166,
     166,   166,   166,   166,   166,   166,   166,   166,   166,   166,
     166,   149,    16,    15,   124,   125,   128,   129,   231,   107,
     107,    49,    50,    57,    63,    64,   195,    78,   116,    71,
     141,   206,   126,    75,   206,   205,    75,   149,    77,    73,
      78,    72,    73,   149,    77,   143,   126,    74,    16,    44,
      74,   155,   164,   151,   166,   166,    77,    75,    73,   116,
      76,    75,   107,   107,   107,   107,   107,    70,   149,   199,
     217,     1,    75,   218,   210,   206,   190,   230,   228,   227,
     148,   148,   218,    16,   158,   159,   160,   166,   213,    26,
     152,    19,   123,   129,    46,   130,   166,    75,   148,    72,
      30,   215,    71,    16,   177,    78,    75,    73,    75,    78,
     166,   115,    70,   216,    39,    40,   183,   184,   185,   161,
     160,   214,   196,   206,    17,    19,   186,   236,    78,    72,
     183,   217,   149,   164,   117,   144,   154,   193,    26,    78,
     197,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    79,    81,    82,    83,    80,    84,    84,    85,    85,
      86,    86,    87,    87,    88,    89,    89,    89,    89,    89,
      90,    89,    91,    91,    91,    91,    93,    92,    95,    94,
      97,    96,    98,    98,   100,    99,   101,   101,   102,   102,
     103,   104,   104,   105,   105,   106,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   108,   108,   109,   109,   110,
     111,   111,   113,   114,   112,   115,   115,   116,   116,   116,
     116,   117,   117,   118,   118,   119,   119,   120,   121,   122,
     122,   123,   123,   124,   124,   125,   125,   126,   126,   127,
     127,   127,   128,   128,   129,   129,   130,   130,   131,   131,
     133,   132,   134,   134,   134,   135,   135,   135,   137,   136,
     136,   139,   138,   140,   140,   141,   141,   141,   141,   141,
     141,   141,   141,   141,   141,   141,   141,   141,   141,   141,
     141,   142,   143,   142,   142,   142,   145,   144,   146,   147,
     147,   147,   147,   147,   148,   149,   149,   151,   150,   152,
     152,   153,   153,   154,   155,   155,   155,   157,   156,   158,
     158,   159,   159,   161,   160,   162,   163,   163,   163,   163,
     163,   164,   164,   165,   165,   165,   166,   166,   166,   166,
     166,   166,   166,   166,   166,   166,   166,   166,   166,   166,
     168,   167,   169,   167,   170,   170,   170,   171,   171,   171,
     171,   172,   172,   173,   173,   174,   174,   175,   175,   175,
     175,   176,   176,   177,   177,   177,   177,   178,   178,   179,
     180,   181,   181,   182,   182,   183,   183,   184,   185,   185,
     186,   186,   186,   187,   188,   190,   189,   192,   191,   193,
     193,   195,   196,   197,   194,   198,   199,   198,   200,   200,
     200,   201,   201,   202,   204,   205,   203,   206,   206,   207,
     209,   210,   208,   212,   213,   214,   211,   215,   216,   215,
     217,   217,   218,   218,   220,   219,   221,   219,   219,   219,
     223,   222,   225,   224,   226,   226,   228,   227,   229,   229,
     230,   230,   231,   231,   232,   232,   233,   233,   234,   235,
     236,   237,   238,   238,   238,   238,   238
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,     8,     0,     2,     0,     3,
       0,     3,     0,     2,     3,     0,     4,     3,     3,     4,
       0,     4,     1,     1,     1,     1,     0,     6,     0,     6,
       0,     3,     1,     1,     0,     4,     1,     3,     1,     2,
       3,     0,     1,     1,     3,     2,     1,     1,     2,     3,
       3,     3,     3,     3,     3,     0,     2,     0,     1,     2,
       1,     3,     0,     0,     5,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     6,     2,     3,
       2,     0,     1,     0,     1,     1,     3,     0,     1,     1,
       3,     1,     1,     2,     3,     1,     0,     2,     0,     2,
       0,     5,     3,     1,     1,     0,     1,     3,     0,     3,
       1,     0,     3,     0,     3,     1,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     2,     1,     2,     1,     1,
       2,     2,     0,     5,     5,     1,     0,     4,     1,     1,
       1,     1,     1,     1,     2,     1,     1,     0,     5,     0,
       2,     1,     1,     2,     1,     1,     1,     0,     6,     0,
       1,     1,     3,     0,     4,     3,     2,     2,     2,     2,
       2,     1,     3,     1,     4,     3,     1,     1,     3,     3,
       1,     1,     1,     1,     1,     1,     1,     3,     1,     2,
       0,     4,     0,     4,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     1,     1,     1,     1,     1,     2,     3,
       3,     2,     3,     0,     1,     0,     2,     2,     3,     2,
       1,     1,     3,     2,     2,     0,     8,     0,     4,     1,
       1,     0,     0,     0,    10,     0,     0,     4,     1,     1,
       1,     2,     1,     5,     0,     0,     5,     1,     3,     4,
       0,     0,     6,     0,     0,     0,     8,     0,     0,     3,
       0,     2,     1,     1,     0,     5,     0,     5,     1,     1,
       0,     4,     0,     4,     1,     3,     0,     4,     2,     1,
       1,     2,     1,     2,     2,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1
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
#line 533 "Parser.y"
                {
				init_header();
			}
#line 2516 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 536 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2526 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 541 "Parser.y"
                                            {
				finalize_header();
			}
#line 2534 "parser.c"
    break;

  case 10: /* namespace: %empty  */
#line 554 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
#line 2542 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 557 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s, _yyCurrentComment ? stringbuf_getString(_yyCurrentComment) : 0);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2554 "parser.c"
    break;

  case 14: /* require: T_REQUIRE T_STRING ';'  */
#line 568 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2566 "parser.c"
    break;

  case 20: /* $@4: %empty  */
#line 581 "Parser.y"
                                                       { 
				_bInHeaderDeclaration = FALSE; 
				init_anonymousContext();
			}
#line 2575 "parser.c"
    break;

  case 21: /* global_declarations: global_declarations T_STATIC $@4 block  */
#line 584 "Parser.y"
                                { 
				_bInHeaderDeclaration = TRUE; 
				finalize_anonymousContext();
			}
#line 2584 "parser.c"
    break;

  case 26: /* $@5: %empty  */
#line 594 "Parser.y"
                            { parser_startTypeDescriptor(tc_struct); }
#line 2590 "parser.c"
    break;

  case 28: /* $@6: %empty  */
#line 596 "Parser.y"
                        { parser_startTypeDescriptor(tc_enum); }
#line 2596 "parser.c"
    break;

  case 30: /* $@7: %empty  */
#line 598 "Parser.y"
                                 { parser_startTypeDescriptor(tc_struct); }
#line 2602 "parser.c"
    break;

  case 32: /* typedef_identifier: T_IDENT  */
#line 600 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2610 "parser.c"
    break;

  case 33: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 604 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2618 "parser.c"
    break;

  case 34: /* $@8: %empty  */
#line 608 "Parser.y"
                       { parser_startTypeDescriptor(tc_union); }
#line 2624 "parser.c"
    break;

  case 36: /* union_types: type_name  */
#line 610 "Parser.y"
                       {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2632 "parser.c"
    break;

  case 37: /* union_types: union_types '|' type_name  */
#line 613 "Parser.y"
                                                    {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2640 "parser.c"
    break;

  case 40: /* struct_element: type_name variable_identifier ';'  */
#line 620 "Parser.y"
                                                  {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num, yyvsp[-2].ident.type);
			}
#line 2648 "parser.c"
    break;

  case 45: /* enum_value: T_IDENT opt_enum_assignment  */
#line 630 "Parser.y"
                                            {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num, PKS_VT_NUMBER);
			}
#line 2656 "parser.c"
    break;

  case 46: /* constant_integer_expression: T_NUM  */
#line 634 "Parser.y"
                                   {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2664 "parser.c"
    break;

  case 47: /* constant_integer_expression: T_IDENT  */
#line 637 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2673 "parser.c"
    break;

  case 48: /* constant_integer_expression: '-' constant_integer_expression  */
#line 641 "Parser.y"
                                                          {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2681 "parser.c"
    break;

  case 49: /* constant_integer_expression: constant_integer_expression T_SHIFT_LEFT constant_integer_expression  */
#line 644 "Parser.y"
                                                                                               {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2689 "parser.c"
    break;

  case 50: /* constant_integer_expression: constant_integer_expression '+' constant_integer_expression  */
#line 647 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num + yyvsp[0].payload.num;
			}
#line 2697 "parser.c"
    break;

  case 51: /* constant_integer_expression: constant_integer_expression '|' constant_integer_expression  */
#line 650 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num | yyvsp[0].payload.num;
			}
#line 2705 "parser.c"
    break;

  case 52: /* constant_integer_expression: constant_integer_expression '-' constant_integer_expression  */
#line 653 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num - yyvsp[0].payload.num;
			}
#line 2713 "parser.c"
    break;

  case 53: /* constant_integer_expression: constant_integer_expression T_SHIFT_RIGHT constant_integer_expression  */
#line 656 "Parser.y"
                                                                                                {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2721 "parser.c"
    break;

  case 54: /* constant_integer_expression: '(' constant_integer_expression ')'  */
#line 660 "Parser.y"
                        { 
				yyval.payload.num = yyvsp[-1].payload.num; 
			}
#line 2729 "parser.c"
    break;

  case 55: /* opt_enum_assignment: %empty  */
#line 664 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2737 "parser.c"
    break;

  case 56: /* opt_enum_assignment: T_ASSIGN constant_integer_expression  */
#line 667 "Parser.y"
                                                               {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2745 "parser.c"
    break;

  case 57: /* scope: %empty  */
#line 671 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2751 "parser.c"
    break;

  case 58: /* scope: T_STATIC  */
#line 672 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2757 "parser.c"
    break;

  case 62: /* $@9: %empty  */
#line 682 "Parser.y"
                { _bDefiningConst = 1; }
#line 2763 "parser.c"
    break;

  case 63: /* $@10: %empty  */
#line 682 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2769 "parser.c"
    break;

  case 64: /* constdef: $@9 variable_identifier T_ASSIGN constant_literal $@10  */
#line 683 "Parser.y"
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
#line 2786 "parser.c"
    break;

  case 65: /* constant_literal: simple_literal  */
#line 697 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2794 "parser.c"
    break;

  case 66: /* constant_literal: T_STRING  */
#line 700 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2803 "parser.c"
    break;

  case 67: /* variable_identifier: T_IDENT  */
#line 706 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2813 "parser.c"
    break;

  case 68: /* variable_identifier: T_VARIABLE  */
#line 711 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2824 "parser.c"
    break;

  case 69: /* variable_identifier: T_NUM  */
#line 717 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2835 "parser.c"
    break;

  case 70: /* variable_identifier: T_STRING  */
#line 723 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2844 "parser.c"
    break;

  case 71: /* variable_reference: T_VARIABLE  */
#line 729 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2852 "parser.c"
    break;

  case 72: /* variable_reference: T_IDENT  */
#line 732 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2863 "parser.c"
    break;

  case 73: /* macro_declaration: T_IDENT  */
#line 741 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2871 "parser.c"
    break;

  case 74: /* macro_declaration: T_FUNC  */
#line 744 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2881 "parser.c"
    break;

  case 75: /* macro_type: scope T_VOID  */
#line 750 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2894 "parser.c"
    break;

  case 76: /* macro_type: scope type_name  */
#line 759 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2907 "parser.c"
    break;

  case 77: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 769 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				compiler_addCrossReference(_compilerConfiguration, yyvsp[-4].ident.s, yylineno, TK_FUNCTION);
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2918 "parser.c"
    break;

  case 79: /* var_decl: type_name variable_identifier assignment_expression  */
#line 778 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2930 "parser.c"
    break;

  case 80: /* var_decl: type_name variable_identifier  */
#line 784 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2940 "parser.c"
    break;

  case 82: /* optional_description: T_STRING  */
#line 792 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2949 "parser.c"
    break;

  case 91: /* non_empty_parameters: error  */
#line 810 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2957 "parser.c"
    break;

  case 92: /* type_name_optional: type_name  */
#line 814 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2966 "parser.c"
    break;

  case 93: /* type_name_optional: type_name '?'  */
#line 818 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2975 "parser.c"
    break;

  case 94: /* argument_declaration: type_name_optional variable_identifier optional_default_arg_value  */
#line 823 "Parser.y"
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
#line 2997 "parser.c"
    break;

  case 95: /* argument_declaration: T_ELLIPSIS  */
#line 839 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 3007 "parser.c"
    break;

  case 96: /* optional_default_arg_value: %empty  */
#line 845 "Parser.y"
                            {
				yyval.payload.v.type = PKS_VT_AUTO;
				yyval.ident.stringIsAlloced = 0;
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3017 "parser.c"
    break;

  case 97: /* optional_default_arg_value: T_ASSIGN constant_literal  */
#line 851 "Parser.y"
                                                  {
				yyval.payload = yyvsp[0].payload;
				yyval.ident = yyvsp[0].ident;
			}
#line 3026 "parser.c"
    break;

  case 100: /* $@11: %empty  */
#line 859 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 3035 "parser.c"
    break;

  case 102: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 864 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 3043 "parser.c"
    break;

  case 103: /* annotation_value: T_IDENT  */
#line 866 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 3051 "parser.c"
    break;

  case 104: /* annotation_value: T_STRING  */
#line 868 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 3059 "parser.c"
    break;

  case 108: /* $@12: %empty  */
#line 877 "Parser.y"
                                         {
					init_native();
				}
#line 3067 "parser.c"
    break;

  case 109: /* native_function_definition: T_NATIVE $@12 macrostart  */
#line 879 "Parser.y"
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
#line 3099 "parser.c"
    break;

  case 110: /* native_function_definition: error  */
#line 905 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 3108 "parser.c"
    break;

  case 111: /* $@13: %empty  */
#line 910 "Parser.y"
                  { init_macroDefinition(); }
#line 3114 "parser.c"
    break;

  case 112: /* macro_definition: $@13 macrostart block  */
#line 911 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 3122 "parser.c"
    break;

  case 116: /* statement: call_expression ';'  */
#line 919 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3128 "parser.c"
    break;

  case 117: /* statement: assignment ';'  */
#line 920 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3134 "parser.c"
    break;

  case 118: /* statement: if_expression  */
#line 921 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3140 "parser.c"
    break;

  case 119: /* statement: while_expression  */
#line 922 "Parser.y"
                                           { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3146 "parser.c"
    break;

  case 120: /* statement: for_loop_expression  */
#line 923 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3152 "parser.c"
    break;

  case 121: /* statement: switch_expression  */
#line 924 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3158 "parser.c"
    break;

  case 126: /* statement: block  */
#line 929 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3164 "parser.c"
    break;

  case 127: /* statement: increment_expression ';'  */
#line 930 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3170 "parser.c"
    break;

  case 130: /* statement: error ';'  */
#line 933 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 3179 "parser.c"
    break;

  case 131: /* assignment: variable_reference assignment_expression  */
#line 938 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 3190 "parser.c"
    break;

  case 132: /* $@14: %empty  */
#line 945 "Parser.y"
                                                      {
				_assignedSlotType = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 3198 "parser.c"
    break;

  case 133: /* assignment: assignment_target '.' T_IDENT $@14 assignment_expression  */
#line 947 "Parser.y"
                                                      {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
				if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-2].ident.s, types_nameFor(_assignedSlotType));
				}
				freeident(&yyvsp[-2].ident);
			}
#line 3210 "parser.c"
    break;

  case 134: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 955 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3218 "parser.c"
    break;

  case 136: /* @15: %empty  */
#line 961 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3227 "parser.c"
    break;

  case 137: /* shorthand_assignment: variable_reference @15 shorthand_assignment_operator expression  */
#line 964 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3236 "parser.c"
    break;

  case 138: /* assignment_target: variable_reference  */
#line 969 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3245 "parser.c"
    break;

  case 139: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 975 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3251 "parser.c"
    break;

  case 140: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 976 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3257 "parser.c"
    break;

  case 141: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 977 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3263 "parser.c"
    break;

  case 142: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 978 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3269 "parser.c"
    break;

  case 143: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 979 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3275 "parser.c"
    break;

  case 144: /* assignment_expression: T_ASSIGN expression  */
#line 981 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3284 "parser.c"
    break;

  case 145: /* expression: binary_expression  */
#line 986 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3293 "parser.c"
    break;

  case 146: /* expression: range_expression  */
#line 990 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3302 "parser.c"
    break;

  case 147: /* $@16: %empty  */
#line 996 "Parser.y"
                                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3308 "parser.c"
    break;

  case 150: /* range_increment: T_DOTDOT binary_expression  */
#line 999 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3314 "parser.c"
    break;

  case 151: /* minusminus_plusplus: T_MINUSMINUS  */
#line 1002 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3320 "parser.c"
    break;

  case 152: /* minusminus_plusplus: T_PLUSPLUS  */
#line 1003 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3326 "parser.c"
    break;

  case 153: /* increment_expression: variable_reference minusminus_plusplus  */
#line 1006 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3335 "parser.c"
    break;

  case 154: /* simple_term: primary_expression  */
#line 1011 "Parser.y"
                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3344 "parser.c"
    break;

  case 155: /* simple_term: call_expression  */
#line 1015 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3352 "parser.c"
    break;

  case 156: /* simple_term: constructor_expression  */
#line 1018 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3360 "parser.c"
    break;

  case 157: /* @17: %empty  */
#line 1022 "Parser.y"
                                                {
				_currentStructConstructorType = yyvsp[0].ident.type;
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){_currentStructConstructorType});
				yyval.ident.type = _currentStructConstructorType;
			}
#line 3370 "parser.c"
    break;

  case 163: /* $@18: %empty  */
#line 1035 "Parser.y"
                                  {
					_assignedSlotType = parser_pushFieldIndexWithError(_currentStructConstructorType, yyvsp[-1].ident.s);
				}
#line 3378 "parser.c"
    break;

  case 164: /* constructor_argument: T_IDENT ':' $@18 expression  */
#line 1037 "Parser.y"
                                                   {
					_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
					if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
						yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-3].ident.s, 
						types_nameFor(_assignedSlotType));
					}
					freeident(&yyvsp[-3].ident);
				}
#line 3391 "parser.c"
    break;

  case 165: /* type_cast: '(' type_name ')'  */
#line 1046 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3400 "parser.c"
    break;

  case 166: /* unary_expression: '!' binary_expression  */
#line 1051 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3408 "parser.c"
    break;

  case 167: /* unary_expression: type_cast expression  */
#line 1054 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3417 "parser.c"
    break;

  case 168: /* unary_expression: '~' binary_expression  */
#line 1058 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = yyvsp[0].ident.type; }
#line 3423 "parser.c"
    break;

  case 169: /* unary_expression: '+' binary_expression  */
#line 1059 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3429 "parser.c"
    break;

  case 170: /* unary_expression: '-' binary_expression  */
#line 1060 "Parser.y"
                                                { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3438 "parser.c"
    break;

  case 171: /* sub_expression: simple_term  */
#line 1065 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3447 "parser.c"
    break;

  case 172: /* sub_expression: '(' binary_expression ')'  */
#line 1069 "Parser.y"
                                                    {
				yyval.payload.v = yyvsp[-1].payload.v;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3456 "parser.c"
    break;

  case 173: /* postfix_expression: simple_term  */
#line 1075 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3462 "parser.c"
    break;

  case 174: /* postfix_expression: binary_expression '[' expression ']'  */
#line 1076 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3472 "parser.c"
    break;

  case 175: /* postfix_expression: binary_expression '.' T_IDENT  */
#line 1082 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3482 "parser.c"
    break;

  case 176: /* binary_expression: postfix_expression  */
#line 1089 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3490 "parser.c"
    break;

  case 177: /* binary_expression: unary_expression  */
#line 1092 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3498 "parser.c"
    break;

  case 178: /* binary_expression: binary_expression '~' binary_expression  */
#line 1095 "Parser.y"
                                                                    { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); 
			}
#line 3507 "parser.c"
    break;

  case 179: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 1099 "Parser.y"
                                                                         { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); 
			}
#line 3516 "parser.c"
    break;

  case 180: /* binary_expression: bit_expression  */
#line 1103 "Parser.y"
                                         { yyval.ident.type = yyvsp[0].ident.type; }
#line 3522 "parser.c"
    break;

  case 181: /* binary_expression: multiplicative_expression  */
#line 1104 "Parser.y"
                                                    { yyval.ident.type = yyvsp[0].ident.type; }
#line 3528 "parser.c"
    break;

  case 182: /* binary_expression: additive_expression  */
#line 1105 "Parser.y"
                                              { yyval.ident.type = yyvsp[0].ident.type; }
#line 3534 "parser.c"
    break;

  case 183: /* binary_expression: equality_expression  */
#line 1106 "Parser.y"
                                              { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3540 "parser.c"
    break;

  case 184: /* binary_expression: relational_expression  */
#line 1107 "Parser.y"
                                                { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3546 "parser.c"
    break;

  case 185: /* binary_expression: shift_expression  */
#line 1108 "Parser.y"
                                           { yyval.ident.type = yyvsp[0].ident.type; }
#line 3552 "parser.c"
    break;

  case 186: /* binary_expression: logical_expression  */
#line 1109 "Parser.y"
                                             { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3558 "parser.c"
    break;

  case 187: /* binary_expression: '(' binary_expression ')'  */
#line 1110 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3564 "parser.c"
    break;

  case 188: /* binary_expression: ternary_expression  */
#line 1111 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3573 "parser.c"
    break;

  case 189: /* binary_expression: variable_reference assignment_expression  */
#line 1115 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3582 "parser.c"
    break;

  case 190: /* @19: %empty  */
#line 1121 "Parser.y"
                                                {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3591 "parser.c"
    break;

  case 191: /* logical_expression: binary_expression T_AND @19 binary_expression  */
#line 1124 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3600 "parser.c"
    break;

  case 192: /* @20: %empty  */
#line 1128 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3609 "parser.c"
    break;

  case 193: /* logical_expression: binary_expression T_OR @20 binary_expression  */
#line 1131 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3618 "parser.c"
    break;

  case 194: /* bit_expression: binary_expression '&' binary_expression  */
#line 1137 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type;
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); 
			}
#line 3627 "parser.c"
    break;

  case 195: /* bit_expression: binary_expression '|' binary_expression  */
#line 1141 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); 
			}
#line 3636 "parser.c"
    break;

  case 196: /* bit_expression: binary_expression '^' binary_expression  */
#line 1145 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); 
			}
#line 3645 "parser.c"
    break;

  case 197: /* relational_expression: binary_expression '<' binary_expression  */
#line 1151 "Parser.y"
                                                                { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3651 "parser.c"
    break;

  case 198: /* relational_expression: binary_expression '>' binary_expression  */
#line 1152 "Parser.y"
                                                                  { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3657 "parser.c"
    break;

  case 199: /* relational_expression: binary_expression T_LE binary_expression  */
#line 1153 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3663 "parser.c"
    break;

  case 200: /* relational_expression: binary_expression T_GE binary_expression  */
#line 1154 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3669 "parser.c"
    break;

  case 201: /* equality_expression: binary_expression T_EQ binary_expression  */
#line 1157 "Parser.y"
                                                                 { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3675 "parser.c"
    break;

  case 202: /* equality_expression: binary_expression T_NE binary_expression  */
#line 1158 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3681 "parser.c"
    break;

  case 203: /* shift_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 1161 "Parser.y"
                                                                                { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3687 "parser.c"
    break;

  case 204: /* shift_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 1162 "Parser.y"
                                                                            { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3693 "parser.c"
    break;

  case 205: /* additive_expression: binary_expression '-' binary_expression  */
#line 1165 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); 
			}
#line 3701 "parser.c"
    break;

  case 206: /* additive_expression: binary_expression '+' binary_expression  */
#line 1168 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3707 "parser.c"
    break;

  case 207: /* multiplicative_expression: binary_expression '/' binary_expression  */
#line 1171 "Parser.y"
                                                                        { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3713 "parser.c"
    break;

  case 208: /* multiplicative_expression: binary_expression T_POWER_TO binary_expression  */
#line 1172 "Parser.y"
                                                                         { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3719 "parser.c"
    break;

  case 209: /* multiplicative_expression: binary_expression '%' binary_expression  */
#line 1173 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3725 "parser.c"
    break;

  case 210: /* multiplicative_expression: binary_expression '*' binary_expression  */
#line 1174 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3734 "parser.c"
    break;

  case 212: /* condition: '(' binary_expression  */
#line 1182 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3742 "parser.c"
    break;

  case 213: /* primary_expression: T_VARIABLE  */
#line 1187 "Parser.y"
                                   {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3751 "parser.c"
    break;

  case 214: /* primary_expression: string  */
#line 1191 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3761 "parser.c"
    break;

  case 215: /* primary_expression: simple_literal  */
#line 1196 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3767 "parser.c"
    break;

  case 216: /* primary_expression: T_IDENT  */
#line 1197 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3778 "parser.c"
    break;

  case 217: /* string: T_STRING  */
#line 1204 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3784 "parser.c"
    break;

  case 218: /* string: string T_STRING  */
#line 1205 "Parser.y"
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
#line 3800 "parser.c"
    break;

  case 219: /* break: T_BREAK opt_num ';'  */
#line 1218 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3806 "parser.c"
    break;

  case 220: /* continue: T_CONTINUE opt_num ';'  */
#line 1220 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3816 "parser.c"
    break;

  case 221: /* return_expression: T_RETURN ';'  */
#line 1227 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3824 "parser.c"
    break;

  case 222: /* return_expression: T_RETURN expression ';'  */
#line 1230 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3832 "parser.c"
    break;

  case 223: /* opt_num: %empty  */
#line 1234 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3838 "parser.c"
    break;

  case 224: /* opt_num: T_NUM  */
#line 1235 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3844 "parser.c"
    break;

  case 229: /* case_selector: T_DEFAULT ':'  */
#line 1244 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3852 "parser.c"
    break;

  case 230: /* case_condition: integer_literal  */
#line 1249 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3860 "parser.c"
    break;

  case 231: /* case_condition: T_STRING  */
#line 1252 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3868 "parser.c"
    break;

  case 232: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1255 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3876 "parser.c"
    break;

  case 233: /* label: T_IDENT ':'  */
#line 1259 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3885 "parser.c"
    break;

  case 234: /* goto_expression: T_GOTO T_IDENT  */
#line 1265 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3894 "parser.c"
    break;

  case 235: /* $@21: %empty  */
#line 1272 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3904 "parser.c"
    break;

  case 236: /* switch_expression: T_SWITCH '(' expression ')' $@21 '{' case_clauses '}'  */
#line 1278 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3917 "parser.c"
    break;

  case 237: /* $@22: %empty  */
#line 1288 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3926 "parser.c"
    break;

  case 238: /* for_loop_expression: T_FOR for_clause $@22 local_block  */
#line 1291 "Parser.y"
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
#line 3943 "parser.c"
    break;

  case 241: /* $@23: %empty  */
#line 1307 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3951 "parser.c"
    break;

  case 242: /* $@24: %empty  */
#line 1309 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3959 "parser.c"
    break;

  case 243: /* $@25: %empty  */
#line 1311 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3968 "parser.c"
    break;

  case 244: /* for_to_clause: '(' opt_for_initializer $@23 ';' binary_expression ';' $@24 for_increment $@25 ')'  */
#line 1314 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3976 "parser.c"
    break;

  case 246: /* $@26: %empty  */
#line 1319 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3984 "parser.c"
    break;

  case 247: /* opt_for_initializer: type_name variable_identifier $@26 assignment_expression  */
#line 1321 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3992 "parser.c"
    break;

  case 248: /* for_clause: for_to_clause  */
#line 1325 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 4000 "parser.c"
    break;

  case 249: /* for_clause: in_clause  */
#line 1328 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 4008 "parser.c"
    break;

  case 250: /* for_clause: error  */
#line 1331 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 4019 "parser.c"
    break;

  case 251: /* in_clause_begin: type_name variable_identifier  */
#line 1338 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 4032 "parser.c"
    break;

  case 252: /* in_clause_begin: T_VARIABLE  */
#line 1347 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 4046 "parser.c"
    break;

  case 253: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1357 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 4059 "parser.c"
    break;

  case 254: /* $@27: %empty  */
#line 1367 "Parser.y"
                                {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 4067 "parser.c"
    break;

  case 255: /* $@28: %empty  */
#line 1369 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 4076 "parser.c"
    break;

  case 256: /* while_expression: T_WHILE $@27 condition $@28 local_block  */
#line 1372 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 4088 "parser.c"
    break;

  case 260: /* $@29: %empty  */
#line 1388 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 4097 "parser.c"
    break;

  case 261: /* $@30: %empty  */
#line 1391 "Parser.y"
                                      {
				_iflevel--;
			}
#line 4105 "parser.c"
    break;

  case 262: /* if_expression: T_IF condition $@29 local_block $@30 else_clause  */
#line 1393 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4114 "parser.c"
    break;

  case 263: /* $@31: %empty  */
#line 1398 "Parser.y"
                                   {
				if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor(yyvsp[0].ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			}
#line 4127 "parser.c"
    break;

  case 264: /* $@32: %empty  */
#line 1405 "Parser.y"
                                             {
				_iflevel--;
			}
#line 4135 "parser.c"
    break;

  case 265: /* $@33: %empty  */
#line 1407 "Parser.y"
                              {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			}
#line 4144 "parser.c"
    break;

  case 266: /* ternary_expression: sub_expression $@31 '?' sub_expression $@32 ':' $@33 sub_expression  */
#line 1410 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4155 "parser.c"
    break;

  case 267: /* else_clause: %empty  */
#line 1417 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4164 "parser.c"
    break;

  case 268: /* $@34: %empty  */
#line 1421 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4174 "parser.c"
    break;

  case 273: /* closing_paren: error  */
#line 1432 "Parser.y"
                                {
				yyerror("Missing closing parenthesis )");
				yyerrok;
			}
#line 4183 "parser.c"
    break;

  case 274: /* @35: %empty  */
#line 1437 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 4195 "parser.c"
    break;

  case 275: /* call_expression: T_FUNC '(' @35 parameter_list closing_paren  */
#line 1443 "Parser.y"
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
#line 4216 "parser.c"
    break;

  case 276: /* @36: %empty  */
#line 1459 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 4227 "parser.c"
    break;

  case 277: /* call_expression: function_id_or_pointer '(' @36 parameter_list closing_paren  */
#line 1464 "Parser.y"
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
#line 4243 "parser.c"
    break;

  case 278: /* call_expression: array_constructor  */
#line 1475 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 4251 "parser.c"
    break;

  case 279: /* call_expression: map_constructor  */
#line 1478 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 4259 "parser.c"
    break;

  case 280: /* @37: %empty  */
#line 1482 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 4269 "parser.c"
    break;

  case 281: /* array_constructor: '[' @37 parameter_list ']'  */
#line 1486 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 4279 "parser.c"
    break;

  case 282: /* @38: %empty  */
#line 1492 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 4289 "parser.c"
    break;

  case 283: /* map_constructor: '{' @38 map_associates '}'  */
#line 1496 "Parser.y"
                             {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 4299 "parser.c"
    break;

  case 286: /* @39: %empty  */
#line 1508 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 4310 "parser.c"
    break;

  case 288: /* function_id_or_pointer: '*' variable_reference  */
#line 1516 "Parser.y"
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
#line 4325 "parser.c"
    break;

  case 289: /* function_id_or_pointer: T_IDENT  */
#line 1527 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 4335 "parser.c"
    break;

  case 290: /* parameter: expression  */
#line 1533 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4341 "parser.c"
    break;

  case 291: /* parameter: T_ELLIPSIS expression  */
#line 1534 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4350 "parser.c"
    break;

  case 292: /* type_name: T_TYPE_IDENTIFIER  */
#line 1539 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4359 "parser.c"
    break;

  case 293: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1543 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4368 "parser.c"
    break;

  case 295: /* array_size: '[' T_NUM ']'  */
#line 1549 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4376 "parser.c"
    break;

  case 296: /* boolean_literal: T_TRUE  */
#line 1553 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4385 "parser.c"
    break;

  case 297: /* boolean_literal: T_FALSE  */
#line 1556 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4394 "parser.c"
    break;

  case 298: /* null_literal: T_NULL  */
#line 1561 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4403 "parser.c"
    break;

  case 299: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1566 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4412 "parser.c"
    break;

  case 300: /* integer_literal: T_NUM  */
#line 1571 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4421 "parser.c"
    break;

  case 301: /* character_literal: T_CHARACTER  */
#line 1576 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4431 "parser.c"
    break;

  case 302: /* simple_literal: integer_literal  */
#line 1582 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4444 "parser.c"
    break;

  case 303: /* simple_literal: float_literal  */
#line 1590 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4457 "parser.c"
    break;

  case 304: /* simple_literal: character_literal  */
#line 1598 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4470 "parser.c"
    break;

  case 305: /* simple_literal: null_literal  */
#line 1606 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4483 "parser.c"
    break;

  case 306: /* simple_literal: boolean_literal  */
#line 1614 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4496 "parser.c"
    break;


#line 4500 "parser.c"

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

#line 1622 "Parser.y"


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

