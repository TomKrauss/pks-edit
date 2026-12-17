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

#define		YY_EMIT(opCode, param)		_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, opCode, param);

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
static STRING_BUF*  _nativeMethodSignature;
static STRING_BUF*	_nativeMethodArgs;
IDENTIFIER_CONTEXT* _currentIdentifierContext;

static char* parser_signatureForType(PKS_VALUE_TYPE type) {
	char* pSig = "i";
	if (type == PKS_VT_STRING) {
		pSig = "s";
	} else if (type == PKS_VT_EDITOR_HANDLE) {
		pSig = "W";
	}
	return pSig;
}

static void parser_startNativeMethod(PKS_VALUE_TYPE t) {
	_nativeMethodSignature = stringbuf_create(128);
	_nativeMethodArgs = stringbuf_create(128);
	stringbuf_appendString(_nativeMethodSignature, parser_signatureForType(t));
}

static void parser_nativeMethodAddParam(PKS_VALUE_TYPE type, char* pszParamName, int bOptional) {
	if (stringbuf_size(_nativeMethodArgs) > 0) {
		stringbuf_appendChar(_nativeMethodArgs,',');
	}
	if (strcmp("...", pszParamName) == 0) {
		stringbuf_appendString(_nativeMethodArgs, pszParamName);
	} else {
		stringbuf_appendString(_nativeMethodSignature, parser_signatureForType(type));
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

static void parser_startTypeDescriptor(int bEnum) {
	_currentTypeDescriptor = calloc(1, sizeof *_currentTypeDescriptor);
	_currentTypeDescriptor->ptd_isEnumType = bEnum;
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
	_currentTypeDescriptor->ptd_name = pszTypename;
	types_register(-1, _currentTypeDescriptor);
	int nParams = 4;
	YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszTypename});
	YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=(char*)_currentTypeDescriptor->ptd_documentation});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_currentTypeDescriptor->ptd_isEnumType});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_currentTypeDescriptor->ptd_numberOfProperties});
	for (int i = 0; i < _currentTypeDescriptor->ptd_numberOfProperties; i++) {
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

static void parser_addTypeProperty(char* pszName, long nValue, PKS_VALUE_TYPE type) {
	if (_currentTypeDescriptor->ptd_numberOfProperties >= MAX_TYPE_PROPERTIES) {
		yyerror("Type too complex - to many struct elements / enum values.");
		return;
	}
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
	if (variableType == PKS_VT_AUTO || expressionType == PKS_VT_AUTO) {
	// cannot tell
		return 0;
	}
	if (variableType == PKS_VT_FLOAT || variableType == PKS_VT_NUMBER) {
		return expressionType != PKS_VT_FLOAT && expressionType != PKS_VT_NUMBER;
	}
	return expressionType != variableType;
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

static void parser_finalizeMacroDefinition(YYSTYPE *pYyval) {
	char* pszMacroName = pYyval->ident.s;
	bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lreturnid,0);
	bytecode_destroyAutoLabelNamePrefix(lreturnid,0);
	macro_validateMacroName(pszMacroName, -1, 1);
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


#line 522 "parser.c"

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
  YYSYMBOL_typedef = 90,                   /* typedef  */
  YYSYMBOL_struct_definition = 91,         /* struct_definition  */
  YYSYMBOL_92_4 = 92,                      /* $@4  */
  YYSYMBOL_enum_definition = 93,           /* enum_definition  */
  YYSYMBOL_94_5 = 94,                      /* $@5  */
  YYSYMBOL_native_type_definition = 95,    /* native_type_definition  */
  YYSYMBOL_96_6 = 96,                      /* $@6  */
  YYSYMBOL_typedef_identifier = 97,        /* typedef_identifier  */
  YYSYMBOL_struct_element_definitions = 98, /* struct_element_definitions  */
  YYSYMBOL_struct_element = 99,            /* struct_element  */
  YYSYMBOL_enum_value_definitions = 100,   /* enum_value_definitions  */
  YYSYMBOL_enum_values = 101,              /* enum_values  */
  YYSYMBOL_enum_value = 102,               /* enum_value  */
  YYSYMBOL_constant_integer_expression = 103, /* constant_integer_expression  */
  YYSYMBOL_opt_enum_assignment = 104,      /* opt_enum_assignment  */
  YYSYMBOL_scope = 105,                    /* scope  */
  YYSYMBOL_constants = 106,                /* constants  */
  YYSYMBOL_constant_list = 107,            /* constant_list  */
  YYSYMBOL_constdef = 108,                 /* constdef  */
  YYSYMBOL_109_7 = 109,                    /* $@7  */
  YYSYMBOL_110_8 = 110,                    /* $@8  */
  YYSYMBOL_constant_literal = 111,         /* constant_literal  */
  YYSYMBOL_variable_identifier = 112,      /* variable_identifier  */
  YYSYMBOL_variable_reference = 113,       /* variable_reference  */
  YYSYMBOL_macro_declaration = 114,        /* macro_declaration  */
  YYSYMBOL_macro_type = 115,               /* macro_type  */
  YYSYMBOL_macrostart = 116,               /* macrostart  */
  YYSYMBOL_global_var = 117,               /* global_var  */
  YYSYMBOL_var_decl = 118,                 /* var_decl  */
  YYSYMBOL_optional_description = 119,     /* optional_description  */
  YYSYMBOL_argument_list = 120,            /* argument_list  */
  YYSYMBOL_non_empty_arguments = 121,      /* non_empty_arguments  */
  YYSYMBOL_parameter_list = 122,           /* parameter_list  */
  YYSYMBOL_non_empty_parameters = 123,     /* non_empty_parameters  */
  YYSYMBOL_type_name_optional = 124,       /* type_name_optional  */
  YYSYMBOL_argument_declaration = 125,     /* argument_declaration  */
  YYSYMBOL_annotations = 126,              /* annotations  */
  YYSYMBOL_annotation = 127,               /* annotation  */
  YYSYMBOL_128_9 = 128,                    /* $@9  */
  YYSYMBOL_annotation_value = 129,         /* annotation_value  */
  YYSYMBOL_annotation_values = 130,        /* annotation_values  */
  YYSYMBOL_native_function_definition = 131, /* native_function_definition  */
  YYSYMBOL_132_10 = 132,                   /* $@10  */
  YYSYMBOL_macro_definition = 133,         /* macro_definition  */
  YYSYMBOL_134_11 = 134,                   /* $@11  */
  YYSYMBOL_var_decls = 135,                /* var_decls  */
  YYSYMBOL_statement = 136,                /* statement  */
  YYSYMBOL_assignment = 137,               /* assignment  */
  YYSYMBOL_138_12 = 138,                   /* $@12  */
  YYSYMBOL_shorthand_assignment = 139,     /* shorthand_assignment  */
  YYSYMBOL_140_13 = 140,                   /* @13  */
  YYSYMBOL_assignment_target = 141,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 142, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 143,    /* assignment_expression  */
  YYSYMBOL_expression = 144,               /* expression  */
  YYSYMBOL_range_expression = 145,         /* range_expression  */
  YYSYMBOL_146_14 = 146,                   /* $@14  */
  YYSYMBOL_range_increment = 147,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 148,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 149,     /* increment_expression  */
  YYSYMBOL_simple_term = 150,              /* simple_term  */
  YYSYMBOL_constructor_expression = 151,   /* constructor_expression  */
  YYSYMBOL_type_cast = 152,                /* type_cast  */
  YYSYMBOL_unary_expression = 153,         /* unary_expression  */
  YYSYMBOL_sub_expression = 154,           /* sub_expression  */
  YYSYMBOL_postfix_expression = 155,       /* postfix_expression  */
  YYSYMBOL_binary_expression = 156,        /* binary_expression  */
  YYSYMBOL_logical_expression = 157,       /* logical_expression  */
  YYSYMBOL_158_15 = 158,                   /* @15  */
  YYSYMBOL_159_16 = 159,                   /* @16  */
  YYSYMBOL_bit_expression = 160,           /* bit_expression  */
  YYSYMBOL_relational_expression = 161,    /* relational_expression  */
  YYSYMBOL_equality_expression = 162,      /* equality_expression  */
  YYSYMBOL_shift_expression = 163,         /* shift_expression  */
  YYSYMBOL_additive_expression = 164,      /* additive_expression  */
  YYSYMBOL_multiplicative_expression = 165, /* multiplicative_expression  */
  YYSYMBOL_condition = 166,                /* condition  */
  YYSYMBOL_primary_expression = 167,       /* primary_expression  */
  YYSYMBOL_string = 168,                   /* string  */
  YYSYMBOL_break = 169,                    /* break  */
  YYSYMBOL_continue = 170,                 /* continue  */
  YYSYMBOL_return_expression = 171,        /* return_expression  */
  YYSYMBOL_opt_num = 172,                  /* opt_num  */
  YYSYMBOL_case_clauses = 173,             /* case_clauses  */
  YYSYMBOL_case_clause = 174,              /* case_clause  */
  YYSYMBOL_case_selector = 175,            /* case_selector  */
  YYSYMBOL_case_condition = 176,           /* case_condition  */
  YYSYMBOL_label = 177,                    /* label  */
  YYSYMBOL_goto_expression = 178,          /* goto_expression  */
  YYSYMBOL_switch_expression = 179,        /* switch_expression  */
  YYSYMBOL_180_17 = 180,                   /* $@17  */
  YYSYMBOL_for_loop_expression = 181,      /* for_loop_expression  */
  YYSYMBOL_182_18 = 182,                   /* $@18  */
  YYSYMBOL_for_increment = 183,            /* for_increment  */
  YYSYMBOL_for_to_clause = 184,            /* for_to_clause  */
  YYSYMBOL_185_19 = 185,                   /* $@19  */
  YYSYMBOL_186_20 = 186,                   /* $@20  */
  YYSYMBOL_187_21 = 187,                   /* $@21  */
  YYSYMBOL_opt_for_initializer = 188,      /* opt_for_initializer  */
  YYSYMBOL_189_22 = 189,                   /* $@22  */
  YYSYMBOL_for_clause = 190,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 191,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 192,                /* in_clause  */
  YYSYMBOL_while_expression = 193,         /* while_expression  */
  YYSYMBOL_194_23 = 194,                   /* $@23  */
  YYSYMBOL_195_24 = 195,                   /* $@24  */
  YYSYMBOL_local_block = 196,              /* local_block  */
  YYSYMBOL_block = 197,                    /* block  */
  YYSYMBOL_if_expression = 198,            /* if_expression  */
  YYSYMBOL_199_25 = 199,                   /* $@25  */
  YYSYMBOL_200_26 = 200,                   /* $@26  */
  YYSYMBOL_ternary_expression = 201,       /* ternary_expression  */
  YYSYMBOL_202_27 = 202,                   /* $@27  */
  YYSYMBOL_203_28 = 203,                   /* $@28  */
  YYSYMBOL_204_29 = 204,                   /* $@29  */
  YYSYMBOL_else_clause = 205,              /* else_clause  */
  YYSYMBOL_206_30 = 206,                   /* $@30  */
  YYSYMBOL_stmntlist = 207,                /* stmntlist  */
  YYSYMBOL_closing_paren = 208,            /* closing_paren  */
  YYSYMBOL_call_expression = 209,          /* call_expression  */
  YYSYMBOL_210_31 = 210,                   /* @31  */
  YYSYMBOL_211_32 = 211,                   /* @32  */
  YYSYMBOL_array_constructor = 212,        /* array_constructor  */
  YYSYMBOL_213_33 = 213,                   /* @33  */
  YYSYMBOL_map_constructor = 214,          /* map_constructor  */
  YYSYMBOL_215_34 = 215,                   /* @34  */
  YYSYMBOL_map_associates = 216,           /* map_associates  */
  YYSYMBOL_map_associate = 217,            /* map_associate  */
  YYSYMBOL_218_35 = 218,                   /* @35  */
  YYSYMBOL_function_id_or_pointer = 219,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 220,                /* parameter  */
  YYSYMBOL_type_name = 221,                /* type_name  */
  YYSYMBOL_array_size = 222,               /* array_size  */
  YYSYMBOL_boolean_literal = 223,          /* boolean_literal  */
  YYSYMBOL_null_literal = 224,             /* null_literal  */
  YYSYMBOL_float_literal = 225,            /* float_literal  */
  YYSYMBOL_integer_literal = 226,          /* integer_literal  */
  YYSYMBOL_character_literal = 227,        /* character_literal  */
  YYSYMBOL_simple_literal = 228            /* simple_literal  */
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
#define YYLAST   886

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  79
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  150
/* YYNRULES -- Number of rules.  */
#define YYNRULES  290
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  459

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
       0,   479,   479,   482,   487,   479,   493,   494,   500,   501,
     504,   507,   515,   516,   518,   526,   527,   528,   529,   530,
     532,   533,   534,   536,   536,   538,   538,   540,   540,   542,
     546,   550,   551,   553,   557,   558,   560,   561,   563,   567,
     570,   574,   577,   580,   583,   586,   589,   592,   597,   600,
     604,   605,   609,   612,   613,   615,   615,   615,   629,   632,
     638,   643,   649,   655,   661,   664,   673,   676,   682,   691,
     700,   707,   709,   715,   721,   723,   728,   729,   732,   734,
     736,   737,   739,   740,   741,   745,   749,   754,   763,   769,
     770,   772,   772,   777,   779,   781,   785,   786,   787,   790,
     790,   819,   824,   824,   829,   830,   832,   833,   834,   835,
     836,   837,   838,   839,   840,   841,   842,   843,   844,   845,
     846,   847,   852,   859,   859,   869,   872,   875,   875,   883,
     889,   890,   891,   892,   893,   895,   900,   904,   910,   910,
     912,   913,   916,   917,   920,   925,   929,   932,   936,   941,
     946,   949,   953,   954,   955,   960,   964,   970,   971,   977,
     984,   987,   990,   994,   998,   999,  1000,  1001,  1002,  1003,
    1004,  1005,  1006,  1010,  1016,  1016,  1023,  1023,  1032,  1036,
    1040,  1046,  1047,  1048,  1049,  1052,  1053,  1056,  1057,  1060,
    1063,  1066,  1067,  1068,  1069,  1076,  1077,  1082,  1086,  1091,
    1092,  1099,  1100,  1112,  1115,  1122,  1125,  1129,  1130,  1132,
    1133,  1135,  1137,  1139,  1144,  1147,  1150,  1154,  1160,  1167,
    1166,  1183,  1183,  1199,  1200,  1202,  1204,  1206,  1202,  1213,
    1214,  1214,  1220,  1223,  1226,  1233,  1242,  1252,  1262,  1264,
    1262,  1276,  1278,  1280,  1283,  1286,  1283,  1293,  1300,  1302,
    1293,  1312,  1316,  1316,  1323,  1324,  1326,  1327,  1332,  1332,
    1354,  1354,  1370,  1373,  1377,  1377,  1387,  1387,  1398,  1400,
    1403,  1403,  1411,  1422,  1428,  1429,  1434,  1438,  1443,  1444,
    1448,  1451,  1456,  1461,  1466,  1471,  1477,  1485,  1493,  1501,
    1509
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
  "global_declarations", "typedef", "struct_definition", "$@4",
  "enum_definition", "$@5", "native_type_definition", "$@6",
  "typedef_identifier", "struct_element_definitions", "struct_element",
  "enum_value_definitions", "enum_values", "enum_value",
  "constant_integer_expression", "opt_enum_assignment", "scope",
  "constants", "constant_list", "constdef", "$@7", "$@8",
  "constant_literal", "variable_identifier", "variable_reference",
  "macro_declaration", "macro_type", "macrostart", "global_var",
  "var_decl", "optional_description", "argument_list",
  "non_empty_arguments", "parameter_list", "non_empty_parameters",
  "type_name_optional", "argument_declaration", "annotations",
  "annotation", "$@9", "annotation_value", "annotation_values",
  "native_function_definition", "$@10", "macro_definition", "$@11",
  "var_decls", "statement", "assignment", "$@12", "shorthand_assignment",
  "@13", "assignment_target", "shorthand_assignment_operator",
  "assignment_expression", "expression", "range_expression", "$@14",
  "range_increment", "minusminus_plusplus", "increment_expression",
  "simple_term", "constructor_expression", "type_cast", "unary_expression",
  "sub_expression", "postfix_expression", "binary_expression",
  "logical_expression", "@15", "@16", "bit_expression",
  "relational_expression", "equality_expression", "shift_expression",
  "additive_expression", "multiplicative_expression", "condition",
  "primary_expression", "string", "break", "continue", "return_expression",
  "opt_num", "case_clauses", "case_clause", "case_selector",
  "case_condition", "label", "goto_expression", "switch_expression",
  "$@17", "for_loop_expression", "$@18", "for_increment", "for_to_clause",
  "$@19", "$@20", "$@21", "opt_for_initializer", "$@22", "for_clause",
  "in_clause_begin", "in_clause", "while_expression", "$@23", "$@24",
  "local_block", "block", "if_expression", "$@25", "$@26",
  "ternary_expression", "$@27", "$@28", "$@29", "else_clause", "$@30",
  "stmntlist", "closing_paren", "call_expression", "@31", "@32",
  "array_constructor", "@33", "map_constructor", "@34", "map_associates",
  "map_associate", "@35", "function_id_or_pointer", "parameter",
  "type_name", "array_size", "boolean_literal", "null_literal",
  "float_literal", "integer_literal", "character_literal",
  "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-371)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-274)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -371,    62,    20,  -371,    33,  -371,   -34,    91,  -371,    82,
    -371,  -371,    54,   131,  -371,   186,  -371,  -371,  -371,    60,
     123,    69,    77,    46,   146,  -371,  -371,  -371,   110,  -371,
    -371,  -371,   109,   125,  -371,    23,    60,  -371,   121,  -371,
      23,  -371,  -371,  -371,  -371,   143,  -371,   135,   149,    49,
    -371,    27,  -371,  -371,  -371,  -371,  -371,   182,  -371,   102,
      -2,  -371,   187,   220,  -371,   221,   123,  -371,  -371,  -371,
     193,  -371,   168,   163,  -371,   583,  -371,   173,  -371,   514,
    -371,   116,    87,  -371,   196,   181,  -371,   185,   190,   123,
      23,   235,    27,  -371,  -371,  -371,  -371,  -371,  -371,  -371,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,   220,
    -371,   250,   -20,  -371,   194,   219,   514,   514,   514,   514,
      32,  -371,  -371,   421,   187,  -371,  -371,   197,  -371,   514,
    -371,  -371,  -371,   573,  -371,  -371,  -371,  -371,  -371,  -371,
    -371,  -371,   255,  -371,  -371,  -371,  -371,   201,  -371,  -371,
    -371,  -371,  -371,   202,    36,  -371,    49,   221,    49,  -371,
     207,  -371,  -371,  -371,   217,   212,  -371,   792,   817,   215,
     215,  -371,  -371,  -371,    98,   272,   629,   223,  -371,  -371,
     225,   514,   514,   514,   514,   514,   514,  -371,  -371,   514,
     514,   514,   514,   514,   514,   514,   514,   514,   514,   514,
     514,   514,   514,   514,   279,  -371,  -371,   150,  -371,  -371,
      36,    36,   124,  -371,  -371,  -371,  -371,  -371,  -371,   224,
     192,  -371,   514,   227,   233,  -371,  -371,   229,    95,  -371,
     232,  -371,   545,   742,   817,   817,   817,   528,   528,   514,
     514,   180,   180,   108,   792,   792,   792,   817,   180,   180,
     215,   215,   108,   108,   108,   239,  -371,   192,  -371,   243,
     246,    23,  -371,   248,  -371,    96,    36,    36,    36,    36,
      36,   339,  -371,    16,  -371,  -371,   452,  -371,  -371,   272,
     251,  -371,   514,  -371,  -371,   302,   767,   767,  -371,    16,
     310,   150,  -371,  -371,  -371,   138,   138,   136,  -371,  -371,
     260,    18,   -17,   257,  -371,   316,   263,   317,   317,   483,
    -371,   327,    80,   282,   271,   284,  -371,   126,   286,  -371,
    -371,  -371,  -371,   288,  -371,  -371,  -371,  -371,  -371,   277,
     289,  -371,  -371,  -371,  -371,    11,  -371,   658,   287,   514,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,     0,  -371,  -371,
    -371,  -371,   514,  -371,   257,  -371,   514,  -371,   296,   297,
    -371,   299,  -371,  -371,   189,  -371,  -371,  -371,  -371,  -371,
    -371,   514,   356,  -371,  -371,  -371,  -371,  -371,  -371,  -371,
    -371,  -371,  -371,  -371,   295,    23,   387,   687,   387,  -371,
     300,  -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,   514,
     598,  -371,   545,   304,   514,   298,   319,  -371,  -371,  -371,
    -371,   387,  -371,  -371,   187,   187,  -371,   514,   303,   187,
     307,   355,  -371,   315,  -371,  -371,   716,  -371,  -371,  -371,
    -371,  -371,   165,  -371,   387,   117,   314,   321,   165,   271,
      32,  -371,   368,  -371,   318,  -371,  -371,  -371,  -371,  -371,
     191,  -371,  -371,  -371,   380,  -371,   323,  -371,  -371
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    12,     0,     3,    11,     0,
      15,    13,     0,     4,    14,     0,    91,    51,    55,     6,
       0,     0,     0,     0,    89,    25,    23,    27,     0,    21,
      20,    22,     0,    52,    53,     0,     6,     8,   276,    71,
       0,    17,    18,   101,    99,     0,    90,     0,     0,     0,
      19,    96,    55,    60,    62,    63,    61,     0,     7,    89,
       0,   277,    73,    50,    16,    34,     0,    30,    29,    28,
      94,    95,    97,     0,    54,     0,   102,     0,   278,     0,
      72,     0,     0,   100,    48,     0,    35,    36,     0,    31,
       0,     0,    96,    92,   284,   283,    59,   285,   280,   281,
     282,    56,   290,   289,   287,   286,   288,    58,     9,    50,
     279,     0,   200,   201,     0,   197,     0,     0,     0,     0,
       0,   264,   266,     0,     0,   135,   137,   157,   147,     0,
     161,   247,   160,   136,   170,   164,   168,   167,   169,   166,
     165,   145,   198,   172,   146,   262,   263,     0,   199,    68,
      69,    66,    67,     0,     0,    38,     0,     0,     0,    32,
       0,    93,    98,    57,     0,     0,   258,   150,   152,   153,
     154,    65,    64,   272,     0,     0,     0,     0,   173,   151,
       0,     0,     0,     0,     0,     0,     0,   176,   174,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   202,   260,    76,    40,    39,
       0,     0,    49,    26,    37,    24,    33,   104,   103,     0,
       0,    84,     0,     0,    81,   274,    82,     0,     0,   268,
     171,   149,     0,   138,   163,   186,   185,   187,   188,     0,
       0,   183,   184,   192,   178,   179,   180,   162,   181,   182,
     190,   189,   194,   191,   193,     0,   159,     0,    88,     0,
      77,     0,    78,    85,    41,     0,     0,     0,     0,     0,
       0,     0,   148,     0,   275,   265,     0,   270,   267,     0,
     200,   197,     0,   155,   248,   140,   177,   175,   158,     0,
      74,     0,    87,    86,    47,    42,    46,    44,    43,    45,
       0,     0,    65,     0,   238,     0,     0,   207,   207,     0,
     106,   104,   127,   120,     0,     0,   126,     0,     0,   113,
     114,   115,   119,     0,   112,   111,   110,   117,   109,     0,
       0,   257,   256,   259,    83,     0,   269,     0,     0,     0,
     139,   261,    75,    70,    79,   121,   234,   229,   232,   221,
     233,   217,     0,   244,     0,   218,     0,   208,     0,     0,
     205,     0,   143,   142,     0,   122,   144,   105,   120,   255,
     108,     0,     0,   118,   116,   243,   107,   200,   271,   156,
     249,   141,   236,   225,     0,     0,     0,   196,     0,   239,
       0,   203,   204,   206,   133,   134,   130,   131,   132,     0,
       0,   123,     0,     0,     0,   230,     0,   241,   222,   195,
     245,     0,   219,   128,     0,     0,   250,     0,     0,     0,
       0,   251,   240,     0,   125,   124,     0,   237,   231,   242,
     252,   246,   209,   226,     0,     0,     0,     0,   209,     0,
       0,   253,   284,   215,     0,   214,   213,   220,   210,   211,
     127,   224,   223,   227,     0,   212,     0,   216,   228
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -371,  -371,  -371,  -371,  -371,   363,  -371,  -371,  -371,  -371,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,   -52,   311,
    -371,  -371,   245,  -371,  -173,  -371,   392,  -371,  -371,   354,
    -371,  -371,  -371,   -40,  -117,  -371,  -371,   305,  -371,   -10,
    -371,  -371,  -371,  -199,  -371,  -371,   122,     1,  -371,  -371,
    -371,   325,  -371,  -371,  -371,  -371,  -371,  -366,  -371,  -371,
     -32,  -371,  -371,  -371,  -122,   -78,  -371,  -371,  -371,  -371,
     -25,  -224,  -371,  -371,  -371,  -220,  -371,  -112,  -371,  -371,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,    66,    86,  -371,
    -371,  -371,  -371,   114,   -15,  -371,  -371,  -371,  -371,  -371,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,  -370,   262,  -371,
    -371,  -371,  -371,  -371,  -371,  -371,  -371,  -371,  -301,   144,
    -255,  -371,  -371,  -371,  -371,  -371,  -371,  -371,   145,  -371,
    -371,   151,   -57,  -371,  -371,  -371,  -371,    -1,  -371,   361
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    37,    59,     5,     7,    11,
      13,    28,    29,    48,    30,    47,    31,    49,    69,    88,
      89,    85,    86,    87,   212,   155,    81,    21,    33,    34,
      35,   163,   101,    57,   124,   153,    82,    83,    22,   368,
     343,   259,   260,   223,   224,   261,   262,    23,    24,    32,
      72,    73,    45,    63,   108,   109,   271,   314,   315,   415,
     316,   364,   317,   399,    80,   225,   126,   285,   340,   366,
     318,   127,   128,   129,   130,   131,   132,   133,   134,   240,
     239,   135,   136,   137,   138,   139,   140,   353,   141,   142,
     319,   320,   321,   358,   437,   438,   439,   444,   322,   323,
     324,   423,   325,   386,   453,   348,   403,   440,   456,   383,
     419,   349,   384,   350,   326,   354,   411,   408,   327,   328,
     388,   421,   143,   180,   338,   402,   431,   434,   329,   333,
     144,   220,   257,   145,   174,   146,   175,   228,   229,   335,
     147,   226,    40,    61,   102,   103,   104,   105,   106,   148
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      62,   125,   178,   173,   167,   168,   169,   170,   283,    90,
      39,   176,   284,   369,    38,    77,   330,   331,   410,   346,
     407,   273,   407,     4,   150,    46,   -65,   377,    94,    95,
     113,    97,    90,    98,    99,   100,     8,   264,   265,    53,
      54,   422,    55,    70,   382,   407,    71,    43,   171,     6,
     160,   179,   208,   209,  -273,   281,    44,  -273,   289,   330,
      76,   351,     3,    67,   441,    68,   177,    56,   407,   233,
     234,   235,   236,   237,   238,    78,   172,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   332,   347,   295,   296,   297,   298,   299,     9,   221,
     210,    12,    -5,   151,   213,   420,   215,   362,   363,   111,
     211,    16,   152,   222,   112,    94,    95,   113,    97,    36,
      98,    99,   100,   114,    14,   255,    79,   286,   287,   149,
      38,   330,   -89,   330,   442,    15,   443,    38,   449,    41,
      16,   -89,   115,    17,   274,   266,   267,    42,  -129,  -129,
     263,   330,    18,   268,   312,    16,   330,   116,   117,   269,
     270,   118,   119,   120,    38,   258,   121,   278,   279,   122,
     337,   294,   123,   266,   267,   -80,   203,   204,   283,   330,
      50,   268,   416,    51,   330,   266,   267,   269,   270,    60,
     365,    25,    26,   221,   371,   372,    27,   312,    52,   269,
     270,   269,   270,   111,   435,   436,    65,   222,   112,    94,
      95,   113,    97,    64,    98,    99,   100,   114,   362,   363,
      66,   292,   394,   395,   396,   397,   398,   381,    75,   185,
     186,   361,    17,    79,   263,   191,   115,    84,    93,    91,
     387,    92,   154,   198,   199,   200,   201,   202,   203,   204,
     110,   116,   117,   156,   161,   118,   119,   120,   157,   400,
     121,   313,   158,   122,   165,   -64,   123,   -80,   166,   312,
     191,   312,   300,  -155,   205,   206,   207,   216,   390,   301,
     200,   201,   202,   203,   204,    38,   219,   302,   217,   312,
     385,   227,   424,   425,   312,   256,   114,   428,   231,   272,
     303,   232,   304,   305,   275,   426,   276,   277,  -156,   306,
    -254,  -254,   307,   308,   309,   172,   288,   312,   290,   291,
     300,   413,   312,   450,   293,  -273,   418,   301,   339,   342,
     345,   352,   355,    38,   357,   302,   120,   356,  -266,   121,
     300,   310,   311,  -254,   114,   405,  -266,   301,   303,   375,
     304,   305,   367,    38,   370,   302,   373,   306,   374,   376,
     307,   308,   309,   172,   114,   380,   391,   392,   303,   393,
     304,   305,   401,   404,   417,   412,  -235,   306,   427,   429,
     307,   308,   309,   172,   120,   430,   432,   121,   300,   310,
     311,  -104,   446,   447,   454,   301,   455,   457,   458,    58,
     159,    38,   214,   302,   120,    20,    74,   121,   451,   310,
     311,  -254,   114,   344,   164,   452,   303,   162,   304,   305,
     389,   378,   359,   448,   336,   306,   218,   334,   307,   308,
     309,   172,   111,   341,   445,    38,   107,   112,    94,    95,
     113,    97,     0,    98,    99,   100,   114,     0,     0,     0,
       0,     0,   120,     0,     0,   121,     0,   310,   406,     0,
       0,     0,     0,   111,     0,   115,     0,   222,   112,    94,
      95,   113,    97,     0,    98,    99,   100,   114,     0,     0,
     116,   117,     0,     0,   118,   119,   120,     0,     0,   121,
       0,     0,   122,     0,   111,   123,   115,     0,     0,   112,
      94,    95,   113,    97,     0,    98,    99,   100,   114,     0,
       0,   116,   117,     0,     0,   118,   119,   120,     0,     0,
     121,     0,     0,   122,     0,   111,   123,   115,     0,     0,
     112,    94,    95,   113,    97,     0,    98,    99,   100,   114,
       0,     0,   116,   117,     0,     0,   118,   119,   120,     0,
       0,   121,     0,   360,   122,     0,   111,   123,   115,     0,
       0,   280,    94,    95,   113,    97,     0,    98,    99,   100,
     114,     0,     0,   116,   117,     0,     0,   118,   119,   120,
       0,     0,   121,   191,     0,   122,     0,     0,   123,   281,
       0,   198,   199,   200,   201,   202,   203,   204,     0,   181,
      94,    95,    96,    97,     0,    98,    99,   100,     0,     0,
     120,     0,     0,   121,     0,     0,   122,     0,   182,   282,
     183,   184,   185,   186,   187,   188,   189,   190,   191,   192,
     193,   194,     0,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   182,     0,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,     0,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,     0,     0,
       0,     0,     0,     0,   182,   414,   183,   184,   185,   186,
     187,   188,   189,   190,   191,   192,   193,   194,     0,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,     0,
       0,     0,     0,   182,   230,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,     0,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,     0,     0,
       0,     0,   182,   379,   183,   184,   185,   186,   187,   188,
     189,   190,   191,   192,   193,   194,     0,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,     0,     0,     0,
       0,   182,   409,   183,   184,   185,   186,   187,   188,   189,
     190,   191,   192,   193,   194,     0,   195,   196,   197,   198,
     199,   200,   201,   202,   203,   204,   433,   182,     0,   183,
     184,   185,   186,   187,   188,   189,   190,   191,   192,   193,
     194,     0,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   182,     0,   183,   184,   185,   186,     0,     0,
     189,   190,   191,   192,   193,   194,     0,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   182,     0,   183,
     184,   185,   186,     0,     0,   189,   190,   191,     0,     0,
       0,     0,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,  -274,     0,  -274,  -274,   185,   186,     0,     0,
     189,   190,   191,     0,     0,     0,     0,  -274,   196,   197,
     198,   199,   200,   201,   202,   203,   204
};

static const yytype_int16 yycheck[] =
{
      40,    79,   124,   120,   116,   117,   118,   119,   232,    66,
      20,   123,   232,   314,    14,    17,   271,     1,   388,     1,
     386,   220,   388,     3,    81,    24,    46,    16,    17,    18,
      19,    20,    89,    22,    23,    24,    70,   210,   211,    16,
      17,   411,    19,    16,    44,   411,    19,     1,    16,    16,
      90,   129,    16,    17,    74,    44,    10,    74,   257,   314,
      59,    78,     0,    14,   434,    16,   123,    44,   434,   181,
     182,   183,   184,   185,   186,    77,    44,   189,   190,   191,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,    75,    74,   266,   267,   268,   269,   270,     7,     1,
      64,    19,     0,    16,   156,   406,   158,    27,    28,    11,
      74,     9,    25,    15,    16,    17,    18,    19,    20,    59,
      22,    23,    24,    25,    70,   203,    46,   239,   240,    13,
      14,   386,     1,   388,    17,     4,    19,    14,   439,    70,
       9,    10,    44,    12,   222,    49,    50,    70,    68,    69,
     207,   406,    21,    57,   271,     9,   411,    59,    60,    63,
      64,    63,    64,    65,    14,    15,    68,    72,    73,    71,
     282,    75,    74,    49,    50,    77,    68,    69,   402,   434,
      70,    57,   402,    74,   439,    49,    50,    63,    64,    68,
     312,     5,     6,     1,    68,    69,    10,   314,    73,    63,
      64,    63,    64,    11,    39,    40,    71,    15,    16,    17,
      18,    19,    20,    70,    22,    23,    24,    25,    27,    28,
      71,   261,    33,    34,    35,    36,    37,   339,    46,    49,
      50,   309,    12,    46,   291,    55,    44,    16,    75,    46,
     352,    73,    46,    63,    64,    65,    66,    67,    68,    69,
      77,    59,    60,    72,    19,    63,    64,    65,    73,   371,
      68,   271,    72,    71,    14,    46,    74,    75,    74,   386,
      55,   388,     1,    76,    19,    74,    74,    70,   356,     8,
      65,    66,    67,    68,    69,    14,    74,    16,    71,   406,
     347,    19,   414,   415,   411,    16,    25,   419,    75,    75,
      29,    76,    31,    32,    77,   417,    73,    78,    76,    38,
      39,    40,    41,    42,    43,    44,    77,   434,    75,    73,
       1,   399,   439,   440,    76,    74,   404,     8,    26,    19,
      70,    74,    16,    14,    17,    16,    65,    74,    19,    68,
       1,    70,    71,    72,    25,   385,    19,     8,    29,    72,
      31,    32,    70,    14,    70,    16,    70,    38,    70,    70,
      41,    42,    43,    44,    25,    78,    70,    70,    29,    70,
      31,    32,    16,    78,    70,    75,    78,    38,    75,    72,
      41,    42,    43,    44,    65,    30,    71,    68,     1,    70,
      71,    72,    78,    72,    26,     8,    78,    17,    75,    36,
      89,    14,   157,    16,    65,    13,    52,    68,   440,    70,
      71,    72,    25,   291,   109,   440,    29,    92,    31,    32,
     354,   335,   308,   438,   279,    38,   164,   276,    41,    42,
      43,    44,    11,   289,   435,    14,    75,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    -1,    -1,    -1,
      -1,    -1,    65,    -1,    -1,    68,    -1,    70,    71,    -1,
      -1,    -1,    -1,    11,    -1,    44,    -1,    15,    16,    17,
      18,    19,    20,    -1,    22,    23,    24,    25,    -1,    -1,
      59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,
      -1,    -1,    71,    -1,    11,    74,    44,    -1,    -1,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    -1,
      -1,    59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,
      68,    -1,    -1,    71,    -1,    11,    74,    44,    -1,    -1,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      -1,    -1,    59,    60,    -1,    -1,    63,    64,    65,    -1,
      -1,    68,    -1,    70,    71,    -1,    11,    74,    44,    -1,
      -1,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    -1,    -1,    59,    60,    -1,    -1,    63,    64,    65,
      -1,    -1,    68,    55,    -1,    71,    -1,    -1,    74,    44,
      -1,    63,    64,    65,    66,    67,    68,    69,    -1,    26,
      17,    18,    19,    20,    -1,    22,    23,    24,    -1,    -1,
      65,    -1,    -1,    68,    -1,    -1,    71,    -1,    45,    74,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    45,    -1,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    -1,    -1,
      -1,    -1,    -1,    -1,    45,    77,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    -1,    45,    75,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    -1,    -1,
      -1,    -1,    45,    75,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      -1,    45,    75,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    45,    -1,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    45,    -1,    47,    48,    49,    50,    -1,    -1,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    45,    -1,    47,
      48,    49,    50,    -1,    -1,    53,    54,    55,    -1,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    45,    -1,    47,    48,    49,    50,    -1,    -1,
      53,    54,    55,    -1,    -1,    -1,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    80,    81,     0,     3,    86,    16,    87,    70,     7,
      82,    88,    19,    89,    70,     4,     9,    12,    21,    83,
     105,   106,   117,   126,   127,     5,     6,    10,    90,    91,
      93,    95,   128,   107,   108,   109,    59,    84,    14,   118,
     221,    70,    70,     1,    10,   131,   126,    94,    92,    96,
      70,    74,    73,    16,    17,    19,    44,   112,    84,    85,
      68,   222,   112,   132,    70,    71,    71,    14,    16,    97,
      16,    19,   129,   130,   108,    46,   126,    17,    77,    46,
     143,   105,   115,   116,    16,   100,   101,   102,    98,    99,
     221,    46,    73,    75,    17,    18,    19,    20,    22,    23,
      24,   111,   223,   224,   225,   226,   227,   228,   133,   134,
      77,    11,    16,    19,    25,    44,    59,    60,    63,    64,
      65,    68,    71,    74,   113,   144,   145,   150,   151,   152,
     153,   154,   155,   156,   157,   160,   161,   162,   163,   164,
     165,   167,   168,   201,   209,   212,   214,   219,   228,    13,
     221,    16,    25,   114,    46,   104,    72,    73,    72,    98,
     112,    19,   130,   110,   116,    14,    74,   156,   156,   156,
     156,    16,    44,   113,   213,   215,   156,   221,   143,   144,
     202,    26,    45,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    19,    74,    74,    16,    17,
      64,    74,   103,    97,   101,    97,    70,    71,   197,    74,
     210,     1,    15,   122,   123,   144,   220,    19,   216,   217,
      75,    75,    76,   156,   156,   156,   156,   156,   156,   159,
     158,   156,   156,   156,   156,   156,   156,   156,   156,   156,
     156,   156,   156,   156,   156,   144,    16,   211,    15,   120,
     121,   124,   125,   221,   103,   103,    49,    50,    57,    63,
      64,   135,    75,   122,   144,    77,    73,    78,    72,    73,
      16,    44,    74,   150,   154,   146,   156,   156,    77,   122,
      75,    73,   112,    76,    75,   103,   103,   103,   103,   103,
       1,     8,    16,    29,    31,    32,    38,    41,    42,    43,
      70,    71,   113,   118,   136,   137,   139,   141,   149,   169,
     170,   171,   177,   178,   179,   181,   193,   197,   198,   207,
     209,     1,    75,   208,   220,   218,   217,   156,   203,    26,
     147,   208,    19,   119,   125,    70,     1,    74,   184,   190,
     192,    78,    74,   166,   194,    16,    74,    17,   172,   172,
      70,   144,    27,    28,   140,   143,   148,    70,   118,   207,
      70,    68,    69,    70,    70,    72,    70,    16,   167,    75,
      78,   156,    44,   188,   191,   221,   182,   156,   199,   166,
     144,    70,    70,    70,    33,    34,    35,    36,    37,   142,
     156,    16,   204,   185,    78,   112,    71,   136,   196,    75,
     196,   195,    75,   144,    77,   138,   154,    70,   144,   189,
     207,   200,   196,   180,   143,   143,   156,    75,   143,    72,
      30,   205,    71,    70,   206,    39,    40,   173,   174,   175,
     186,   196,    17,    19,   176,   226,    78,    72,   173,   207,
     113,   139,   149,   183,    26,    78,   187,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    79,    81,    82,    83,    80,    84,    84,    85,    85,
      86,    86,    87,    87,    88,    89,    89,    89,    89,    89,
      90,    90,    90,    92,    91,    94,    93,    96,    95,    97,
      97,    98,    98,    99,   100,   100,   101,   101,   102,   103,
     103,   103,   103,   103,   103,   103,   103,   103,   104,   104,
     105,   105,   106,   107,   107,   109,   110,   108,   111,   111,
     112,   112,   112,   112,   113,   113,   114,   114,   115,   115,
     116,   117,   118,   118,   119,   119,   120,   120,   121,   121,
     122,   122,   123,   123,   123,   124,   124,   125,   125,   126,
     126,   128,   127,   129,   129,   129,   130,   130,   130,   132,
     131,   131,   134,   133,   135,   135,   136,   136,   136,   136,
     136,   136,   136,   136,   136,   136,   136,   136,   136,   136,
     136,   136,   137,   138,   137,   137,   137,   140,   139,   141,
     142,   142,   142,   142,   142,   143,   144,   144,   146,   145,
     147,   147,   148,   148,   149,   150,   150,   150,   151,   152,
     153,   153,   153,   153,   153,   154,   154,   155,   155,   155,
     156,   156,   156,   156,   156,   156,   156,   156,   156,   156,
     156,   156,   156,   156,   158,   157,   159,   157,   160,   160,
     160,   161,   161,   161,   161,   162,   162,   163,   163,   164,
     164,   165,   165,   165,   165,   166,   166,   167,   167,   167,
     167,   168,   168,   169,   170,   171,   171,   172,   172,   173,
     173,   174,   175,   175,   176,   176,   176,   177,   178,   180,
     179,   182,   181,   183,   183,   185,   186,   187,   184,   188,
     189,   188,   190,   190,   190,   191,   191,   192,   194,   195,
     193,   196,   196,   197,   199,   200,   198,   202,   203,   204,
     201,   205,   206,   205,   207,   207,   208,   208,   210,   209,
     211,   209,   209,   209,   213,   212,   215,   214,   216,   216,
     218,   217,   219,   219,   220,   220,   221,   221,   222,   222,
     223,   223,   224,   225,   226,   227,   228,   228,   228,   228,
     228
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,     8,     0,     2,     0,     3,
       0,     3,     0,     2,     3,     0,     4,     3,     3,     4,
       1,     1,     1,     0,     6,     0,     6,     0,     3,     1,
       1,     1,     2,     3,     0,     1,     1,     3,     2,     1,
       1,     2,     3,     3,     3,     3,     3,     3,     0,     2,
       0,     1,     2,     1,     3,     0,     0,     5,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       6,     2,     3,     2,     0,     1,     0,     1,     1,     3,
       0,     1,     1,     3,     1,     1,     2,     2,     1,     0,
       2,     0,     5,     3,     1,     1,     0,     1,     3,     0,
       3,     1,     0,     3,     0,     3,     1,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     2,     1,     2,     1,
       1,     2,     2,     0,     5,     5,     1,     0,     4,     1,
       1,     1,     1,     1,     1,     2,     1,     1,     0,     5,
       0,     2,     1,     1,     2,     1,     1,     1,     4,     3,
       2,     2,     2,     2,     2,     1,     3,     1,     4,     3,
       1,     1,     3,     3,     1,     1,     1,     1,     1,     1,
       1,     3,     1,     2,     0,     4,     0,     4,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     2,     1,     1,     1,
       1,     1,     2,     3,     3,     2,     3,     0,     1,     0,
       2,     2,     3,     2,     1,     1,     3,     2,     2,     0,
       8,     0,     4,     1,     1,     0,     0,     0,    10,     0,
       0,     4,     1,     1,     1,     2,     1,     5,     0,     0,
       5,     1,     3,     4,     0,     0,     6,     0,     0,     0,
       8,     0,     0,     3,     0,     2,     1,     1,     0,     5,
       0,     5,     1,     1,     0,     4,     0,     4,     1,     3,
       0,     4,     2,     1,     1,     2,     1,     2,     2,     3,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1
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
#line 479 "Parser.y"
                {
				init_header();
			}
#line 2424 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 482 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2434 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 487 "Parser.y"
                                            {
				finalize_header();
			}
#line 2442 "parser.c"
    break;

  case 7: /* header_delimiter: '!' header_delimiter  */
#line 494 "Parser.y"
                                               {
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2452 "parser.c"
    break;

  case 10: /* namespace: %empty  */
#line 504 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
#line 2460 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 507 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s, _yyCurrentComment ? stringbuf_getString(_yyCurrentComment) : 0);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2472 "parser.c"
    break;

  case 14: /* require: T_REQUIRE T_STRING ';'  */
#line 518 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2484 "parser.c"
    break;

  case 23: /* $@4: %empty  */
#line 536 "Parser.y"
                            { parser_startTypeDescriptor(0); }
#line 2490 "parser.c"
    break;

  case 25: /* $@5: %empty  */
#line 538 "Parser.y"
                        { parser_startTypeDescriptor(1); }
#line 2496 "parser.c"
    break;

  case 27: /* $@6: %empty  */
#line 540 "Parser.y"
                                 { parser_startTypeDescriptor(0); }
#line 2502 "parser.c"
    break;

  case 29: /* typedef_identifier: T_IDENT  */
#line 542 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2510 "parser.c"
    break;

  case 30: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 546 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2518 "parser.c"
    break;

  case 33: /* struct_element: type_name variable_identifier ';'  */
#line 553 "Parser.y"
                                                  {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num, yyvsp[-2].ident.type);
			}
#line 2526 "parser.c"
    break;

  case 38: /* enum_value: T_IDENT opt_enum_assignment  */
#line 563 "Parser.y"
                                            {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num, PKS_VT_NUMBER);
			}
#line 2534 "parser.c"
    break;

  case 39: /* constant_integer_expression: T_NUM  */
#line 567 "Parser.y"
                                   {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2542 "parser.c"
    break;

  case 40: /* constant_integer_expression: T_IDENT  */
#line 570 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2551 "parser.c"
    break;

  case 41: /* constant_integer_expression: '-' constant_integer_expression  */
#line 574 "Parser.y"
                                                          {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2559 "parser.c"
    break;

  case 42: /* constant_integer_expression: constant_integer_expression T_SHIFT_LEFT constant_integer_expression  */
#line 577 "Parser.y"
                                                                                               {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2567 "parser.c"
    break;

  case 43: /* constant_integer_expression: constant_integer_expression '+' constant_integer_expression  */
#line 580 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num + yyvsp[0].payload.num;
			}
#line 2575 "parser.c"
    break;

  case 44: /* constant_integer_expression: constant_integer_expression '|' constant_integer_expression  */
#line 583 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num | yyvsp[0].payload.num;
			}
#line 2583 "parser.c"
    break;

  case 45: /* constant_integer_expression: constant_integer_expression '-' constant_integer_expression  */
#line 586 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num - yyvsp[0].payload.num;
			}
#line 2591 "parser.c"
    break;

  case 46: /* constant_integer_expression: constant_integer_expression T_SHIFT_RIGHT constant_integer_expression  */
#line 589 "Parser.y"
                                                                                                {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2599 "parser.c"
    break;

  case 47: /* constant_integer_expression: '(' constant_integer_expression ')'  */
#line 593 "Parser.y"
                        { 
				yyval.payload.num = yyvsp[-1].payload.num; 
			}
#line 2607 "parser.c"
    break;

  case 48: /* opt_enum_assignment: %empty  */
#line 597 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2615 "parser.c"
    break;

  case 49: /* opt_enum_assignment: T_ASSIGN constant_integer_expression  */
#line 600 "Parser.y"
                                                               {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2623 "parser.c"
    break;

  case 50: /* scope: %empty  */
#line 604 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2629 "parser.c"
    break;

  case 51: /* scope: T_STATIC  */
#line 605 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2635 "parser.c"
    break;

  case 55: /* $@7: %empty  */
#line 615 "Parser.y"
                { _bDefiningConst = 1; }
#line 2641 "parser.c"
    break;

  case 56: /* $@8: %empty  */
#line 615 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2647 "parser.c"
    break;

  case 57: /* constdef: $@7 variable_identifier T_ASSIGN constant_literal $@8  */
#line 616 "Parser.y"
                        {
				if (yyvsp[-3].ident.s != 0) {
					sym_createSymbol(_currentIdentifierContext, yyvsp[-3].ident.s,
						S_CONSTANT, yyvsp[-1].payload.v.type, yyvsp[-1].payload.v.data, 0);
					freeident(&yyvsp[-3].ident);
				}
				BOOL bString = (yyvsp[-1].payload.v.type == PKS_VT_STRING);
				if (bString) {
					freeitem(&yyvsp[-1].payload.v.data.string);
				}
			}
#line 2663 "parser.c"
    break;

  case 58: /* constant_literal: simple_literal  */
#line 629 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2671 "parser.c"
    break;

  case 59: /* constant_literal: T_STRING  */
#line 632 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2680 "parser.c"
    break;

  case 60: /* variable_identifier: T_IDENT  */
#line 638 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2690 "parser.c"
    break;

  case 61: /* variable_identifier: T_VARIABLE  */
#line 643 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2701 "parser.c"
    break;

  case 62: /* variable_identifier: T_NUM  */
#line 649 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2712 "parser.c"
    break;

  case 63: /* variable_identifier: T_STRING  */
#line 655 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2721 "parser.c"
    break;

  case 64: /* variable_reference: T_VARIABLE  */
#line 661 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2729 "parser.c"
    break;

  case 65: /* variable_reference: T_IDENT  */
#line 664 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2740 "parser.c"
    break;

  case 66: /* macro_declaration: T_IDENT  */
#line 673 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2748 "parser.c"
    break;

  case 67: /* macro_declaration: T_FUNC  */
#line 676 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2758 "parser.c"
    break;

  case 68: /* macro_type: scope T_VOID  */
#line 682 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2771 "parser.c"
    break;

  case 69: /* macro_type: scope type_name  */
#line 691 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2784 "parser.c"
    break;

  case 70: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 701 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2794 "parser.c"
    break;

  case 72: /* var_decl: type_name variable_identifier assignment_expression  */
#line 709 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2806 "parser.c"
    break;

  case 73: /* var_decl: type_name variable_identifier  */
#line 715 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2816 "parser.c"
    break;

  case 75: /* optional_description: T_STRING  */
#line 723 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2825 "parser.c"
    break;

  case 84: /* non_empty_parameters: error  */
#line 741 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2833 "parser.c"
    break;

  case 85: /* type_name_optional: type_name  */
#line 745 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2842 "parser.c"
    break;

  case 86: /* type_name_optional: type_name '?'  */
#line 749 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2851 "parser.c"
    break;

  case 87: /* argument_declaration: type_name_optional variable_identifier  */
#line 754 "Parser.y"
                                                             {
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[-1].ident.type, yyvsp[0].ident.s, yyvsp[-1].ident.isOptional);
				} else {
					sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, S_METHOD_ARGUMENT, yyvsp[-1].ident.type, (GENERIC_DATA) {_nparam}, _localVariableIndex);
					bytecode_defineVariable(_currentBytecodeBuffer, yyvsp[0].ident.s,C_DEFINE_PARAMETER, yyvsp[-1].ident.type,_nparam, _localVariableIndex++);
				}
				freeident(&yyvsp[0].ident);
				_nparam++;
			}
