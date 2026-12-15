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
		nParams += 3;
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

static void parser_addTypeProperty(char* pszName, long nValue) {
	if (_currentTypeDescriptor->ptd_numberOfProperties >= MAX_TYPE_PROPERTIES) {
		yyerror("Type too complex - to many struct elements / enum values.");
		return;
	}
	int i = _currentTypeDescriptor->ptd_numberOfProperties++;
	TYPE_PROPERTY_DESCRIPTOR* pDescriptor = &_currentTypeDescriptor->ptd_elements.ptd_properties[i];
	pDescriptor->tpd_name = pszName;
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
	PKS_VALUE_TYPE tProp;
	int nIndex = types_indexForProperty(t, pszFieldName, &tProp);
	if (nIndex < 0) {
		yyerror("Unknown field '%s' reference of type %s", pszFieldName, types_nameFor(t));
	} else {
		YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue = nIndex});
	}
	free((char*)pszFieldName);
	return tProp;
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


#line 515 "parser.c"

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
  YYSYMBOL_block = 135,                    /* block  */
  YYSYMBOL_var_decls = 136,                /* var_decls  */
  YYSYMBOL_statement = 137,                /* statement  */
  YYSYMBOL_assignment = 138,               /* assignment  */
  YYSYMBOL_139_12 = 139,                   /* $@12  */
  YYSYMBOL_shorthand_assignment = 140,     /* shorthand_assignment  */
  YYSYMBOL_141_13 = 141,                   /* @13  */
  YYSYMBOL_assignment_target = 142,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 143, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 144,    /* assignment_expression  */
  YYSYMBOL_expression = 145,               /* expression  */
  YYSYMBOL_range_expression = 146,         /* range_expression  */
  YYSYMBOL_147_14 = 147,                   /* $@14  */
  YYSYMBOL_range_increment = 148,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 149,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 150,     /* increment_expression  */
  YYSYMBOL_simple_term = 151,              /* simple_term  */
  YYSYMBOL_constructor_expression = 152,   /* constructor_expression  */
  YYSYMBOL_unary_expression = 153,         /* unary_expression  */
  YYSYMBOL_sub_expression = 154,           /* sub_expression  */
  YYSYMBOL_binary_expression = 155,        /* binary_expression  */
  YYSYMBOL_156_15 = 156,                   /* @15  */
  YYSYMBOL_157_16 = 157,                   /* @16  */
  YYSYMBOL_condition = 158,                /* condition  */
  YYSYMBOL_value = 159,                    /* value  */
  YYSYMBOL_string = 160,                   /* string  */
  YYSYMBOL_break = 161,                    /* break  */
  YYSYMBOL_continue = 162,                 /* continue  */
  YYSYMBOL_return_expression = 163,        /* return_expression  */
  YYSYMBOL_opt_num = 164,                  /* opt_num  */
  YYSYMBOL_case_clauses = 165,             /* case_clauses  */
  YYSYMBOL_case_clause = 166,              /* case_clause  */
  YYSYMBOL_case_selector = 167,            /* case_selector  */
  YYSYMBOL_case_condition = 168,           /* case_condition  */
  YYSYMBOL_label = 169,                    /* label  */
  YYSYMBOL_goto_expression = 170,          /* goto_expression  */
  YYSYMBOL_switch_expression = 171,        /* switch_expression  */
  YYSYMBOL_172_17 = 172,                   /* $@17  */
  YYSYMBOL_for_loop_expression = 173,      /* for_loop_expression  */
  YYSYMBOL_174_18 = 174,                   /* $@18  */
  YYSYMBOL_for_increment = 175,            /* for_increment  */
  YYSYMBOL_for_to_clause = 176,            /* for_to_clause  */
  YYSYMBOL_177_19 = 177,                   /* $@19  */
  YYSYMBOL_178_20 = 178,                   /* $@20  */
  YYSYMBOL_179_21 = 179,                   /* $@21  */
  YYSYMBOL_opt_for_initializer = 180,      /* opt_for_initializer  */
  YYSYMBOL_181_22 = 181,                   /* $@22  */
  YYSYMBOL_for_clause = 182,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 183,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 184,                /* in_clause  */
  YYSYMBOL_while = 185,                    /* while  */
  YYSYMBOL_186_23 = 186,                   /* $@23  */
  YYSYMBOL_187_24 = 187,                   /* $@24  */
  YYSYMBOL_local_block = 188,              /* local_block  */
  YYSYMBOL_closing_brace = 189,            /* closing_brace  */
  YYSYMBOL_if_expression = 190,            /* if_expression  */
  YYSYMBOL_191_25 = 191,                   /* $@25  */
  YYSYMBOL_192_26 = 192,                   /* $@26  */
  YYSYMBOL_ternary_expression = 193,       /* ternary_expression  */
  YYSYMBOL_194_27 = 194,                   /* $@27  */
  YYSYMBOL_195_28 = 195,                   /* $@28  */
  YYSYMBOL_196_29 = 196,                   /* $@29  */
  YYSYMBOL_else_clause = 197,              /* else_clause  */
  YYSYMBOL_198_30 = 198,                   /* $@30  */
  YYSYMBOL_stmntlist = 199,                /* stmntlist  */
  YYSYMBOL_closing_paren = 200,            /* closing_paren  */
  YYSYMBOL_call_expression = 201,          /* call_expression  */
  YYSYMBOL_202_31 = 202,                   /* @31  */
  YYSYMBOL_203_32 = 203,                   /* @32  */
  YYSYMBOL_array_constructor = 204,        /* array_constructor  */
  YYSYMBOL_205_33 = 205,                   /* @33  */
  YYSYMBOL_map_constructor = 206,          /* map_constructor  */
  YYSYMBOL_207_34 = 207,                   /* @34  */
  YYSYMBOL_optional_map_associates = 208,  /* optional_map_associates  */
  YYSYMBOL_map_associates = 209,           /* map_associates  */
  YYSYMBOL_map_associate = 210,            /* map_associate  */
  YYSYMBOL_211_35 = 211,                   /* @35  */
  YYSYMBOL_function_id_or_pointer = 212,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 213,                /* parameter  */
  YYSYMBOL_type_cast = 214,                /* type_cast  */
  YYSYMBOL_type_name = 215,                /* type_name  */
  YYSYMBOL_array_size = 216,               /* array_size  */
  YYSYMBOL_boolean_literal = 217,          /* boolean_literal  */
  YYSYMBOL_null_literal = 218,             /* null_literal  */
  YYSYMBOL_float_literal = 219,            /* float_literal  */
  YYSYMBOL_integer_literal = 220,          /* integer_literal  */
  YYSYMBOL_character_literal = 221,        /* character_literal  */
  YYSYMBOL_simple_literal = 222            /* simple_literal  */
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
#define YYLAST   957

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  79
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  144
/* YYNRULES -- Number of rules.  */
#define YYNRULES  287
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  457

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
       0,   472,   472,   475,   480,   472,   486,   487,   493,   494,
     497,   500,   508,   509,   511,   519,   520,   521,   522,   523,
     525,   526,   527,   529,   529,   531,   531,   533,   533,   535,
     539,   543,   544,   546,   550,   551,   553,   554,   556,   560,
     563,   567,   570,   573,   576,   579,   582,   585,   590,   593,
     597,   598,   602,   605,   606,   608,   608,   608,   620,   623,
     629,   634,   640,   646,   652,   655,   664,   667,   673,   682,
     691,   698,   700,   706,   712,   714,   719,   720,   723,   725,
     727,   728,   730,   731,   732,   736,   740,   745,   754,   760,
     761,   763,   763,   768,   770,   772,   776,   777,   778,   781,
     781,   810,   815,   815,   820,   822,   823,   825,   826,   827,
     828,   829,   830,   831,   832,   833,   834,   835,   836,   837,
     838,   839,   840,   845,   852,   852,   858,   861,   864,   864,
     872,   878,   879,   880,   881,   882,   884,   889,   893,   898,
     899,   899,   901,   902,   905,   906,   909,   914,   918,   921,
     925,   930,   933,   937,   938,   939,   943,   948,   952,   958,
     960,   964,   967,   972,   973,   974,   975,   976,   977,   978,
     979,   983,   984,   985,   986,   987,   988,   988,   995,   995,
    1002,  1003,  1004,  1005,  1006,  1007,  1008,  1009,  1013,  1020,
    1021,  1025,  1029,  1034,  1035,  1042,  1043,  1054,  1057,  1064,
    1067,  1071,  1072,  1074,  1075,  1077,  1079,  1081,  1086,  1089,
    1092,  1096,  1102,  1109,  1108,  1125,  1125,  1141,  1142,  1144,
    1146,  1148,  1144,  1155,  1156,  1156,  1162,  1165,  1168,  1175,
    1184,  1194,  1203,  1205,  1203,  1217,  1219,  1221,  1224,  1227,
    1224,  1234,  1241,  1243,  1234,  1253,  1257,  1257,  1264,  1265,
    1267,  1269,  1269,  1285,  1285,  1301,  1304,  1308,  1308,  1318,
    1318,  1328,  1330,  1333,  1335,  1338,  1338,  1346,  1357,  1363,
    1364,  1369,  1374,  1378,  1383,  1384,  1388,  1391,  1396,  1401,
    1406,  1410,  1416,  1422,  1430,  1438,  1446,  1454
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
  "block", "var_decls", "statement", "assignment", "$@12",
  "shorthand_assignment", "@13", "assignment_target",
  "shorthand_assignment_operator", "assignment_expression", "expression",
  "range_expression", "$@14", "range_increment", "minusminus_plusplus",
  "increment_expression", "simple_term", "constructor_expression",
  "unary_expression", "sub_expression", "binary_expression", "@15", "@16",
  "condition", "value", "string", "break", "continue", "return_expression",
  "opt_num", "case_clauses", "case_clause", "case_selector",
  "case_condition", "label", "goto_expression", "switch_expression",
  "$@17", "for_loop_expression", "$@18", "for_increment", "for_to_clause",
  "$@19", "$@20", "$@21", "opt_for_initializer", "$@22", "for_clause",
  "in_clause_begin", "in_clause", "while", "$@23", "$@24", "local_block",
  "closing_brace", "if_expression", "$@25", "$@26", "ternary_expression",
  "$@27", "$@28", "$@29", "else_clause", "$@30", "stmntlist",
  "closing_paren", "call_expression", "@31", "@32", "array_constructor",
  "@33", "map_constructor", "@34", "optional_map_associates",
  "map_associates", "map_associate", "@35", "function_id_or_pointer",
  "parameter", "type_cast", "type_name", "array_size", "boolean_literal",
  "null_literal", "float_literal", "integer_literal", "character_literal",
  "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-372)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-269)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -372,    34,    37,  -372,    33,  -372,     0,    50,  -372,    89,
    -372,  -372,    27,   204,  -372,    17,  -372,  -372,  -372,    59,
     112,    60,    73,    19,   139,  -372,  -372,  -372,    80,  -372,
    -372,  -372,    85,    94,  -372,    90,    59,  -372,   106,  -372,
      90,  -372,  -372,  -372,  -372,   108,  -372,   124,   133,   119,
    -372,   104,  -372,  -372,  -372,  -372,  -372,   161,  -372,    26,
       8,  -372,   164,   205,  -372,   206,   112,  -372,  -372,  -372,
     175,  -372,   150,   151,  -372,   166,  -372,   155,  -372,   579,
    -372,   128,    14,  -372,   182,   159,  -372,   162,   167,   112,
      90,   217,   104,  -372,  -372,  -372,  -372,  -372,  -372,  -372,
    -372,   221,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,
     205,  -372,   227,   -22,  -372,   168,   197,   579,   579,   579,
      25,    78,  -372,  -372,   486,   164,  -372,  -372,   169,  -372,
    -372,  -372,   644,  -372,   225,  -372,  -372,  -372,  -372,   174,
     579,  -372,  -372,  -372,  -372,  -372,   176,    31,  -372,   119,
     206,   119,  -372,   179,  -372,  -372,  -372,  -372,   181,   180,
    -372,   863,   888,    46,  -372,  -372,   579,  -372,  -372,   138,
     240,   700,   171,  -372,   184,   579,   579,   579,   579,   579,
     579,  -372,  -372,   579,   579,   579,   579,   579,   579,   579,
     579,   579,   579,   579,   579,   579,   579,   579,   242,  -372,
    -372,  -372,    30,  -372,  -372,    31,    31,   170,  -372,  -372,
    -372,  -372,  -372,  -372,   186,   311,   187,  -372,   579,   188,
     190,  -372,  -372,   194,   201,   193,  -372,   198,  -372,   610,
     813,   888,   888,   888,   233,   233,   579,   579,   295,   295,
      97,   863,   863,   863,   888,   295,   295,    46,    46,    97,
      97,    97,   199,  -372,   311,  -372,   209,   212,    90,  -372,
     210,  -372,    53,    31,    31,    31,    31,    31,   408,  -372,
     216,  -372,  -372,  -372,   517,  -372,  -372,   240,   219,  -372,
     579,  -372,  -372,   269,   838,   838,  -372,   216,   286,    30,
    -372,  -372,  -372,   113,   113,    82,  -372,  -372,   238,    13,
     -41,   243,  -372,   297,   244,   299,   299,   548,  -372,   304,
     -10,   255,  -372,   239,   262,  -372,   123,   267,  -372,  -372,
    -372,  -372,   268,  -372,  -372,  -372,  -372,   270,   271,  -372,
    -372,  -372,   639,  -372,   729,   236,   579,  -372,  -372,  -372,
    -372,  -372,  -372,  -372,     2,  -372,  -372,  -372,  -372,   579,
    -372,   243,  -372,   579,  -372,   276,   277,  -372,   278,  -372,
    -372,   136,  -372,  -372,  -372,  -372,  -372,  -372,   579,   323,
    -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,
    -372,  -372,   273,    90,   452,   758,   452,  -372,   265,  -372,
    -372,  -372,  -372,  -372,  -372,  -372,  -372,   579,   669,  -372,
     610,   279,   579,   274,   364,  -372,  -372,  -372,  -372,   452,
    -372,  -372,   164,   164,  -372,   579,   281,   164,   270,   324,
    -372,   282,  -372,  -372,   787,  -372,  -372,  -372,  -372,  -372,
     154,  -372,   452,    36,   288,   285,   154,   239,    78,  -372,
     341,  -372,   290,  -372,  -372,  -372,  -372,  -372,   172,  -372,
    -372,  -372,   352,  -372,   298,  -372,  -372
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    12,     0,     3,    11,     0,
      15,    13,     0,     4,    14,     0,    91,    51,    55,     6,
       0,     0,     0,     0,    89,    25,    23,    27,     0,    21,
      20,    22,     0,    52,    53,     0,     6,     8,   272,    71,
       0,    17,    18,   101,    99,     0,    90,     0,     0,     0,
      19,    96,    55,    60,    62,    63,    61,     0,     7,    89,
       0,   273,    73,    50,    16,    34,     0,    30,    29,    28,
      94,    95,    97,     0,    54,     0,   102,     0,   274,   139,
      72,     0,     0,   100,    48,     0,    35,    36,     0,    31,
       0,     0,    96,    92,   280,   279,    59,   282,   276,   277,
     278,     0,    56,   287,   286,   284,   283,   285,    58,     9,
      50,   275,     0,   194,   195,     0,   191,     0,     0,     0,
       0,     0,   257,   259,     0,     0,   136,   138,   159,   149,
     161,   241,   137,   147,   192,   187,   148,   255,   256,     0,
     139,   193,    68,    69,    66,    67,     0,     0,    38,     0,
       0,     0,    32,     0,    93,    98,   281,    57,     0,     0,
     251,   151,   153,   154,    65,    64,   139,   155,   267,     0,
     261,     0,     0,   188,     0,     0,     0,     0,     0,     0,
       0,   178,   176,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   139,     0,   196,
     253,   152,    76,    40,    39,     0,     0,    49,    26,    37,
      24,    33,   105,   103,     0,     0,     0,    84,   139,     0,
      81,   269,    82,     0,     0,   262,   263,   186,   271,     0,
     140,   164,   185,   184,   173,   174,     0,     0,   182,   183,
     175,   165,   166,   168,   163,   180,   181,   167,   169,   170,
     171,   172,     0,   160,     0,    88,     0,    77,     0,    78,
      85,    41,     0,     0,     0,     0,     0,     0,     0,   150,
       0,   156,   270,   258,   139,   265,   260,     0,   194,   191,
       0,   157,   242,   142,   179,   177,   162,     0,    74,     0,
      87,    86,    47,    42,    46,    44,    43,    45,     0,     0,
      65,     0,   232,     0,     0,   201,   201,     0,   107,   105,
     128,   121,   118,     0,     0,   127,     0,     0,   114,   115,
     116,   120,     0,   113,   112,   111,   110,     0,     0,   250,
     252,    83,     0,   264,     0,     0,     0,   141,   254,    75,
      70,    79,   122,   228,   223,   226,   215,   227,   211,     0,
     238,     0,   212,   139,   202,     0,     0,   199,     0,   145,
     144,     0,   123,   146,   106,   121,   249,   109,     0,     0,
     119,   117,   237,   104,   108,   194,   266,   158,   243,   143,
     230,   219,     0,     0,     0,   190,     0,   233,     0,   197,
     198,   200,   134,   135,   131,   132,   133,   139,     0,   124,
       0,     0,   139,   224,     0,   235,   216,   189,   239,     0,
     213,   129,     0,     0,   244,     0,     0,     0,     0,   245,
     234,     0,   126,   125,     0,   231,   225,   236,   246,   240,
     203,   220,     0,     0,     0,     0,   203,     0,     0,   247,
     280,   209,     0,   208,   207,   214,   204,   205,   128,   218,
     217,   221,     0,   206,     0,   210,   222
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -372,  -372,  -372,  -372,  -372,   345,  -372,  -372,  -372,  -372,
    -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,   -13,   301,
    -372,  -372,   237,  -372,  -174,  -372,   375,  -372,  -372,   325,
    -372,  -372,  -372,   -40,  -117,  -372,  -372,   284,  -372,   -11,
    -372,  -372,  -372,  -194,  -372,  -372,   102,    -5,  -372,  -372,
    -372,   300,  -372,  -372,  -372,  -372,   241,  -372,  -288,  -372,
    -372,   -37,  -372,  -372,  -372,  -123,   -78,  -372,  -372,  -372,
    -372,   -35,  -221,  -372,  -372,  -219,  -112,  -372,  -372,    47,
      65,  -372,  -372,  -372,  -372,    98,   -36,  -372,  -372,  -372,
    -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,
    -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -371,
      -8,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,  -372,
    -300,   125,  -257,  -372,  -372,  -372,  -372,  -372,  -372,  -372,
    -372,   134,  -372,  -372,   140,  -372,   -38,  -372,  -372,  -372,
    -372,   -20,  -372,   340
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    37,    59,     5,     7,    11,
      13,    28,    29,    48,    30,    47,    31,    49,    69,    88,
      89,    85,    86,    87,   207,   148,    81,    21,    33,    34,
      35,   157,   102,    57,   125,   146,    82,    83,    22,   365,
     340,   256,   257,   219,   220,   258,   259,    23,    24,    32,
      72,    73,    45,    63,   109,   110,   312,   268,   313,   314,
     413,   315,   361,   316,   397,    80,   221,   127,   283,   337,
     363,   317,   128,   129,   130,   131,   132,   237,   236,   350,
     133,   134,   318,   319,   320,   355,   435,   436,   437,   442,
     321,   322,   323,   421,   324,   384,   451,   345,   401,   438,
     454,   381,   417,   346,   382,   347,   325,   351,   409,   406,
     373,   326,   386,   419,   135,   174,   335,   400,   429,   432,
     327,   330,   136,   215,   254,   137,   169,   138,   170,   224,
     225,   226,   332,   139,   222,   140,    40,    61,   103,   104,
     105,   106,   107,   141
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      62,   126,   173,   167,   168,   161,   162,   163,   281,    39,
     282,   328,   171,   366,   343,   408,    38,   359,   360,    46,
      43,   270,    25,    26,   -65,    77,    -5,    27,    90,    44,
     144,   261,   262,  -268,     3,    16,    79,   348,   420,   145,
       4,   164,   156,   143,    38,   255,   380,   203,   204,     6,
     153,    90,  -268,   440,    76,   441,   328,     9,  -130,  -130,
     287,   439,   201,   230,   231,   232,   233,   234,   235,   165,
       8,   238,   239,   240,   241,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,    78,   172,   344,   216,   293,
     294,   295,   296,   297,   164,   205,   405,    14,   405,   166,
     101,   185,   263,   264,   418,   206,    53,    54,    12,    55,
     265,   194,   195,   196,   197,   198,   266,   267,    36,   252,
      70,   405,   165,    71,   284,   285,    38,   328,   292,   328,
      41,   263,   264,    67,    56,    68,   208,   447,   210,   217,
     272,   142,    38,    42,   405,   266,   267,   328,    16,   112,
      50,   310,   328,   218,   113,    94,    95,   114,    97,    51,
      98,    99,   100,   115,   260,   197,   198,    52,   334,   392,
     393,   394,   395,   396,    60,   328,   266,   267,    64,   281,
     328,   414,   116,    94,    95,    96,    97,   362,    98,    99,
     100,   368,   369,   433,   434,    65,   310,   117,   118,   359,
     360,   119,   120,   121,    66,   -89,   122,    75,    15,   123,
      79,  -139,   124,    16,   -89,   -80,    17,    17,   290,   263,
     264,    91,    84,    92,   379,    18,    93,   265,   147,   358,
     101,   149,   111,   266,   267,   150,   154,   385,   156,   151,
     298,   159,   160,   -64,   199,  -157,   228,   299,   200,   211,
     202,   260,   212,    38,   214,   300,   398,   311,   253,   223,
     229,   269,   271,   274,   115,   273,   277,   310,   301,   310,
     302,   303,   275,   276,  -158,   388,   286,   304,  -248,  -248,
     305,   306,   307,   165,   288,   289,   291,   310,   185,   422,
     423,   329,   310,  -268,   426,   336,   192,   193,   194,   195,
     196,   197,   198,   424,   121,   339,   383,   122,   342,   308,
     309,  -248,   217,   352,   378,   310,   354,   349,   353,   411,
     310,   448,   112,  -259,   416,   364,   218,   113,    94,    95,
     114,    97,   367,    98,    99,   100,   115,   370,   371,   399,
     410,   374,   372,   403,   179,   180,   389,   390,   391,   415,
     185,   402,  -229,   430,   428,   116,   425,   445,   192,   193,
     194,   195,   196,   197,   198,   298,   444,   452,   453,   455,
     117,   118,   299,   456,   119,   120,   121,    74,    38,   122,
     300,    58,   123,  -259,  -139,   124,   -80,   209,    20,   115,
     152,   341,   155,   301,   158,   302,   303,   376,   387,   213,
     446,   449,   304,   450,   356,   305,   306,   307,   165,   298,
     427,   333,   338,   443,   331,   108,   299,     0,     0,     0,
       0,     0,    38,     0,   300,     0,     0,     0,     0,   121,
       0,     0,   122,   115,   308,   309,  -105,   301,     0,   302,
     303,     0,     0,     0,     0,     0,   304,     0,     0,   305,
     306,   307,   165,   298,     0,     0,     0,     0,     0,     0,
     299,     0,     0,     0,     0,     0,    38,     0,   300,     0,
       0,     0,     0,   121,     0,     0,   122,   115,   308,   309,
    -248,   301,     0,   302,   303,     0,     0,     0,     0,     0,
     304,     0,     0,   305,   306,   307,   165,   112,     0,     0,
      38,     0,   113,    94,    95,   114,    97,     0,    98,    99,
     100,   115,     0,     0,     0,     0,     0,   121,     0,     0,
     122,     0,   308,   404,     0,     0,     0,     0,   112,     0,
     116,     0,   218,   113,    94,    95,   114,    97,     0,    98,
      99,   100,   115,     0,     0,   117,   118,     0,     0,   119,
     120,   121,     0,     0,   122,     0,     0,   123,     0,   112,
     124,   116,     0,     0,   113,    94,    95,   114,    97,     0,
      98,    99,   100,   115,     0,     0,   117,   118,     0,     0,
     119,   120,   121,     0,     0,   122,     0,     0,   123,     0,
     112,   124,   116,     0,     0,   113,    94,    95,   114,    97,
       0,    98,    99,   100,   115,     0,     0,   117,   118,     0,
       0,   119,   120,   121,     0,     0,   122,     0,   357,   123,
       0,   112,   124,   116,     0,     0,   278,    94,    95,   114,
      97,     0,    98,    99,   100,   115,     0,     0,   117,   118,
       0,     0,   119,   120,   121,     0,     0,   122,     0,     0,
     123,     0,     0,   124,   279,   375,    94,    95,   114,    97,
       0,    98,    99,   100,     0,     0,     0,     0,     0,     0,
     175,     0,     0,     0,   101,   121,     0,     0,   122,     0,
       0,   123,     0,   279,   280,     0,     0,     0,     0,   176,
       0,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   101,   189,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   176,     0,   177,   178,   179,   180,
     181,   182,   183,   184,   185,   186,   187,   188,     0,   189,
     190,   191,   192,   193,   194,   195,   196,   197,   198,     0,
       0,     0,     0,     0,     0,   176,   412,   177,   178,   179,
     180,   181,   182,   183,   184,   185,   186,   187,   188,     0,
     189,   190,   191,   192,   193,   194,   195,   196,   197,   198,
       0,     0,     0,     0,   176,   227,   177,   178,   179,   180,
     181,   182,   183,   184,   185,   186,   187,   188,     0,   189,
     190,   191,   192,   193,   194,   195,   196,   197,   198,     0,
       0,     0,     0,   176,   377,   177,   178,   179,   180,   181,
     182,   183,   184,   185,   186,   187,   188,     0,   189,   190,
     191,   192,   193,   194,   195,   196,   197,   198,     0,     0,
       0,     0,   176,   407,   177,   178,   179,   180,   181,   182,
     183,   184,   185,   186,   187,   188,     0,   189,   190,   191,
     192,   193,   194,   195,   196,   197,   198,   431,   176,     0,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   188,     0,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   176,     0,   177,   178,   179,   180,     0,
       0,   183,   184,   185,   186,   187,   188,     0,   189,   190,
     191,   192,   193,   194,   195,   196,   197,   198,   176,     0,
     177,   178,   179,   180,     0,     0,   183,   184,   185,     0,
       0,     0,     0,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,  -269,     0,  -269,  -269,   179,   180,     0,
       0,   183,   184,   185,     0,     0,     0,     0,  -269,   190,
     191,   192,   193,   194,   195,   196,   197,   198
};