#line 2866 "parser.c"
    break;

  case 88: /* argument_declaration: T_ELLIPSIS  */
#line 763 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 2876 "parser.c"
    break;

  case 91: /* $@9: %empty  */
#line 772 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2885 "parser.c"
    break;

  case 93: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 777 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2893 "parser.c"
    break;

  case 94: /* annotation_value: T_IDENT  */
#line 779 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2901 "parser.c"
    break;

  case 95: /* annotation_value: T_STRING  */
#line 781 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2909 "parser.c"
    break;

  case 99: /* $@10: %empty  */
#line 790 "Parser.y"
                                         {
					init_native();
				}
#line 2917 "parser.c"
    break;

  case 100: /* native_function_definition: T_NATIVE $@10 macrostart  */
#line 792 "Parser.y"
                                             {
					char* pszLib;
					char* pszMacroCName;
					char* pszSignature;
					parser_processNativeMethodAnnotations(&pszLib, &pszMacroCName, &pszSignature);
					char* pszArgs = stringbuf_getString(_nativeMethodArgs);
					if (!pszSignature) {
						pszSignature = stringbuf_getString(_nativeMethodSignature);
					}
					if (!pszMacroCName) {
						pszMacroCName = yyvsp[0].ident.s;
					}
					YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszMacroCName});
					YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
					if (!pszLib) {
						pszLib = "PKSEDIT";
					}
					YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszLib});
					YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszSignature});
					YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=stringbuf_getString(_yyCurrentComment)});
					YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszArgs});
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
							C_0FUNC, (GENERIC_DATA){ FUNC_RegisterNative}, 6);
					// register right away as well, so we can use it.
					function_registerNativeFunction(pszMacroCName, yyvsp[0].ident.s, pszLib, pszSignature, stringbuf_getString(_yyCurrentComment), pszArgs);
					freeident(&yyvsp[0].ident);
					finalize_native();
				}
#line 2950 "parser.c"
    break;

  case 101: /* native_function_definition: error  */
#line 819 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 2959 "parser.c"
    break;

  case 102: /* $@11: %empty  */
#line 824 "Parser.y"
                  { init_macroDefinition(); }
#line 2965 "parser.c"
    break;

  case 103: /* macro_definition: $@11 macrostart block  */
#line 825 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 2973 "parser.c"
    break;

  case 107: /* statement: call_expression ';'  */
#line 833 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2979 "parser.c"
    break;

  case 108: /* statement: assignment ';'  */
#line 834 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2985 "parser.c"
    break;

  case 109: /* statement: if_expression  */
#line 835 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2991 "parser.c"
    break;

  case 110: /* statement: while_expression  */
#line 836 "Parser.y"
                                           { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2997 "parser.c"
    break;

  case 111: /* statement: for_loop_expression  */
#line 837 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3003 "parser.c"
    break;

  case 112: /* statement: switch_expression  */
#line 838 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3009 "parser.c"
    break;

  case 117: /* statement: block  */
#line 843 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3015 "parser.c"
    break;

  case 118: /* statement: increment_expression ';'  */
#line 844 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3021 "parser.c"
    break;

  case 121: /* statement: error ';'  */
#line 847 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 3030 "parser.c"
    break;

  case 122: /* assignment: variable_reference assignment_expression  */
#line 852 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 3041 "parser.c"
    break;

  case 123: /* $@12: %empty  */
#line 859 "Parser.y"
                                                      {
				_assignedSlotType = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 3049 "parser.c"
    break;

  case 124: /* assignment: assignment_target '.' T_IDENT $@12 assignment_expression  */
#line 861 "Parser.y"
                                                      {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
				if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-2].ident.s, types_nameFor(_assignedSlotType));
				}
				freeident(&yyvsp[-2].ident);
			}