static const yytype_int16 yycheck[] =
{
      40,    79,   125,   120,   121,   117,   118,   119,   229,    20,
     229,   268,   124,   313,     1,   386,    14,    27,    28,    24,
       1,   215,     5,     6,    46,    17,     0,    10,    66,    10,
      16,   205,   206,    74,     0,     9,    46,    78,   409,    25,
       3,    16,    17,    81,    14,    15,    44,    16,    17,    16,
      90,    89,    74,    17,    59,    19,   313,     7,    68,    69,
     254,   432,   140,   175,   176,   177,   178,   179,   180,    44,
      70,   183,   184,   185,   186,   187,   188,   189,   190,   191,
     192,   193,   194,   195,   196,    77,   124,    74,   166,   263,
     264,   265,   266,   267,    16,    64,   384,    70,   386,    74,
      64,    55,    49,    50,   404,    74,    16,    17,    19,    19,
      57,    65,    66,    67,    68,    69,    63,    64,    59,   197,
      16,   409,    44,    19,   236,   237,    14,   384,    75,   386,
      70,    49,    50,    14,    44,    16,   149,   437,   151,     1,
     218,    13,    14,    70,   432,    63,    64,   404,     9,    11,
      70,   268,   409,    15,    16,    17,    18,    19,    20,    74,
      22,    23,    24,    25,   202,    68,    69,    73,   280,    33,
      34,    35,    36,    37,    68,   432,    63,    64,    70,   400,
     437,   400,    44,    17,    18,    19,    20,   310,    22,    23,
      24,    68,    69,    39,    40,    71,   313,    59,    60,    27,
      28,    63,    64,    65,    71,     1,    68,    46,     4,    71,
      46,    73,    74,     9,    10,    77,    12,    12,   258,    49,
      50,    46,    16,    73,   336,    21,    75,    57,    46,   307,
      64,    72,    77,    63,    64,    73,    19,   349,    17,    72,
       1,    14,    74,    46,    19,    76,    75,     8,    74,    70,
      74,   289,    71,    14,    74,    16,   368,   268,    16,    19,
      76,    75,    75,    73,    25,    77,    73,   384,    29,   386,
      31,    32,    78,    72,    76,   353,    77,    38,    39,    40,
      41,    42,    43,    44,    75,    73,    76,   404,    55,   412,
     413,    75,   409,    74,   417,    26,    63,    64,    65,    66,
      67,    68,    69,   415,    65,    19,   344,    68,    70,    70,
      71,    72,     1,    16,    78,   432,    17,    74,    74,   397,
     437,   438,    11,    19,   402,    70,    15,    16,    17,    18,
      19,    20,    70,    22,    23,    24,    25,    70,    70,    16,
      75,    70,    72,   383,    49,    50,    70,    70,    70,    70,
      55,    78,    78,    71,    30,    44,    75,    72,    63,    64,
      65,    66,    67,    68,    69,     1,    78,    26,    78,    17,
      59,    60,     8,    75,    63,    64,    65,    52,    14,    68,
      16,    36,    71,    19,    73,    74,    75,   150,    13,    25,
      89,   289,    92,    29,   110,    31,    32,   332,   351,   158,
     436,   438,    38,   438,   306,    41,    42,    43,    44,     1,
     418,   277,   287,   433,   274,    75,     8,    -1,    -1,    -1,
      -1,    -1,    14,    -1,    16,    -1,    -1,    -1,    -1,    65,
      -1,    -1,    68,    25,    70,    71,    72,    29,    -1,    31,
      32,    -1,    -1,    -1,    -1,    -1,    38,    -1,    -1,    41,
      42,    43,    44,     1,    -1,    -1,    -1,    -1,    -1,    -1,
       8,    -1,    -1,    -1,    -1,    -1,    14,    -1,    16,    -1,
      -1,    -1,    -1,    65,    -1,    -1,    68,    25,    70,    71,
      72,    29,    -1,    31,    32,    -1,    -1,    -1,    -1,    -1,
      38,    -1,    -1,    41,    42,    43,    44,    11,    -1,    -1,
      14,    -1,    16,    17,    18,    19,    20,    -1,    22,    23,
      24,    25,    -1,    -1,    -1,    -1,    -1,    65,    -1,    -1,
      68,    -1,    70,    71,    -1,    -1,    -1,    -1,    11,    -1,
      44,    -1,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    -1,    -1,    59,    60,    -1,    -1,    63,
      64,    65,    -1,    -1,    68,    -1,    -1,    71,    -1,    11,
      74,    44,    -1,    -1,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    -1,    -1,    59,    60,    -1,    -1,
      63,    64,    65,    -1,    -1,    68,    -1,    -1,    71,    -1,
      11,    74,    44,    -1,    -1,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    -1,    -1,    59,    60,    -1,
      -1,    63,    64,    65,    -1,    -1,    68,    -1,    70,    71,
      -1,    11,    74,    44,    -1,    -1,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    -1,    -1,    59,    60,
      -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,    -1,
      71,    -1,    -1,    74,    44,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    -1,    -1,    -1,    -1,    -1,    -1,
      26,    -1,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,
      -1,    71,    -1,    44,    74,    -1,    -1,    -1,    -1,    45,
      -1,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    64,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    45,    -1,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    -1,    -1,    -1,    45,    77,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      -1,    -1,    -1,    -1,    45,    75,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    -1,    45,    75,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    -1,    -1,
      -1,    -1,    45,    75,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    70,    45,    -1,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    45,    -1,    47,    48,    49,    50,    -1,
      -1,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    45,    -1,
      47,    48,    49,    50,    -1,    -1,    53,    54,    55,    -1,
      -1,    -1,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    45,    -1,    47,    48,    49,    50,    -1,
      -1,    53,    54,    55,    -1,    -1,    -1,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    80,    81,     0,     3,    86,    16,    87,    70,     7,
      82,    88,    19,    89,    70,     4,     9,    12,    21,    83,
     105,   106,   117,   126,   127,     5,     6,    10,    90,    91,
      93,    95,   128,   107,   108,   109,    59,    84,    14,   118,
     215,    70,    70,     1,    10,   131,   126,    94,    92,    96,
      70,    74,    73,    16,    17,    19,    44,   112,    84,    85,
      68,   216,   112,   132,    70,    71,    71,    14,    16,    97,
      16,    19,   129,   130,   108,    46,   126,    17,    77,    46,
     144,   105,   115,   116,    16,   100,   101,   102,    98,    99,
     215,    46,    73,    75,    17,    18,    19,    20,    22,    23,
      24,    64,   111,   217,   218,   219,   220,   221,   222,   133,
     134,    77,    11,    16,    19,    25,    44,    59,    60,    63,
      64,    65,    68,    71,    74,   113,   145,   146,   151,   152,
     153,   154,   155,   159,   160,   193,   201,   204,   206,   212,
     214,   222,    13,   215,    16,    25,   114,    46,   104,    72,
      73,    72,    98,   112,    19,   130,    17,   110,   116,    14,
      74,   155,   155,   155,    16,    44,    74,   113,   113,   205,
     207,   155,   215,   144,   194,    26,    45,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    19,
      74,   145,    74,    16,    17,    64,    74,   103,    97,   101,
      97,    70,    71,   135,    74,   202,   145,     1,    15,   122,
     123,   145,   213,    19,   208,   209,   210,    75,    75,    76,
     155,   155,   155,   155,   155,   155,   157,   156,   155,   155,
     155,   155,   155,   155,   155,   155,   155,   155,   155,   155,
     155,   155,   145,    16,   203,    15,   120,   121,   124,   125,
     215,   103,   103,    49,    50,    57,    63,    64,   136,    75,
     122,    75,   145,    77,    73,    78,    72,    73,    16,    44,
      74,   151,   154,   147,   155,   155,    77,   122,    75,    73,
     112,    76,    75,   103,   103,   103,   103,   103,     1,     8,
      16,    29,    31,    32,    38,    41,    42,    43,    70,    71,
     113,   118,   135,   137,   138,   140,   142,   150,   161,   162,
     163,   169,   170,   171,   173,   185,   190,   199,   201,    75,
     200,   213,   211,   210,   155,   195,    26,   148,   200,    19,
     119,   125,    70,     1,    74,   176,   182,   184,    78,    74,
     158,   186,    16,    74,    17,   164,   164,    70,   145,    27,
      28,   141,   144,   149,    70,   118,   199,    70,    68,    69,
      70,    70,    72,   189,    70,    16,   159,    75,    78,   155,
      44,   180,   183,   215,   174,   155,   191,   158,   145,    70,
      70,    70,    33,    34,    35,    36,    37,   143,   155,    16,
     196,   177,    78,   112,    71,   137,   188,    75,   188,   187,
      75,   145,    77,   139,   154,    70,   145,   181,   199,   192,
     188,   172,   144,   144,   155,    75,   144,   189,    30,   197,
      71,    70,   198,    39,    40,   165,   166,   167,   178,   188,
      17,    19,   168,   220,    78,    72,   165,   199,   113,   140,
     150,   175,    26,    78,   179,    17,    75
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
     131,   131,   134,   133,   135,   136,   136,   137,   137,   137,
     137,   137,   137,   137,   137,   137,   137,   137,   137,   137,
     137,   137,   137,   138,   139,   138,   138,   138,   141,   140,
     142,   143,   143,   143,   143,   143,   144,   145,   145,   146,
     147,   146,   148,   148,   149,   149,   150,   151,   151,   151,
     152,   153,   153,   153,   153,   153,   153,   154,   154,   155,
     155,   155,   155,   155,   155,   155,   155,   155,   155,   155,
     155,   155,   155,   155,   155,   155,   156,   155,   157,   155,
     155,   155,   155,   155,   155,   155,   155,   155,   155,   158,
     158,   159,   159,   159,   159,   160,   160,   161,   162,   163,
     163,   164,   164,   165,   165,   166,   167,   167,   168,   168,
     168,   169,   170,   172,   171,   174,   173,   175,   175,   177,
     178,   179,   176,   180,   181,   180,   182,   182,   182,   183,
     183,   184,   186,   187,   185,   188,   188,   189,   191,   192,
     190,   194,   195,   196,   193,   197,   198,   197,   199,   199,
     200,   202,   201,   203,   201,   201,   201,   205,   204,   207,
     206,   208,   208,   209,   209,   211,   210,   212,   212,   213,
     213,   214,   215,   215,   216,   216,   217,   217,   218,   219,
     220,   220,   221,   222,   222,   222,   222,   222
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
       3,     1,     0,     3,     4,     0,     3,     1,     2,     2,
       1,     1,     1,     1,     1,     1,     1,     2,     1,     2,
       1,     1,     2,     2,     0,     5,     5,     1,     0,     4,
       1,     1,     1,     1,     1,     1,     2,     1,     1,     0,
       0,     5,     0,     2,     1,     1,     2,     1,     1,     1,
       4,     2,     2,     2,     2,     2,     4,     1,     3,     1,
       3,     1,     4,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     0,     4,     0,     4,
       3,     3,     3,     3,     3,     3,     3,     1,     2,     3,
       2,     1,     1,     1,     1,     1,     2,     3,     3,     2,
       3,     0,     1,     0,     2,     2,     3,     2,     1,     1,
       3,     2,     2,     0,     8,     0,     4,     1,     1,     0,
       0,     0,    10,     0,     0,     4,     1,     1,     1,     2,
       1,     5,     0,     0,     5,     1,     3,     1,     0,     0,
       6,     0,     0,     0,     8,     0,     0,     3,     0,     2,
       1,     0,     5,     0,     5,     1,     1,     0,     4,     0,
       4,     0,     1,     1,     3,     0,     4,     2,     1,     1,
       2,     3,     1,     2,     2,     3,     1,     1,     1,     1,
       1,     2,     1,     1,     1,     1,     1,     1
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
#line 472 "Parser.y"
                {
				init_header();
			}
#line 2419 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 475 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2429 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 480 "Parser.y"
                                            {
				finalize_header();
			}
#line 2437 "parser.c"
    break;

  case 7: /* header_delimiter: '!' header_delimiter  */
#line 487 "Parser.y"
                                               {
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2447 "parser.c"
    break;

  case 10: /* namespace: %empty  */
#line 497 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
#line 2455 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 500 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s, _yyCurrentComment ? stringbuf_getString(_yyCurrentComment) : 0);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2467 "parser.c"
    break;

  case 14: /* require: T_REQUIRE T_STRING ';'  */
#line 511 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2479 "parser.c"
    break;

  case 23: /* $@4: %empty  */
#line 529 "Parser.y"
                            { parser_startTypeDescriptor(0); }
#line 2485 "parser.c"
    break;

  case 25: /* $@5: %empty  */
#line 531 "Parser.y"
                        { parser_startTypeDescriptor(1); }
#line 2491 "parser.c"
    break;

  case 27: /* $@6: %empty  */
#line 533 "Parser.y"
                                 { parser_startTypeDescriptor(0); }
#line 2497 "parser.c"
    break;

  case 29: /* typedef_identifier: T_IDENT  */
#line 535 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2505 "parser.c"
    break;

  case 30: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 539 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2513 "parser.c"
    break;

  case 33: /* struct_element: type_name variable_identifier ';'  */
#line 546 "Parser.y"
                                                  {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num);
			}
#line 2521 "parser.c"
    break;

  case 38: /* enum_value: T_IDENT opt_enum_assignment  */
#line 556 "Parser.y"
                                            {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num);
			}