#line 3061 "parser.c"
    break;

  case 125: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 869 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3069 "parser.c"
    break;

  case 127: /* @13: %empty  */
#line 875 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3078 "parser.c"
    break;

  case 128: /* shorthand_assignment: variable_reference @13 shorthand_assignment_operator expression  */
#line 878 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3087 "parser.c"
    break;

  case 129: /* assignment_target: variable_reference  */
#line 883 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3096 "parser.c"
    break;

  case 130: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 889 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3102 "parser.c"
    break;

  case 131: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 890 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3108 "parser.c"
    break;

  case 132: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 891 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3114 "parser.c"
    break;

  case 133: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 892 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3120 "parser.c"
    break;

  case 134: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 893 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3126 "parser.c"
    break;

  case 135: /* assignment_expression: T_ASSIGN expression  */
#line 895 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3135 "parser.c"
    break;

  case 136: /* expression: binary_expression  */
#line 900 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3144 "parser.c"
    break;

  case 137: /* expression: range_expression  */
#line 904 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3153 "parser.c"
    break;

  case 138: /* $@14: %empty  */
#line 910 "Parser.y"
                                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3159 "parser.c"
    break;

  case 141: /* range_increment: T_DOTDOT binary_expression  */
#line 913 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3165 "parser.c"
    break;

  case 142: /* minusminus_plusplus: T_MINUSMINUS  */
#line 916 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3171 "parser.c"
    break;

  case 143: /* minusminus_plusplus: T_PLUSPLUS  */
#line 917 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3177 "parser.c"
    break;

  case 144: /* increment_expression: variable_reference minusminus_plusplus  */
#line 920 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3186 "parser.c"
    break;

  case 145: /* simple_term: primary_expression  */
#line 925 "Parser.y"
                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3195 "parser.c"
    break;

  case 146: /* simple_term: call_expression  */
#line 929 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3203 "parser.c"
    break;

  case 147: /* simple_term: constructor_expression  */
#line 932 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3211 "parser.c"
    break;

  case 148: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 936 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 3220 "parser.c"
    break;

  case 149: /* type_cast: '(' type_name ')'  */
#line 941 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3229 "parser.c"
    break;

  case 150: /* unary_expression: '!' binary_expression  */
#line 946 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3237 "parser.c"
    break;

  case 151: /* unary_expression: type_cast expression  */
#line 949 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3246 "parser.c"
    break;

  case 152: /* unary_expression: '~' binary_expression  */
#line 953 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = yyvsp[0].ident.type; }
#line 3252 "parser.c"
    break;

  case 153: /* unary_expression: '+' binary_expression  */
#line 954 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3258 "parser.c"
    break;

  case 154: /* unary_expression: '-' binary_expression  */