#line 2529 "parser.c"
    break;

  case 39: /* constant_integer_expression: T_NUM  */
#line 560 "Parser.y"
                                   {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2537 "parser.c"
    break;

  case 40: /* constant_integer_expression: T_IDENT  */
#line 563 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2546 "parser.c"
    break;

  case 41: /* constant_integer_expression: '-' constant_integer_expression  */
#line 567 "Parser.y"
                                                          {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2554 "parser.c"
    break;

  case 42: /* constant_integer_expression: constant_integer_expression T_SHIFT_LEFT constant_integer_expression  */
#line 570 "Parser.y"
                                                                                               {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2562 "parser.c"
    break;

  case 43: /* constant_integer_expression: constant_integer_expression '+' constant_integer_expression  */
#line 573 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num + yyvsp[0].payload.num;
			}
#line 2570 "parser.c"
    break;

  case 44: /* constant_integer_expression: constant_integer_expression '|' constant_integer_expression  */
#line 576 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num | yyvsp[0].payload.num;
			}
#line 2578 "parser.c"
    break;

  case 45: /* constant_integer_expression: constant_integer_expression '-' constant_integer_expression  */
#line 579 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num - yyvsp[0].payload.num;
			}
#line 2586 "parser.c"
    break;

  case 46: /* constant_integer_expression: constant_integer_expression T_SHIFT_RIGHT constant_integer_expression  */