#line 955 "Parser.y"
                                                { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3267 "parser.c"
    break;

  case 155: /* sub_expression: simple_term  */
#line 960 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3276 "parser.c"
    break;

  case 156: /* sub_expression: '(' binary_expression ')'  */
#line 964 "Parser.y"
                                                    {
				yyval.payload.v = yyvsp[-1].payload.v;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3285 "parser.c"
    break;

  case 157: /* postfix_expression: simple_term  */
#line 970 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3291 "parser.c"
    break;

  case 158: /* postfix_expression: binary_expression '[' expression ']'  */
#line 971 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3301 "parser.c"
    break;

  case 159: /* postfix_expression: binary_expression '.' T_IDENT  */
#line 977 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3311 "parser.c"
    break;

  case 160: /* binary_expression: postfix_expression  */
#line 984 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3319 "parser.c"
    break;

  case 161: /* binary_expression: unary_expression  */
#line 987 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3327 "parser.c"
    break;

  case 162: /* binary_expression: binary_expression '~' binary_expression  */
#line 990 "Parser.y"
                                                                    { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); 
			}
#line 3336 "parser.c"
    break;

  case 163: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 994 "Parser.y"
                                                                         { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); 
			}
#line 3345 "parser.c"
    break;

  case 164: /* binary_expression: bit_expression  */
#line 998 "Parser.y"
                                         { yyval.ident.type = yyvsp[0].ident.type; }
#line 3351 "parser.c"
    break;

  case 165: /* binary_expression: multiplicative_expression  */
#line 999 "Parser.y"
                                                    { yyval.ident.type = yyvsp[0].ident.type; }
#line 3357 "parser.c"
    break;

  case 166: /* binary_expression: additive_expression  */
#line 1000 "Parser.y"
                                              { yyval.ident.type = yyvsp[0].ident.type; }
#line 3363 "parser.c"
    break;

  case 167: /* binary_expression: equality_expression  */
#line 1001 "Parser.y"
                                              { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3369 "parser.c"
    break;

  case 168: /* binary_expression: relational_expression  */
#line 1002 "Parser.y"
                                                { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3375 "parser.c"
    break;

  case 169: /* binary_expression: shift_expression  */
#line 1003 "Parser.y"
                                           { yyval.ident.type = yyvsp[0].ident.type; }
#line 3381 "parser.c"
    break;

  case 170: /* binary_expression: logical_expression  */
#line 1004 "Parser.y"
                                             { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3387 "parser.c"
    break;

  case 171: /* binary_expression: '(' binary_expression ')'  */
#line 1005 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3393 "parser.c"
    break;

  case 172: /* binary_expression: ternary_expression  */
#line 1006 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3402 "parser.c"
    break;

  case 173: /* binary_expression: variable_reference assignment_expression  */
#line 1010 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3411 "parser.c"
    break;

  case 174: /* @15: %empty  */
#line 1016 "Parser.y"
                                                {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3420 "parser.c"
    break;

  case 175: /* logical_expression: binary_expression T_AND @15 binary_expression  */
#line 1019 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3429 "parser.c"
    break;

  case 176: /* @16: %empty  */
#line 1023 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3438 "parser.c"
    break;

  case 177: /* logical_expression: binary_expression T_OR @16 binary_expression  */
#line 1026 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3447 "parser.c"
    break;

  case 178: /* bit_expression: binary_expression '&' binary_expression  */
#line 1032 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type;
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); 
			}
#line 3456 "parser.c"
    break;

  case 179: /* bit_expression: binary_expression '|' binary_expression  */
#line 1036 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); 
			}
#line 3465 "parser.c"
    break;

  case 180: /* bit_expression: binary_expression '^' binary_expression  */
#line 1040 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); 
			}
#line 3474 "parser.c"
    break;

  case 181: /* relational_expression: binary_expression '<' binary_expression  */