#line 582 "Parser.y"
                                                                                                {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2594 "parser.c"
    break;

  case 47: /* constant_integer_expression: '(' constant_integer_expression ')'  */
#line 586 "Parser.y"
                        { 
				yyval.payload.num = yyvsp[-1].payload.num; 
			}
#line 2602 "parser.c"
    break;

  case 48: /* opt_enum_assignment: %empty  */
#line 590 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2610 "parser.c"
    break;

  case 49: /* opt_enum_assignment: T_ASSIGN constant_integer_expression  */
#line 593 "Parser.y"
                                                               {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2618 "parser.c"
    break;

  case 50: /* scope: %empty  */
#line 597 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2624 "parser.c"
    break;

  case 51: /* scope: T_STATIC  */
#line 598 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2630 "parser.c"
    break;

  case 55: /* $@7: %empty  */
#line 608 "Parser.y"
                { _bDefiningConst = 1; }
#line 2636 "parser.c"
    break;

  case 56: /* $@8: %empty  */
#line 608 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2642 "parser.c"
    break;

  case 57: /* constdef: $@7 variable_identifier T_ASSIGN constant_literal $@8  */
#line 609 "Parser.y"
                        {
				BOOL bString = (yyvsp[-1].payload.v.type == PKS_VT_STRING);
				sym_createSymbol(_currentIdentifierContext, yyvsp[-3].ident.s,
					S_CONSTANT, yyvsp[-1].payload.v.type, yyvsp[-1].payload.v.data, 0);
				freeident(&yyvsp[-3].ident);
				if (bString) {
					freeitem(&yyvsp[-1].payload.v.data.string);
				}
			}
#line 2656 "parser.c"
    break;

  case 58: /* constant_literal: simple_literal  */
#line 620 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2664 "parser.c"
    break;

  case 59: /* constant_literal: T_STRING  */
#line 623 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2673 "parser.c"
    break;

  case 60: /* variable_identifier: T_IDENT  */
#line 629 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2683 "parser.c"
    break;

  case 61: /* variable_identifier: T_VARIABLE  */
#line 634 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2694 "parser.c"
    break;

  case 62: /* variable_identifier: T_NUM  */
#line 640 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2705 "parser.c"
    break;

  case 63: /* variable_identifier: T_STRING  */
#line 646 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2714 "parser.c"
    break;

  case 64: /* variable_reference: T_VARIABLE  */
#line 652 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2722 "parser.c"
    break;

  case 65: /* variable_reference: T_IDENT  */
#line 655 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2733 "parser.c"
    break;

  case 66: /* macro_declaration: T_IDENT  */
#line 664 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2741 "parser.c"
    break;

  case 67: /* macro_declaration: T_FUNC  */
#line 667 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2751 "parser.c"
    break;

  case 68: /* macro_type: scope T_VOID  */
#line 673 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2764 "parser.c"
    break;

  case 69: /* macro_type: scope type_name  */
#line 682 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2777 "parser.c"
    break;

  case 70: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 692 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2787 "parser.c"
    break;

  case 72: /* var_decl: type_name variable_identifier assignment_expression  */
#line 700 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2799 "parser.c"
    break;

  case 73: /* var_decl: type_name variable_identifier  */
#line 706 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2809 "parser.c"
    break;

  case 75: /* optional_description: T_STRING  */
#line 714 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2818 "parser.c"
    break;

  case 84: /* non_empty_parameters: error  */
#line 732 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2826 "parser.c"
    break;

  case 85: /* type_name_optional: type_name  */
#line 736 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2835 "parser.c"
    break;

  case 86: /* type_name_optional: type_name '?'  */
#line 740 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2844 "parser.c"
    break;

  case 87: /* argument_declaration: type_name_optional variable_identifier  */
#line 745 "Parser.y"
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
#line 2859 "parser.c"
    break;

  case 88: /* argument_declaration: T_ELLIPSIS  */
#line 754 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 2869 "parser.c"
    break;

  case 91: /* $@9: %empty  */
#line 763 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2878 "parser.c"
    break;

  case 93: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 768 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2886 "parser.c"
    break;

  case 94: /* annotation_value: T_IDENT  */
#line 770 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2894 "parser.c"
    break;

  case 95: /* annotation_value: T_STRING  */
#line 772 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2902 "parser.c"
    break;

  case 99: /* $@10: %empty  */
#line 781 "Parser.y"
                                         {
					init_native();
				}
#line 2910 "parser.c"
    break;

  case 100: /* native_function_definition: T_NATIVE $@10 macrostart  */
#line 783 "Parser.y"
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
#line 2943 "parser.c"
    break;

  case 101: /* native_function_definition: error  */
#line 810 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 2952 "parser.c"
    break;

  case 102: /* $@11: %empty  */
#line 815 "Parser.y"
                  { init_macroDefinition(); }
#line 2958 "parser.c"
    break;

  case 103: /* macro_definition: $@11 macrostart block  */
#line 816 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 2966 "parser.c"
    break;

  case 108: /* statement: call_expression ';'  */
#line 826 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2972 "parser.c"
    break;

  case 109: /* statement: assignment ';'  */
#line 827 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2978 "parser.c"
    break;

  case 110: /* statement: if_expression  */
#line 828 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2984 "parser.c"
    break;

  case 111: /* statement: while  */
#line 829 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2990 "parser.c"
    break;

  case 112: /* statement: for_loop_expression  */
#line 830 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2996 "parser.c"
    break;

  case 113: /* statement: switch_expression  */
#line 831 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3002 "parser.c"
    break;

  case 118: /* statement: block  */
#line 836 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3008 "parser.c"
    break;

  case 119: /* statement: increment_expression ';'  */
#line 837 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3014 "parser.c"
    break;

  case 122: /* statement: error ';'  */
#line 840 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 3023 "parser.c"
    break;

  case 123: /* assignment: variable_reference assignment_expression  */
#line 845 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 3034 "parser.c"
    break;

  case 124: /* $@12: %empty  */
#line 852 "Parser.y"
                                                      {
				parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 3042 "parser.c"
    break;

  case 125: /* assignment: assignment_target '.' T_IDENT $@12 assignment_expression  */
#line 854 "Parser.y"
                                                {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3050 "parser.c"
    break;

  case 126: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 858 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3058 "parser.c"
    break;

  case 128: /* @13: %empty  */
#line 864 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3067 "parser.c"
    break;

  case 129: /* shorthand_assignment: variable_reference @13 shorthand_assignment_operator expression  */
#line 867 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3076 "parser.c"
    break;

  case 130: /* assignment_target: variable_reference  */
#line 872 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3085 "parser.c"
    break;

  case 131: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 878 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3091 "parser.c"
    break;

  case 132: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 879 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3097 "parser.c"
    break;

  case 133: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 880 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3103 "parser.c"
    break;

  case 134: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 881 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3109 "parser.c"
    break;

  case 135: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 882 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3115 "parser.c"
    break;

  case 136: /* assignment_expression: T_ASSIGN expression  */
#line 884 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3124 "parser.c"
    break;

  case 137: /* expression: binary_expression  */
#line 889 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3133 "parser.c"
    break;

  case 138: /* expression: range_expression  */
#line 893 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3142 "parser.c"
    break;

  case 140: /* $@14: %empty  */
#line 899 "Parser.y"
                                                                       { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3148 "parser.c"
    break;

  case 143: /* range_increment: T_DOTDOT binary_expression  */
#line 902 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3154 "parser.c"
    break;

  case 144: /* minusminus_plusplus: T_MINUSMINUS  */
#line 905 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3160 "parser.c"
    break;

  case 145: /* minusminus_plusplus: T_PLUSPLUS  */
#line 906 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3166 "parser.c"
    break;

  case 146: /* increment_expression: variable_reference minusminus_plusplus  */
#line 909 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3175 "parser.c"
    break;

  case 147: /* simple_term: value  */
#line 914 "Parser.y"
                   { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3184 "parser.c"
    break;

  case 148: /* simple_term: call_expression  */
#line 918 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3192 "parser.c"
    break;

  case 149: /* simple_term: constructor_expression  */
#line 921 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3200 "parser.c"
    break;

  case 150: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 925 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 3209 "parser.c"
    break;

  case 151: /* unary_expression: '!' binary_expression  */
#line 930 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3217 "parser.c"
    break;

  case 152: /* unary_expression: type_cast expression  */
#line 933 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3226 "parser.c"
    break;

  case 153: /* unary_expression: '~' binary_expression  */
#line 937 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = yyvsp[0].ident.type; }
#line 3232 "parser.c"
    break;

  case 154: /* unary_expression: '+' binary_expression  */
#line 938 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3238 "parser.c"
    break;

  case 155: /* unary_expression: '-' variable_reference  */
#line 939 "Parser.y"
                                                 { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3247 "parser.c"
    break;

  case 156: /* unary_expression: '-' '(' expression ')'  */
#line 943 "Parser.y"
                                                 { 
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=-1}); YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3256 "parser.c"
    break;

  case 157: /* sub_expression: simple_term  */
#line 948 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3265 "parser.c"
    break;

  case 158: /* sub_expression: '(' binary_expression ')'  */
#line 952 "Parser.y"
                                                    {
				yyval.payload.v = yyvsp[-1].payload.v;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3274 "parser.c"
    break;

  case 159: /* binary_expression: simple_term  */
#line 958 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3280 "parser.c"
    break;

  case 160: /* binary_expression: binary_expression '.' T_IDENT  */
#line 960 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3289 "parser.c"
    break;

  case 161: /* binary_expression: unary_expression  */
#line 964 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3297 "parser.c"
    break;

  case 162: /* binary_expression: binary_expression '[' expression ']'  */
#line 967 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3307 "parser.c"
    break;

  case 163: /* binary_expression: binary_expression '~' binary_expression  */
#line 972 "Parser.y"
                                                                    { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); }
#line 3313 "parser.c"
    break;

  case 164: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 973 "Parser.y"
                                                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); }
#line 3319 "parser.c"
    break;

  case 165: /* binary_expression: binary_expression '&' binary_expression  */
#line 974 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); }
#line 3325 "parser.c"
    break;

  case 166: /* binary_expression: binary_expression '|' binary_expression  */
#line 975 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); }
#line 3331 "parser.c"
    break;

  case 167: /* binary_expression: binary_expression '+' binary_expression  */
#line 976 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3337 "parser.c"
    break;

  case 168: /* binary_expression: binary_expression '^' binary_expression  */
#line 977 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); }
#line 3343 "parser.c"
    break;

  case 169: /* binary_expression: binary_expression '-' binary_expression  */
#line 978 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); }
#line 3349 "parser.c"
    break;

  case 170: /* binary_expression: binary_expression '*' binary_expression  */
#line 979 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3358 "parser.c"
    break;

  case 171: /* binary_expression: binary_expression '/' binary_expression  */
#line 983 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3364 "parser.c"
    break;

  case 172: /* binary_expression: binary_expression '%' binary_expression  */
#line 984 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3370 "parser.c"
    break;

  case 173: /* binary_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 985 "Parser.y"
                                                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3376 "parser.c"
    break;

  case 174: /* binary_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 986 "Parser.y"
                                                                            { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3382 "parser.c"
    break;

  case 175: /* binary_expression: binary_expression T_POWER_TO binary_expression  */
#line 987 "Parser.y"
                                                                         { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3388 "parser.c"
    break;

  case 176: /* @15: %empty  */
#line 988 "Parser.y"
                                                  {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3397 "parser.c"
    break;

  case 177: /* binary_expression: binary_expression T_AND @15 binary_expression  */
#line 991 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3406 "parser.c"
    break;

  case 178: /* @16: %empty  */
#line 995 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3415 "parser.c"
    break;

  case 179: /* binary_expression: binary_expression T_OR @16 binary_expression  */
#line 998 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3424 "parser.c"
    break;

  case 180: /* binary_expression: binary_expression '<' binary_expression  */
#line 1002 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3430 "parser.c"
    break;

  case 181: /* binary_expression: binary_expression '>' binary_expression  */
#line 1003 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3436 "parser.c"
    break;

  case 182: /* binary_expression: binary_expression T_LE binary_expression  */
#line 1004 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3442 "parser.c"
    break;

  case 183: /* binary_expression: binary_expression T_GE binary_expression  */
#line 1005 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3448 "parser.c"
    break;

  case 184: /* binary_expression: binary_expression T_EQ binary_expression  */
#line 1006 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3454 "parser.c"
    break;

  case 185: /* binary_expression: binary_expression T_NE binary_expression  */
#line 1007 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3460 "parser.c"
    break;

  case 186: /* binary_expression: '(' binary_expression ')'  */
#line 1008 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3466 "parser.c"
    break;

  case 187: /* binary_expression: ternary_expression  */
#line 1009 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3475 "parser.c"
    break;

  case 188: /* binary_expression: variable_reference assignment_expression  */
#line 1013 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3484 "parser.c"
    break;

  case 190: /* condition: '(' binary_expression  */
#line 1021 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3492 "parser.c"
    break;

  case 191: /* value: T_VARIABLE  */
#line 1025 "Parser.y"
                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3501 "parser.c"
    break;

  case 192: /* value: string  */
#line 1029 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3511 "parser.c"
    break;

  case 193: /* value: simple_literal  */
#line 1034 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3517 "parser.c"
    break;

  case 194: /* value: T_IDENT  */
#line 1035 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3528 "parser.c"
    break;

  case 195: /* string: T_STRING  */
#line 1042 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3534 "parser.c"
    break;

  case 196: /* string: string T_STRING  */
#line 1043 "Parser.y"
                                          { 
				if ((yyval.ident.s = malloc(strlen(yyvsp[-1].ident.s)+strlen(yyvsp[0].ident.s)+1)) != 0) {
					strcat(strcpy(yyval.ident.s,yyvsp[-1].ident.s),yyvsp[0].ident.s);
					freeident(&yyvsp[-1].ident);
					freeident(&yyvsp[0].ident);
				} else {
					yyerror("String too long: buffer overflow");
					yyval.ident = yyvsp[0].ident;
				}
			}
#line 3549 "parser.c"
    break;

  case 197: /* break: T_BREAK opt_num ';'  */
#line 1055 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3555 "parser.c"
    break;

  case 198: /* continue: T_CONTINUE opt_num ';'  */
#line 1057 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3565 "parser.c"
    break;

  case 199: /* return_expression: T_RETURN ';'  */
#line 1064 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3573 "parser.c"
    break;

  case 200: /* return_expression: T_RETURN expression ';'  */
#line 1067 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3581 "parser.c"
    break;

  case 201: /* opt_num: %empty  */
#line 1071 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3587 "parser.c"
    break;

  case 202: /* opt_num: T_NUM  */
#line 1072 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3593 "parser.c"
    break;

  case 207: /* case_selector: T_DEFAULT ':'  */
#line 1081 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3601 "parser.c"
    break;

  case 208: /* case_condition: integer_literal  */
#line 1086 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3609 "parser.c"
    break;

  case 209: /* case_condition: T_STRING  */
#line 1089 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3617 "parser.c"
    break;

  case 210: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1092 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3625 "parser.c"
    break;

  case 211: /* label: T_IDENT ':'  */
#line 1096 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3634 "parser.c"
    break;

  case 212: /* goto_expression: T_GOTO T_IDENT  */
#line 1102 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3643 "parser.c"
    break;

  case 213: /* $@17: %empty  */
#line 1109 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3653 "parser.c"
    break;

  case 214: /* switch_expression: T_SWITCH '(' expression ')' $@17 '{' case_clauses '}'  */
#line 1115 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3666 "parser.c"
    break;

  case 215: /* $@18: %empty  */
#line 1125 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3675 "parser.c"
    break;

  case 216: /* for_loop_expression: T_FOR for_clause $@18 local_block  */
#line 1128 "Parser.y"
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
#line 3692 "parser.c"
    break;

  case 219: /* $@19: %empty  */
#line 1144 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3700 "parser.c"
    break;

  case 220: /* $@20: %empty  */
#line 1146 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3708 "parser.c"
    break;

  case 221: /* $@21: %empty  */
#line 1148 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3717 "parser.c"
    break;

  case 222: /* for_to_clause: '(' opt_for_initializer $@19 ';' binary_expression ';' $@20 for_increment $@21 ')'  */
#line 1151 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3725 "parser.c"
    break;

  case 224: /* $@22: %empty  */
#line 1156 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3733 "parser.c"
    break;

  case 225: /* opt_for_initializer: type_name variable_identifier $@22 assignment_expression  */
#line 1158 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3741 "parser.c"
    break;

  case 226: /* for_clause: for_to_clause  */
#line 1162 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3749 "parser.c"
    break;

  case 227: /* for_clause: in_clause  */
#line 1165 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3757 "parser.c"
    break;

  case 228: /* for_clause: error  */
#line 1168 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3768 "parser.c"
    break;

  case 229: /* in_clause_begin: type_name variable_identifier  */
#line 1175 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3781 "parser.c"
    break;

  case 230: /* in_clause_begin: T_VARIABLE  */
#line 1184 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3795 "parser.c"
    break;

  case 231: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1194 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3808 "parser.c"
    break;

  case 232: /* $@23: %empty  */
#line 1203 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3816 "parser.c"
    break;

  case 233: /* $@24: %empty  */
#line 1205 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3825 "parser.c"
    break;

  case 234: /* while: T_WHILE $@23 condition $@24 local_block  */
#line 1208 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3837 "parser.c"
    break;

  case 238: /* $@25: %empty  */
#line 1224 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 3846 "parser.c"
    break;

  case 239: /* $@26: %empty  */
#line 1227 "Parser.y"
                                      {
				_iflevel--;
			}
#line 3854 "parser.c"
    break;

  case 240: /* if_expression: T_IF condition $@25 local_block $@26 else_clause  */
#line 1229 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3863 "parser.c"
    break;

  case 241: /* $@27: %empty  */
#line 1234 "Parser.y"
                                   {
				if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor(yyvsp[0].ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			}
#line 3876 "parser.c"
    break;

  case 242: /* $@28: %empty  */
#line 1241 "Parser.y"
                                             {
				_iflevel--;
			}
#line 3884 "parser.c"
    break;

  case 243: /* $@29: %empty  */
#line 1243 "Parser.y"
                              {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			}
#line 3893 "parser.c"
    break;

  case 244: /* ternary_expression: sub_expression $@27 '?' sub_expression $@28 ':' $@29 sub_expression  */
#line 1246 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3904 "parser.c"
    break;

  case 245: /* else_clause: %empty  */
#line 1253 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3913 "parser.c"
    break;

  case 246: /* $@30: %empty  */
#line 1257 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3923 "parser.c"
    break;

  case 251: /* @31: %empty  */
#line 1269 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 3935 "parser.c"
    break;

  case 252: /* call_expression: T_FUNC '(' @31 parameter_list closing_paren  */
#line 1275 "Parser.y"
                                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction(yyvsp[-4].payload.funcp)}, 
						*_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
				_currentNativeMethodCalled = 0;
				PARAMETER_TYPE_DESCRIPTOR descriptor = function_getParameterTypeDescriptor(yyvsp[-4].payload.funcp, 0);
				yyval.ident.type = descriptor.pt_valueType;
				yyval.ident.isOptional = descriptor.pt_isOptional;
			}
#line 3950 "parser.c"
    break;

  case 253: /* @32: %empty  */
#line 1285 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 3961 "parser.c"
    break;

  case 254: /* call_expression: function_id_or_pointer '(' @32 parameter_list closing_paren  */
#line 1290 "Parser.y"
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
#line 3977 "parser.c"
    break;

  case 255: /* call_expression: array_constructor  */
#line 1301 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3985 "parser.c"
    break;

  case 256: /* call_expression: map_constructor  */
#line 1304 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 3993 "parser.c"
    break;

  case 257: /* @33: %empty  */
#line 1308 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 4003 "parser.c"
    break;

  case 258: /* array_constructor: '[' @33 parameter_list ']'  */
#line 1312 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 4013 "parser.c"
    break;

  case 259: /* @34: %empty  */
#line 1318 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 4023 "parser.c"
    break;

  case 260: /* map_constructor: '{' @34 optional_map_associates '}'  */
#line 1322 "Parser.y"
                                      {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 4033 "parser.c"
    break;

  case 265: /* @35: %empty  */
#line 1338 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 4044 "parser.c"
    break;

  case 267: /* function_id_or_pointer: '*' variable_reference  */
#line 1346 "Parser.y"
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
#line 4059 "parser.c"
    break;

  case 268: /* function_id_or_pointer: T_IDENT  */
#line 1357 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 4069 "parser.c"
    break;

  case 269: /* parameter: expression  */
#line 1363 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4075 "parser.c"
    break;

  case 270: /* parameter: T_ELLIPSIS expression  */
#line 1364 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4084 "parser.c"
    break;

  case 271: /* type_cast: '(' type_name ')'  */
#line 1369 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 4093 "parser.c"
    break;

  case 272: /* type_name: T_TYPE_IDENTIFIER  */
#line 1374 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4102 "parser.c"
    break;

  case 273: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1378 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4111 "parser.c"
    break;

  case 275: /* array_size: '[' T_NUM ']'  */
#line 1384 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4119 "parser.c"
    break;

  case 276: /* boolean_literal: T_TRUE  */
#line 1388 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4128 "parser.c"
    break;

  case 277: /* boolean_literal: T_FALSE  */
#line 1391 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4137 "parser.c"
    break;

  case 278: /* null_literal: T_NULL  */
#line 1396 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4146 "parser.c"
    break;

  case 279: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1401 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4155 "parser.c"
    break;

  case 280: /* integer_literal: T_NUM  */
#line 1406 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4164 "parser.c"
    break;

  case 281: /* integer_literal: '-' T_NUM  */
#line 1410 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = -yyvsp[0].payload.num;
		}
#line 4173 "parser.c"
    break;

  case 282: /* character_literal: T_CHARACTER  */
#line 1416 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4183 "parser.c"
    break;

  case 283: /* simple_literal: integer_literal  */
#line 1422 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4196 "parser.c"
    break;

  case 284: /* simple_literal: float_literal  */
#line 1430 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4209 "parser.c"
    break;

  case 285: /* simple_literal: character_literal  */
#line 1438 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4222 "parser.c"
    break;

  case 286: /* simple_literal: null_literal  */
#line 1446 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4235 "parser.c"
    break;

  case 287: /* simple_literal: boolean_literal  */
#line 1454 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4248 "parser.c"
    break;


#line 4252 "parser.c"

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

#line 1462 "Parser.y"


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