#line 1046 "Parser.y"
                                                                { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3480 "parser.c"
    break;

  case 182: /* relational_expression: binary_expression '>' binary_expression  */
#line 1047 "Parser.y"
                                                                  { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3486 "parser.c"
    break;

  case 183: /* relational_expression: binary_expression T_LE binary_expression  */
#line 1048 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3492 "parser.c"
    break;

  case 184: /* relational_expression: binary_expression T_GE binary_expression  */
#line 1049 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3498 "parser.c"
    break;

  case 185: /* equality_expression: binary_expression T_EQ binary_expression  */
#line 1052 "Parser.y"
                                                                 { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3504 "parser.c"
    break;

  case 186: /* equality_expression: binary_expression T_NE binary_expression  */
#line 1053 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3510 "parser.c"
    break;

  case 187: /* shift_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 1056 "Parser.y"
                                                                                { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3516 "parser.c"
    break;

  case 188: /* shift_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 1057 "Parser.y"
                                                                            { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3522 "parser.c"
    break;

  case 189: /* additive_expression: binary_expression '-' binary_expression  */
#line 1060 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); 
			}
#line 3530 "parser.c"
    break;

  case 190: /* additive_expression: binary_expression '+' binary_expression  */
#line 1063 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3536 "parser.c"
    break;

  case 191: /* multiplicative_expression: binary_expression '/' binary_expression  */
#line 1066 "Parser.y"
                                                                        { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3542 "parser.c"
    break;

  case 192: /* multiplicative_expression: binary_expression T_POWER_TO binary_expression  */
#line 1067 "Parser.y"
                                                                         { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3548 "parser.c"
    break;

  case 193: /* multiplicative_expression: binary_expression '%' binary_expression  */
#line 1068 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3554 "parser.c"
    break;

  case 194: /* multiplicative_expression: binary_expression '*' binary_expression  */
#line 1069 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3563 "parser.c"
    break;

  case 196: /* condition: '(' binary_expression  */
#line 1077 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3571 "parser.c"
    break;

  case 197: /* primary_expression: T_VARIABLE  */
#line 1082 "Parser.y"
                                   {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3580 "parser.c"
    break;

  case 198: /* primary_expression: string  */
#line 1086 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3590 "parser.c"
    break;

  case 199: /* primary_expression: simple_literal  */
#line 1091 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3596 "parser.c"
    break;

  case 200: /* primary_expression: T_IDENT  */
#line 1092 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3607 "parser.c"
    break;

  case 201: /* string: T_STRING  */
#line 1099 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3613 "parser.c"
    break;

  case 202: /* string: string T_STRING  */
#line 1100 "Parser.y"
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
#line 3629 "parser.c"
    break;

  case 203: /* break: T_BREAK opt_num ';'  */
#line 1113 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3635 "parser.c"
    break;

  case 204: /* continue: T_CONTINUE opt_num ';'  */
#line 1115 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3645 "parser.c"
    break;

  case 205: /* return_expression: T_RETURN ';'  */
#line 1122 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3653 "parser.c"
    break;

  case 206: /* return_expression: T_RETURN expression ';'  */
#line 1125 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3661 "parser.c"
    break;

  case 207: /* opt_num: %empty  */
#line 1129 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3667 "parser.c"
    break;

  case 208: /* opt_num: T_NUM  */
#line 1130 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3673 "parser.c"
    break;

  case 213: /* case_selector: T_DEFAULT ':'  */
#line 1139 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3681 "parser.c"
    break;

  case 214: /* case_condition: integer_literal  */
#line 1144 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3689 "parser.c"
    break;

  case 215: /* case_condition: T_STRING  */
#line 1147 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3697 "parser.c"
    break;

  case 216: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1150 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3705 "parser.c"
    break;

  case 217: /* label: T_IDENT ':'  */
#line 1154 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3714 "parser.c"
    break;

  case 218: /* goto_expression: T_GOTO T_IDENT  */
#line 1160 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3723 "parser.c"
    break;

  case 219: /* $@17: %empty  */
#line 1167 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3733 "parser.c"
    break;

  case 220: /* switch_expression: T_SWITCH '(' expression ')' $@17 '{' case_clauses '}'  */
#line 1173 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3746 "parser.c"
    break;

  case 221: /* $@18: %empty  */
#line 1183 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3755 "parser.c"
    break;

  case 222: /* for_loop_expression: T_FOR for_clause $@18 local_block  */
#line 1186 "Parser.y"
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
#line 3772 "parser.c"
    break;

  case 225: /* $@19: %empty  */
#line 1202 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3780 "parser.c"
    break;

  case 226: /* $@20: %empty  */
#line 1204 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3788 "parser.c"
    break;

  case 227: /* $@21: %empty  */
#line 1206 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3797 "parser.c"
    break;

  case 228: /* for_to_clause: '(' opt_for_initializer $@19 ';' binary_expression ';' $@20 for_increment $@21 ')'  */
#line 1209 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3805 "parser.c"
    break;

  case 230: /* $@22: %empty  */
#line 1214 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3813 "parser.c"
    break;

  case 231: /* opt_for_initializer: type_name variable_identifier $@22 assignment_expression  */
#line 1216 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3821 "parser.c"
    break;

  case 232: /* for_clause: for_to_clause  */
#line 1220 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3829 "parser.c"
    break;

  case 233: /* for_clause: in_clause  */
#line 1223 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3837 "parser.c"
    break;

  case 234: /* for_clause: error  */
#line 1226 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3848 "parser.c"
    break;

  case 235: /* in_clause_begin: type_name variable_identifier  */
#line 1233 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3861 "parser.c"
    break;

  case 236: /* in_clause_begin: T_VARIABLE  */
#line 1242 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3875 "parser.c"
    break;

  case 237: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1252 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3888 "parser.c"
    break;

  case 238: /* $@23: %empty  */
#line 1262 "Parser.y"
                                {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3896 "parser.c"
    break;

  case 239: /* $@24: %empty  */
#line 1264 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3905 "parser.c"
    break;

  case 240: /* while_expression: T_WHILE $@23 condition $@24 local_block  */
#line 1267 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3917 "parser.c"
    break;

  case 244: /* $@25: %empty  */
#line 1283 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 3926 "parser.c"
    break;

  case 245: /* $@26: %empty  */
#line 1286 "Parser.y"
                                      {
				_iflevel--;
			}
#line 3934 "parser.c"
    break;

  case 246: /* if_expression: T_IF condition $@25 local_block $@26 else_clause  */
#line 1288 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3943 "parser.c"
    break;

  case 247: /* $@27: %empty  */
#line 1293 "Parser.y"
                                   {
				if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor(yyvsp[0].ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			}
#line 3956 "parser.c"
    break;

  case 248: /* $@28: %empty  */
#line 1300 "Parser.y"
                                             {
				_iflevel--;
			}
#line 3964 "parser.c"
    break;

  case 249: /* $@29: %empty  */
#line 1302 "Parser.y"
                              {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			}
#line 3973 "parser.c"
    break;

  case 250: /* ternary_expression: sub_expression $@27 '?' sub_expression $@28 ':' $@29 sub_expression  */
#line 1305 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3984 "parser.c"
    break;

  case 251: /* else_clause: %empty  */
#line 1312 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3993 "parser.c"
    break;

  case 252: /* $@30: %empty  */
#line 1316 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4003 "parser.c"
    break;

  case 257: /* closing_paren: error  */
#line 1327 "Parser.y"
                                {
				yyerror("Missing closing parenthesis )");
				yyerrok;
			}
#line 4012 "parser.c"
    break;

  case 258: /* @31: %empty  */
#line 1332 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 4024 "parser.c"
    break;

  case 259: /* call_expression: T_FUNC '(' @31 parameter_list closing_paren  */
#line 1338 "Parser.y"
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
				PARAMETER_TYPE_DESCRIPTOR descriptor = function_getParameterTypeDescriptor(yyvsp[-4].payload.funcp, 0);
				yyval.ident.type = descriptor.pt_valueType;
				yyval.ident.isOptional = descriptor.pt_isOptional;
			}
#line 4045 "parser.c"
    break;

  case 260: /* @32: %empty  */
#line 1354 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 4056 "parser.c"
    break;

  case 261: /* call_expression: function_id_or_pointer '(' @32 parameter_list closing_paren  */
#line 1359 "Parser.y"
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
#line 4072 "parser.c"
    break;

  case 262: /* call_expression: array_constructor  */
#line 1370 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 4080 "parser.c"
    break;

  case 263: /* call_expression: map_constructor  */
#line 1373 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 4088 "parser.c"
    break;

  case 264: /* @33: %empty  */
#line 1377 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 4098 "parser.c"
    break;

  case 265: /* array_constructor: '[' @33 parameter_list ']'  */
#line 1381 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 4108 "parser.c"
    break;

  case 266: /* @34: %empty  */
#line 1387 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 4118 "parser.c"
    break;

  case 267: /* map_constructor: '{' @34 map_associates '}'  */
#line 1391 "Parser.y"
                             {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 4128 "parser.c"
    break;

  case 270: /* @35: %empty  */
#line 1403 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 4139 "parser.c"
    break;

  case 272: /* function_id_or_pointer: '*' variable_reference  */
#line 1411 "Parser.y"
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
#line 4154 "parser.c"
    break;

  case 273: /* function_id_or_pointer: T_IDENT  */
#line 1422 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 4164 "parser.c"
    break;

  case 274: /* parameter: expression  */
#line 1428 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4170 "parser.c"
    break;

  case 275: /* parameter: T_ELLIPSIS expression  */
#line 1429 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4179 "parser.c"
    break;

  case 276: /* type_name: T_TYPE_IDENTIFIER  */
#line 1434 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4188 "parser.c"
    break;

  case 277: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1438 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4197 "parser.c"
    break;

  case 279: /* array_size: '[' T_NUM ']'  */
#line 1444 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4205 "parser.c"
    break;

  case 280: /* boolean_literal: T_TRUE  */
#line 1448 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4214 "parser.c"
    break;

  case 281: /* boolean_literal: T_FALSE  */
#line 1451 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4223 "parser.c"
    break;

  case 282: /* null_literal: T_NULL  */
#line 1456 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4232 "parser.c"
    break;

  case 283: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1461 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4241 "parser.c"
    break;

  case 284: /* integer_literal: T_NUM  */
#line 1466 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4250 "parser.c"
    break;

  case 285: /* character_literal: T_CHARACTER  */
#line 1471 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4260 "parser.c"
    break;

  case 286: /* simple_literal: integer_literal  */
#line 1477 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4273 "parser.c"
    break;

  case 287: /* simple_literal: float_literal  */
#line 1485 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4286 "parser.c"
    break;

  case 288: /* simple_literal: character_literal  */
#line 1493 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4299 "parser.c"
    break;

  case 289: /* simple_literal: null_literal  */
#line 1501 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4312 "parser.c"
    break;

  case 290: /* simple_literal: boolean_literal  */
#line 1509 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4325 "parser.c"
    break;


#line 4329 "parser.c"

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

#line 1517 "Parser.y"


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


static void init_bytecodeBuffer(int nIndex) {
	parser_switchToBuffer(nIndex);
	_currentBytecodeBuffer->bb_current = _currentBytecodeBuffer->bb_start;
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
	if (_nativeMethodSignature) {
		stringbuf_destroy(_nativeMethodSignature);
		_nativeMethodSignature = 0;
	}
}

static void finalize_header() {
	parser_switchToBuffer(-1);
	macro_defineNamespaceInitializer(_currentNamespaceIndex, _currentBytecodeBuffer->bb_start, _currentBytecodeBuffer->bb_current - _currentBytecodeBuffer->bb_start);
	destroy_bytecodeBuffer(0);
	if (_typeNames != NULL) {
		hashmap_destroySet(_typeNames);
		_typeNames = 0;
	}
}

/*---------------------------------*/
/* init_macroDefinition()				*/
/*---------------------------------*/
static void init_macroDefinition(void)
{
	_currentFunctionCallParamIndexP = _currentFunctionCallParamIndices;
	_nparam = 0;
	_currentNativeMethodCalled  = 0;
	_breaklevel = 0;
	_shortcutJumpLevel = 0;
	_iflevel    = 0;
	_localVariableIndex = 0;
	_currentIdentifierContext = sym_pushContext(_currentIdentifierContext, 0);
	init_bytecodeBuffer(0);
}

/*---------------------------------*/
/* finalize_macroDefinition()					*/
/*---------------------------------*/
static void finalize_macroDefinition(void) {
	destroy_annotations();
	destroy_bytecodeBuffer(1);
	_currentIdentifierContext = sym_popContext(_currentIdentifierContext);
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

