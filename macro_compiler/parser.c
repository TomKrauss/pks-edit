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
extern int macro_lookupNamespace(const char* pszNamespacename);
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
  YYSYMBOL_opt_enum_value = 103,           /* opt_enum_value  */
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
  YYSYMBOL_ternary_expression = 154,       /* ternary_expression  */
  YYSYMBOL_155_15 = 155,                   /* $@15  */
  YYSYMBOL_sub_expression = 156,           /* sub_expression  */
  YYSYMBOL_binary_expression = 157,        /* binary_expression  */
  YYSYMBOL_158_16 = 158,                   /* @16  */
  YYSYMBOL_159_17 = 159,                   /* @17  */
  YYSYMBOL_condition = 160,                /* condition  */
  YYSYMBOL_value = 161,                    /* value  */
  YYSYMBOL_string = 162,                   /* string  */
  YYSYMBOL_break = 163,                    /* break  */
  YYSYMBOL_continue = 164,                 /* continue  */
  YYSYMBOL_return_expression = 165,        /* return_expression  */
  YYSYMBOL_opt_num = 166,                  /* opt_num  */
  YYSYMBOL_case_clauses = 167,             /* case_clauses  */
  YYSYMBOL_case_clause = 168,              /* case_clause  */
  YYSYMBOL_case_selector = 169,            /* case_selector  */
  YYSYMBOL_case_condition = 170,           /* case_condition  */
  YYSYMBOL_label = 171,                    /* label  */
  YYSYMBOL_goto_expression = 172,          /* goto_expression  */
  YYSYMBOL_switch_expression = 173,        /* switch_expression  */
  YYSYMBOL_174_18 = 174,                   /* $@18  */
  YYSYMBOL_for_loop_expression = 175,      /* for_loop_expression  */
  YYSYMBOL_176_19 = 176,                   /* $@19  */
  YYSYMBOL_for_increment = 177,            /* for_increment  */
  YYSYMBOL_for_to_clause = 178,            /* for_to_clause  */
  YYSYMBOL_179_20 = 179,                   /* $@20  */
  YYSYMBOL_180_21 = 180,                   /* $@21  */
  YYSYMBOL_181_22 = 181,                   /* $@22  */
  YYSYMBOL_opt_for_initializer = 182,      /* opt_for_initializer  */
  YYSYMBOL_183_23 = 183,                   /* $@23  */
  YYSYMBOL_for_clause = 184,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 185,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 186,                /* in_clause  */
  YYSYMBOL_while = 187,                    /* while  */
  YYSYMBOL_188_24 = 188,                   /* $@24  */
  YYSYMBOL_189_25 = 189,                   /* $@25  */
  YYSYMBOL_local_block = 190,              /* local_block  */
  YYSYMBOL_closing_brace = 191,            /* closing_brace  */
  YYSYMBOL_if_expression = 192,            /* if_expression  */
  YYSYMBOL_193_26 = 193,                   /* $@26  */
  YYSYMBOL_194_27 = 194,                   /* $@27  */
  YYSYMBOL_else_clause = 195,              /* else_clause  */
  YYSYMBOL_196_28 = 196,                   /* $@28  */
  YYSYMBOL_stmntlist = 197,                /* stmntlist  */
  YYSYMBOL_closing_paren = 198,            /* closing_paren  */
  YYSYMBOL_call_expression = 199,          /* call_expression  */
  YYSYMBOL_200_29 = 200,                   /* @29  */
  YYSYMBOL_201_30 = 201,                   /* @30  */
  YYSYMBOL_array_constructor = 202,        /* array_constructor  */
  YYSYMBOL_203_31 = 203,                   /* @31  */
  YYSYMBOL_map_constructor = 204,          /* map_constructor  */
  YYSYMBOL_205_32 = 205,                   /* @32  */
  YYSYMBOL_optional_map_associates = 206,  /* optional_map_associates  */
  YYSYMBOL_map_associates = 207,           /* map_associates  */
  YYSYMBOL_map_associate = 208,            /* map_associate  */
  YYSYMBOL_209_33 = 209,                   /* @33  */
  YYSYMBOL_function_id_or_pointer = 210,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 211,                /* parameter  */
  YYSYMBOL_type_cast = 212,                /* type_cast  */
  YYSYMBOL_type_name = 213,                /* type_name  */
  YYSYMBOL_array_size = 214,               /* array_size  */
  YYSYMBOL_boolean_literal = 215,          /* boolean_literal  */
  YYSYMBOL_null_literal = 216,             /* null_literal  */
  YYSYMBOL_float_literal = 217,            /* float_literal  */
  YYSYMBOL_integer_literal = 218,          /* integer_literal  */
  YYSYMBOL_character_literal = 219,        /* character_literal  */
  YYSYMBOL_simple_literal = 220            /* simple_literal  */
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
#define YYLAST   982

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  79
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  142
/* YYNRULES -- Number of rules.  */
#define YYNRULES  281
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  449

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
       0,   472,   472,   475,   480,   472,   486,   487,   489,   490,
     493,   496,   501,   502,   504,   509,   510,   511,   512,   513,
     515,   516,   517,   519,   519,   521,   521,   523,   523,   525,
     529,   533,   534,   536,   540,   541,   543,   544,   546,   550,
     553,   558,   561,   564,   567,   570,   574,   575,   579,   582,
     583,   585,   585,   585,   597,   600,   606,   611,   617,   623,
     629,   632,   641,   644,   650,   659,   668,   675,   677,   683,
     689,   691,   696,   697,   700,   702,   704,   705,   707,   708,
     709,   713,   717,   722,   731,   737,   738,   740,   740,   745,
     747,   749,   753,   754,   755,   758,   758,   787,   792,   792,
     797,   799,   800,   802,   803,   804,   805,   806,   807,   808,
     809,   810,   811,   812,   813,   814,   815,   816,   817,   822,
     829,   829,   835,   838,   841,   841,   849,   855,   856,   857,
     858,   859,   861,   866,   870,   874,   879,   880,   880,   882,
     883,   886,   887,   890,   895,   899,   902,   906,   911,   914,
     918,   919,   920,   924,   929,   929,   938,   942,   948,   950,
     954,   957,   962,   963,   964,   965,   966,   967,   968,   969,
     973,   974,   975,   976,   977,   978,   978,   985,   985,   992,
     993,   994,   995,   996,   997,   998,   999,  1006,  1007,  1011,
    1015,  1020,  1021,  1028,  1029,  1040,  1043,  1050,  1053,  1057,
    1058,  1060,  1061,  1063,  1065,  1067,  1072,  1075,  1078,  1082,
    1088,  1095,  1094,  1111,  1111,  1127,  1128,  1130,  1132,  1134,
    1130,  1141,  1142,  1142,  1148,  1151,  1154,  1161,  1170,  1180,
    1189,  1191,  1189,  1203,  1205,  1207,  1210,  1213,  1210,  1220,
    1224,  1224,  1231,  1232,  1234,  1236,  1236,  1252,  1252,  1268,
    1271,  1275,  1275,  1285,  1285,  1295,  1297,  1300,  1302,  1305,
    1305,  1313,  1324,  1330,  1331,  1336,  1341,  1345,  1350,  1351,
    1355,  1358,  1363,  1368,  1373,  1377,  1383,  1389,  1397,  1405,
    1413,  1421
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
  "enum_value_definitions", "enum_values", "enum_value", "opt_enum_value",
  "opt_enum_assignment", "scope", "constants", "constant_list", "constdef",
  "$@7", "$@8", "constant_literal", "variable_identifier",
  "variable_reference", "macro_declaration", "macro_type", "macrostart",
  "global_var", "var_decl", "optional_description", "argument_list",
  "non_empty_arguments", "parameter_list", "non_empty_parameters",
  "type_name_optional", "argument_declaration", "annotations",
  "annotation", "$@9", "annotation_value", "annotation_values",
  "native_function_definition", "$@10", "macro_definition", "$@11",
  "block", "var_decls", "statement", "assignment", "$@12",
  "shorthand_assignment", "@13", "assignment_target",
  "shorthand_assignment_operator", "assignment_expression", "expression",
  "range_expression", "$@14", "range_increment", "minusminus_plusplus",
  "increment_expression", "simple_term", "constructor_expression",
  "unary_expression", "ternary_expression", "$@15", "sub_expression",
  "binary_expression", "@16", "@17", "condition", "value", "string",
  "break", "continue", "return_expression", "opt_num", "case_clauses",
  "case_clause", "case_selector", "case_condition", "label",
  "goto_expression", "switch_expression", "$@18", "for_loop_expression",
  "$@19", "for_increment", "for_to_clause", "$@20", "$@21", "$@22",
  "opt_for_initializer", "$@23", "for_clause", "in_clause_begin",
  "in_clause", "while", "$@24", "$@25", "local_block", "closing_brace",
  "if_expression", "$@26", "$@27", "else_clause", "$@28", "stmntlist",
  "closing_paren", "call_expression", "@29", "@30", "array_constructor",
  "@31", "map_constructor", "@32", "optional_map_associates",
  "map_associates", "map_associate", "@33", "function_id_or_pointer",
  "parameter", "type_cast", "type_name", "array_size", "boolean_literal",
  "null_literal", "float_literal", "integer_literal", "character_literal",
  "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-338)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-263)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -338,   101,    42,  -338,   105,  -338,    83,   158,  -338,   143,
    -338,  -338,    98,   178,  -338,     9,  -338,  -338,  -338,   112,
     162,   111,   114,   128,   180,  -338,  -338,  -338,   123,  -338,
    -338,  -338,   104,   124,  -338,   129,   112,  -338,   153,  -338,
     129,  -338,  -338,  -338,  -338,   168,  -338,   171,   177,    60,
    -338,   142,  -338,  -338,  -338,  -338,  -338,   203,  -338,   140,
      -4,  -338,   204,   246,  -338,   243,   162,  -338,  -338,  -338,
     215,  -338,   189,   190,  -338,   108,  -338,   186,  -338,   576,
    -338,   122,   134,  -338,   221,   196,  -338,   199,   197,   162,
     129,   254,   142,  -338,  -338,  -338,  -338,  -338,  -338,  -338,
    -338,   257,  -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,
     246,  -338,   261,    11,  -338,   202,   231,   608,   608,   608,
      -6,    45,  -338,  -338,   486,   204,  -338,  -338,   206,  -338,
    -338,  -338,  -338,   698,  -338,   259,  -338,  -338,  -338,   210,
     576,  -338,  -338,  -338,  -338,  -338,   213,     0,  -338,    60,
     243,    60,  -338,   220,  -338,  -338,  -338,  -338,   209,   219,
    -338,   515,  -338,   888,   913,   188,  -338,  -338,   576,  -338,
    -338,   280,   273,   226,   665,   232,  -338,   230,   608,   608,
     608,   608,   608,   608,  -338,  -338,   608,   608,   608,   608,
     608,   608,   608,   608,   608,   608,   608,   608,   608,   608,
     576,   292,  -338,  -338,  -338,   152,  -338,  -338,   175,   155,
    -338,  -338,  -338,  -338,  -338,  -338,   234,   311,   754,   236,
    -338,   576,   242,   247,  -338,  -338,   260,   249,   252,  -338,
    -338,  -338,  -338,   637,   838,   913,   913,   913,   151,   151,
     608,   608,   620,   620,   164,   888,   888,   888,   913,   620,
     620,   188,   188,   164,   164,   164,   255,  -338,   311,  -338,
     266,   269,   129,  -338,   270,  -338,   330,   332,   408,  -338,
     275,  -338,  -338,  -338,     7,  -338,  -338,   273,   278,  -338,
     576,  -338,   281,   334,   863,   863,  -338,   275,   337,   152,
    -338,  -338,  -338,  -338,   288,     8,    73,   287,  -338,   346,
     289,   347,   347,   547,  -338,   348,   106,   296,  -338,   169,
     298,  -338,   167,   299,  -338,  -338,  -338,  -338,   303,  -338,
    -338,  -338,  -338,   305,   317,  -338,  -338,  -338,    36,  -338,
     637,   608,  -338,  -338,  -338,  -338,  -338,  -338,  -338,    -2,
    -338,  -338,  -338,  -338,   608,  -338,   287,  -338,   576,  -338,
     318,   320,  -338,   321,  -338,  -338,   194,  -338,  -338,  -338,
    -338,  -338,  -338,   608,   365,  -338,  -338,  -338,  -338,  -338,
    -338,  -338,  -338,  -338,  -338,  -338,   314,   129,   452,   783,
     452,  -338,   319,  -338,  -338,  -338,  -338,  -338,  -338,  -338,
    -338,   576,   723,  -338,   327,   576,   322,   364,  -338,  -338,
    -338,  -338,   452,  -338,  -338,   204,   204,   608,   323,   204,
     305,   369,  -338,   333,  -338,  -338,   812,  -338,  -338,  -338,
    -338,  -338,   184,  -338,   452,    20,   325,   329,   184,   169,
      45,  -338,   384,  -338,   335,  -338,  -338,  -338,  -338,  -338,
     218,  -338,  -338,  -338,   394,  -338,   339,  -338,  -338
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    12,     0,     3,    11,     0,
      15,    13,     0,     4,    14,     0,    87,    47,    51,     6,
       0,     0,     0,     0,    85,    25,    23,    27,     0,    21,
      20,    22,     0,    48,    49,     0,     6,     8,   266,    67,
       0,    17,    18,    97,    95,     0,    86,     0,     0,     0,
      19,    92,    51,    56,    58,    59,    57,     0,     7,    85,
       0,   267,    69,    46,    16,    34,     0,    30,    29,    28,
      90,    91,    93,     0,    50,     0,    98,     0,   268,   136,
      68,     0,     0,    96,    41,     0,    35,    36,     0,    31,
       0,     0,    92,    88,   274,   273,    55,   276,   270,   271,
     272,     0,    52,   281,   280,   278,   277,   279,    54,     9,
      46,   269,     0,   192,   193,     0,   189,     0,     0,     0,
       0,     0,   251,   253,   136,     0,   132,   134,   158,   146,
     160,   135,   154,   133,   144,   190,   145,   249,   250,     0,
     136,   191,    64,    65,    62,    63,     0,     0,    38,     0,
       0,     0,    32,     0,    89,    94,   275,    53,     0,     0,
     245,     0,   158,   148,   150,   151,    61,    60,   136,   152,
     261,     0,   255,     0,     0,     0,   186,     0,     0,     0,
       0,     0,     0,     0,   177,   175,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     136,     0,   194,   247,   149,    72,    40,    39,     0,    42,
      26,    37,    24,    33,   101,    99,     0,     0,     0,     0,
      80,   136,     0,    77,   263,    78,     0,     0,   256,   257,
     157,   185,   265,     0,   137,   163,   184,   183,   172,   173,
       0,     0,   181,   182,   174,   164,   165,   167,   162,   179,
     180,   166,   168,   169,   170,   171,     0,   159,     0,    84,
       0,    73,     0,    74,    81,    43,     0,     0,     0,   147,
       0,   153,   264,   252,   136,   259,   254,     0,   192,   189,
     136,   156,     0,   139,   178,   176,   161,     0,    70,     0,
      83,    82,    44,    45,     0,     0,    61,     0,   230,     0,
       0,   199,   199,     0,   103,   101,   124,   117,   114,     0,
       0,   123,     0,     0,   110,   111,   112,   116,     0,   109,
     108,   107,   106,     0,     0,   244,   246,    79,     0,   258,
       0,     0,   138,   248,    71,    66,    75,   118,   226,   221,
     224,   213,   225,   209,     0,   236,     0,   210,   136,   200,
       0,     0,   197,     0,   142,   141,     0,   119,   143,   102,
     117,   243,   105,     0,     0,   115,   113,   235,   100,   104,
     192,   260,   155,   140,   228,   217,     0,     0,     0,   188,
       0,   231,     0,   195,   196,   198,   130,   131,   127,   128,
     129,   136,     0,   120,     0,   136,   222,     0,   233,   214,
     187,   237,     0,   211,   125,     0,     0,     0,     0,     0,
       0,   239,   232,     0,   122,   121,     0,   229,   223,   234,
     240,   238,   201,   218,     0,     0,     0,     0,   201,     0,
       0,   241,   274,   207,     0,   206,   205,   212,   202,   203,
     124,   216,   215,   219,     0,   204,     0,   208,   220
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -338,  -338,  -338,  -338,  -338,   376,  -338,  -338,  -338,  -338,
    -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,   -63,   326,
    -338,  -338,   267,  -338,   211,  -338,   405,  -338,  -338,   368,
    -338,  -338,  -338,   -40,  -114,  -338,  -338,   313,  -338,   -17,
    -338,  -338,  -338,  -189,  -338,  -338,   132,    24,  -338,  -338,
    -338,   336,  -338,  -338,  -338,  -338,   268,  -338,  -337,  -338,
    -338,    -5,  -338,  -338,  -338,  -120,   -77,  -338,  -338,  -338,
    -338,    -3,   -78,  -338,  -338,  -338,  -338,  -213,   -84,  -338,
    -338,    84,   103,  -338,  -338,  -338,  -338,   136,    13,  -338,
    -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,
    -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,
    -338,  -261,    32,  -338,  -338,  -338,  -338,  -338,  -305,   156,
    -260,  -338,  -338,  -338,  -338,  -338,  -338,  -338,  -338,   170,
    -338,  -338,   174,  -338,   -45,  -338,  -338,  -338,  -338,    19,
    -338,   370
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    37,    59,     5,     7,    11,
      13,    28,    29,    48,    30,    47,    31,    49,    69,    88,
      89,    85,    86,    87,   209,   148,    81,    21,    33,    34,
      35,   157,   102,    57,   125,   146,    82,    83,    22,   360,
     335,   260,   261,   222,   223,   262,   263,    23,    24,    32,
      72,    73,    45,    63,   109,   110,   308,   268,   309,   310,
     406,   311,   356,   312,   391,    80,   224,   127,   283,   332,
     358,   313,   162,   129,   130,   131,   177,   132,   133,   241,
     240,   345,   134,   135,   314,   315,   316,   350,   427,   428,
     429,   434,   317,   318,   319,   413,   320,   378,   443,   340,
     394,   430,   446,   375,   409,   341,   376,   342,   321,   346,
     402,   399,   368,   322,   380,   411,   421,   424,   323,   326,
     136,   217,   258,   137,   171,   138,   172,   227,   228,   229,
     328,   139,   225,   140,    40,    61,   103,   104,   105,   106,
     107,   141
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      62,   128,   126,    39,   361,   176,   169,   170,   324,   338,
     166,   156,    38,    77,    25,    26,   206,   207,   112,    27,
     282,    90,   221,   113,    94,    95,   114,    97,   270,    98,
      99,   100,   115,   163,   164,   165,   143,   432,   167,   433,
     174,   398,   374,   398,    90,     4,   128,   173,    46,   324,
     153,   116,   370,    94,    95,   114,    97,   -61,    98,    99,
     100,   166,   128,   204,   208,   398,   117,   118,   168,   287,
     119,   120,   121,    78,    67,   122,    68,   218,   123,   175,
     279,   124,   339,    76,   101,  -262,   210,   398,   212,   167,
     128,   219,   410,   128,   234,   235,   236,   237,   238,   239,
     101,     3,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   175,   372,   324,   401,
     324,     6,   128,   256,   439,    94,    95,    96,    97,    43,
      98,    99,   100,   354,   355,   142,    38,   324,    44,   128,
      -5,   412,   324,   128,   272,    53,    54,  -262,    55,    16,
     144,   343,    79,     8,   306,   281,   284,   285,    70,   145,
     264,    71,    12,   431,   324,     9,    38,   259,    14,   324,
     294,    36,   101,    56,  -126,  -126,    38,   295,    51,   -85,
     128,    41,    15,    38,    42,   296,   357,    16,   -85,    16,
      17,   206,   207,    50,   115,   306,   128,    52,   297,    18,
     298,   299,   128,   173,   266,   267,   188,   300,  -242,  -242,
     301,   302,   303,   167,   195,   196,   197,   198,   199,   200,
     201,    60,   290,   425,   426,   128,   353,   386,   387,   388,
     389,   390,   200,   201,   121,   363,   364,   122,    64,   304,
     305,  -242,    65,   188,   264,   354,   355,   373,    66,    75,
      79,   307,   281,   197,   198,   199,   200,   201,    17,    84,
     379,    91,    92,   111,   306,    93,   306,   147,   149,   151,
     128,   382,   150,   154,   156,   159,   160,   -60,   202,   392,
     214,   220,  -156,   306,   203,   414,   415,   205,   306,   418,
     213,   112,   226,   216,   377,   221,   113,    94,    95,   114,
      97,   230,    98,    99,   100,   115,   233,   232,   257,   269,
     306,   271,   220,   128,   404,   306,   440,   128,   408,   273,
     274,   276,   112,   416,   116,   277,   221,   113,    94,    95,
     114,    97,   286,    98,    99,   100,   115,   396,   275,   117,
     118,   288,   289,   119,   120,   121,   291,   292,   122,   293,
     325,   123,  -262,  -136,   124,   116,   334,   -76,   337,   330,
     331,   344,   347,   348,   349,   294,   359,  -253,   362,   365,
     117,   118,   295,   366,   119,   120,   121,   367,    38,   122,
     296,   393,   123,  -253,  -136,   124,   -76,   369,   383,   115,
     384,   385,   395,   297,   403,   298,   299,   407,   417,   420,
    -227,   437,   300,   436,   422,   301,   302,   303,   167,   294,
     444,   447,    58,   445,   448,   152,   295,   211,    20,   265,
      74,   336,    38,   158,   296,   441,   215,   442,   155,   121,
     381,   371,   122,   115,   304,   305,  -101,   297,   351,   298,
     299,   438,   419,   333,   435,   108,   300,   329,   327,   301,
     302,   303,   167,   294,     0,     0,     0,     0,     0,     0,
     295,     0,     0,     0,     0,     0,    38,     0,   296,     0,
       0,     0,     0,   121,     0,     0,   122,   115,   304,   305,
    -242,   297,     0,   298,   299,     0,     0,     0,     0,     0,
     300,     0,     0,   301,   302,   303,   167,   112,     0,     0,
      38,     0,   113,    94,    95,   114,    97,     0,    98,    99,
     100,   115,     0,     0,     0,     0,     0,   121,     0,     0,
     122,     0,   304,   397,     0,     0,   112,     0,     0,    38,
     116,   113,    94,    95,   114,    97,     0,    98,    99,   100,
     115,     0,     0,     0,     0,   117,   118,     0,     0,   119,
     120,   121,     0,     0,   122,     0,     0,   123,   112,   116,
     124,     0,     0,   113,    94,    95,   114,    97,     0,    98,
      99,   100,   115,     0,   117,   118,     0,     0,   119,   120,
     121,     0,     0,   122,     0,     0,   123,   112,     0,   161,
       0,   116,   113,    94,    95,   114,    97,     0,    98,    99,
     100,   115,     0,     0,     0,     0,   117,   118,     0,     0,
     119,   120,   121,     0,     0,   122,     0,   352,   123,   112,
     116,   124,     0,     0,   113,    94,    95,   114,    97,     0,
      98,    99,   100,   115,     0,   117,   118,     0,     0,   119,
     120,   121,     0,     0,   122,     0,     0,   123,   112,     0,
     124,     0,   116,   278,    94,    95,   114,    97,     0,    98,
      99,   100,   115,     0,     0,     0,     0,   117,   118,   182,
     183,   119,   120,   121,     0,   188,   122,     0,     0,   123,
       0,   279,   161,   195,   196,   197,   198,   199,   200,   201,
       0,   178,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   101,   121,     0,     0,   122,     0,     0,   123,     0,
     179,   280,   180,   181,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   178,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,     0,     0,     0,     0,     0,
     231,     0,     0,   179,     0,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,     0,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   179,     0,
     180,   181,   182,   183,   184,   185,   186,   187,   188,   189,
     190,   191,     0,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,     0,     0,     0,     0,     0,     0,   179,
     405,   180,   181,   182,   183,   184,   185,   186,   187,   188,
     189,   190,   191,     0,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,     0,     0,     0,     0,   179,   231,
     180,   181,   182,   183,   184,   185,   186,   187,   188,   189,
     190,   191,     0,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,     0,     0,     0,     0,   179,   400,   180,
     181,   182,   183,   184,   185,   186,   187,   188,   189,   190,
     191,     0,   192,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   423,   179,     0,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,     0,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   179,     0,
     180,   181,   182,   183,     0,     0,   186,   187,   188,   189,
     190,   191,     0,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   179,     0,   180,   181,   182,   183,     0,
       0,   186,   187,   188,     0,     0,     0,     0,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,  -263,     0,
    -263,  -263,   182,   183,     0,     0,   186,   187,   188,     0,
       0,     0,     0,  -263,   193,   194,   195,   196,   197,   198,
     199,   200,   201
};

static const yytype_int16 yycheck[] =
{
      40,    79,    79,    20,   309,   125,   120,   121,   268,     1,
      16,    17,    14,    17,     5,     6,    16,    17,    11,    10,
     233,    66,    15,    16,    17,    18,    19,    20,   217,    22,
      23,    24,    25,   117,   118,   119,    81,    17,    44,    19,
     124,   378,    44,   380,    89,     3,   124,   124,    24,   309,
      90,    44,    16,    17,    18,    19,    20,    46,    22,    23,
      24,    16,   140,   140,    64,   402,    59,    60,    74,   258,
      63,    64,    65,    77,    14,    68,    16,   161,    71,   124,
      44,    74,    74,    59,    64,    74,   149,   424,   151,    44,
     168,   168,   397,   171,   178,   179,   180,   181,   182,   183,
      64,     0,   186,   187,   188,   189,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   161,   330,   378,   380,
     380,    16,   200,   200,   429,    17,    18,    19,    20,     1,
      22,    23,    24,    27,    28,    13,    14,   397,    10,   217,
       0,   402,   402,   221,   221,    16,    17,    74,    19,     9,
      16,    78,    46,    70,   268,   233,   240,   241,    16,    25,
     205,    19,    19,   424,   424,     7,    14,    15,    70,   429,
       1,    59,    64,    44,    68,    69,    14,     8,    74,     1,
     258,    70,     4,    14,    70,    16,   306,     9,    10,     9,
      12,    16,    17,    70,    25,   309,   274,    73,    29,    21,
      31,    32,   280,   280,    49,    50,    55,    38,    39,    40,
      41,    42,    43,    44,    63,    64,    65,    66,    67,    68,
      69,    68,   262,    39,    40,   303,   303,    33,    34,    35,
      36,    37,    68,    69,    65,    68,    69,    68,    70,    70,
      71,    72,    71,    55,   289,    27,    28,   331,    71,    46,
      46,   268,   330,    65,    66,    67,    68,    69,    12,    16,
     344,    46,    73,    77,   378,    75,   380,    46,    72,    72,
     348,   348,    73,    19,    17,    14,    74,    46,    19,   363,
      71,     1,    76,   397,    74,   405,   406,    74,   402,   409,
      70,    11,    19,    74,   339,    15,    16,    17,    18,    19,
      20,    75,    22,    23,    24,    25,    76,    75,    16,    75,
     424,    75,     1,   391,   391,   429,   430,   395,   395,    77,
      73,    72,    11,   407,    44,    73,    15,    16,    17,    18,
      19,    20,    77,    22,    23,    24,    25,   377,    78,    59,
      60,    75,    73,    63,    64,    65,    76,    17,    68,    17,
      75,    71,    74,    73,    74,    44,    19,    77,    70,    78,
      26,    74,    16,    74,    17,     1,    70,    19,    70,    70,
      59,    60,     8,    70,    63,    64,    65,    72,    14,    68,
      16,    16,    71,    19,    73,    74,    75,    70,    70,    25,
      70,    70,    78,    29,    75,    31,    32,    70,    75,    30,
      78,    72,    38,    78,    71,    41,    42,    43,    44,     1,
      26,    17,    36,    78,    75,    89,     8,   150,    13,   208,
      52,   289,    14,   110,    16,   430,   158,   430,    92,    65,
     346,   328,    68,    25,    70,    71,    72,    29,   302,    31,
      32,   428,   410,   287,   425,    75,    38,   277,   274,    41,
      42,    43,    44,     1,    -1,    -1,    -1,    -1,    -1,    -1,
       8,    -1,    -1,    -1,    -1,    -1,    14,    -1,    16,    -1,
      -1,    -1,    -1,    65,    -1,    -1,    68,    25,    70,    71,
      72,    29,    -1,    31,    32,    -1,    -1,    -1,    -1,    -1,
      38,    -1,    -1,    41,    42,    43,    44,    11,    -1,    -1,
      14,    -1,    16,    17,    18,    19,    20,    -1,    22,    23,
      24,    25,    -1,    -1,    -1,    -1,    -1,    65,    -1,    -1,
      68,    -1,    70,    71,    -1,    -1,    11,    -1,    -1,    14,
      44,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    -1,    -1,    -1,    -1,    59,    60,    -1,    -1,    63,
      64,    65,    -1,    -1,    68,    -1,    -1,    71,    11,    44,
      74,    -1,    -1,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    -1,    59,    60,    -1,    -1,    63,    64,
      65,    -1,    -1,    68,    -1,    -1,    71,    11,    -1,    74,
      -1,    44,    16,    17,    18,    19,    20,    -1,    22,    23,
      24,    25,    -1,    -1,    -1,    -1,    59,    60,    -1,    -1,
      63,    64,    65,    -1,    -1,    68,    -1,    70,    71,    11,
      44,    74,    -1,    -1,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    -1,    59,    60,    -1,    -1,    63,
      64,    65,    -1,    -1,    68,    -1,    -1,    71,    11,    -1,
      74,    -1,    44,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    25,    -1,    -1,    -1,    -1,    59,    60,    49,
      50,    63,    64,    65,    -1,    55,    68,    -1,    -1,    71,
      -1,    44,    74,    63,    64,    65,    66,    67,    68,    69,
      -1,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    64,    65,    -1,    -1,    68,    -1,    -1,    71,    -1,
      45,    74,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    26,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    -1,    -1,    -1,    -1,    -1,
      75,    -1,    -1,    45,    -1,    47,    48,    49,    50,    51,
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
      68,    69,    70,    45,    -1,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    45,    -1,
      47,    48,    49,    50,    -1,    -1,    53,    54,    55,    56,
      57,    58,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    45,    -1,    47,    48,    49,    50,    -1,
      -1,    53,    54,    55,    -1,    -1,    -1,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    45,    -1,
      47,    48,    49,    50,    -1,    -1,    53,    54,    55,    -1,
      -1,    -1,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    80,    81,     0,     3,    86,    16,    87,    70,     7,
      82,    88,    19,    89,    70,     4,     9,    12,    21,    83,
     105,   106,   117,   126,   127,     5,     6,    10,    90,    91,
      93,    95,   128,   107,   108,   109,    59,    84,    14,   118,
     213,    70,    70,     1,    10,   131,   126,    94,    92,    96,
      70,    74,    73,    16,    17,    19,    44,   112,    84,    85,
      68,   214,   112,   132,    70,    71,    71,    14,    16,    97,
      16,    19,   129,   130,   108,    46,   126,    17,    77,    46,
     144,   105,   115,   116,    16,   100,   101,   102,    98,    99,
     213,    46,    73,    75,    17,    18,    19,    20,    22,    23,
      24,    64,   111,   215,   216,   217,   218,   219,   220,   133,
     134,    77,    11,    16,    19,    25,    44,    59,    60,    63,
      64,    65,    68,    71,    74,   113,   145,   146,   151,   152,
     153,   154,   156,   157,   161,   162,   199,   202,   204,   210,
     212,   220,    13,   213,    16,    25,   114,    46,   104,    72,
      73,    72,    98,   112,    19,   130,    17,   110,   116,    14,
      74,    74,   151,   157,   157,   157,    16,    44,    74,   113,
     113,   203,   205,   145,   157,   213,   144,   155,    26,    45,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    19,    74,   145,    74,    16,    17,    64,   103,
      97,   101,    97,    70,    71,   135,    74,   200,   157,   145,
       1,    15,   122,   123,   145,   211,    19,   206,   207,   208,
      75,    75,    75,    76,   157,   157,   157,   157,   157,   157,
     159,   158,   157,   157,   157,   157,   157,   157,   157,   157,
     157,   157,   157,   157,   157,   157,   145,    16,   201,    15,
     120,   121,   124,   125,   213,   103,    49,    50,   136,    75,
     122,    75,   145,    77,    73,    78,    72,    73,    16,    44,
      74,   151,   156,   147,   157,   157,    77,   122,    75,    73,
     112,    76,    17,    17,     1,     8,    16,    29,    31,    32,
      38,    41,    42,    43,    70,    71,   113,   118,   135,   137,
     138,   140,   142,   150,   163,   164,   165,   171,   172,   173,
     175,   187,   192,   197,   199,    75,   198,   211,   209,   208,
      78,    26,   148,   198,    19,   119,   125,    70,     1,    74,
     178,   184,   186,    78,    74,   160,   188,    16,    74,    17,
     166,   166,    70,   145,    27,    28,   141,   144,   149,    70,
     118,   197,    70,    68,    69,    70,    70,    72,   191,    70,
      16,   161,   156,   157,    44,   182,   185,   213,   176,   157,
     193,   160,   145,    70,    70,    70,    33,    34,    35,    36,
      37,   143,   157,    16,   179,    78,   112,    71,   137,   190,
      75,   190,   189,    75,   145,    77,   139,    70,   145,   183,
     197,   194,   190,   174,   144,   144,   157,    75,   144,   191,
      30,   195,    71,    70,   196,    39,    40,   167,   168,   169,
     180,   190,    17,    19,   170,   218,    78,    72,   167,   197,
     113,   140,   150,   177,    26,    78,   181,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    79,    81,    82,    83,    80,    84,    84,    85,    85,
      86,    86,    87,    87,    88,    89,    89,    89,    89,    89,
      90,    90,    90,    92,    91,    94,    93,    96,    95,    97,
      97,    98,    98,    99,   100,   100,   101,   101,   102,   103,
     103,   104,   104,   104,   104,   104,   105,   105,   106,   107,
     107,   109,   110,   108,   111,   111,   112,   112,   112,   112,
     113,   113,   114,   114,   115,   115,   116,   117,   118,   118,
     119,   119,   120,   120,   121,   121,   122,   122,   123,   123,
     123,   124,   124,   125,   125,   126,   126,   128,   127,   129,
     129,   129,   130,   130,   130,   132,   131,   131,   134,   133,
     135,   136,   136,   137,   137,   137,   137,   137,   137,   137,
     137,   137,   137,   137,   137,   137,   137,   137,   137,   138,
     139,   138,   138,   138,   141,   140,   142,   143,   143,   143,
     143,   143,   144,   145,   145,   145,   146,   147,   146,   148,
     148,   149,   149,   150,   151,   151,   151,   152,   153,   153,
     153,   153,   153,   153,   155,   154,   156,   156,   157,   157,
     157,   157,   157,   157,   157,   157,   157,   157,   157,   157,
     157,   157,   157,   157,   157,   158,   157,   159,   157,   157,
     157,   157,   157,   157,   157,   157,   157,   160,   160,   161,
     161,   161,   161,   162,   162,   163,   164,   165,   165,   166,
     166,   167,   167,   168,   169,   169,   170,   170,   170,   171,
     172,   174,   173,   176,   175,   177,   177,   179,   180,   181,
     178,   182,   183,   182,   184,   184,   184,   185,   185,   186,
     188,   189,   187,   190,   190,   191,   193,   194,   192,   195,
     196,   195,   197,   197,   198,   200,   199,   201,   199,   199,
     199,   203,   202,   205,   204,   206,   206,   207,   207,   209,
     208,   210,   210,   211,   211,   212,   213,   213,   214,   214,
     215,   215,   216,   217,   218,   218,   219,   220,   220,   220,
     220,   220
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,     8,     0,     2,     0,     3,
       0,     3,     0,     2,     3,     0,     4,     3,     3,     4,
       1,     1,     1,     0,     6,     0,     6,     0,     3,     1,
       1,     1,     2,     3,     0,     1,     1,     3,     2,     1,
       1,     0,     2,     3,     4,     4,     0,     1,     2,     1,
       3,     0,     0,     5,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     6,     2,     3,     2,
       0,     1,     0,     1,     1,     3,     0,     1,     1,     3,
       1,     1,     2,     2,     1,     0,     2,     0,     5,     3,
       1,     1,     0,     1,     3,     0,     3,     1,     0,     3,
       4,     0,     3,     1,     2,     2,     1,     1,     1,     1,
       1,     1,     1,     2,     1,     2,     1,     1,     2,     2,
       0,     5,     5,     1,     0,     4,     1,     1,     1,     1,
       1,     1,     2,     1,     1,     1,     0,     0,     5,     0,
       2,     1,     1,     2,     1,     1,     1,     4,     2,     2,
       2,     2,     2,     4,     0,     6,     1,     3,     1,     3,
       1,     4,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     0,     4,     0,     4,     3,
       3,     3,     3,     3,     3,     3,     2,     3,     2,     1,
       1,     1,     1,     1,     2,     3,     3,     2,     3,     0,
       1,     0,     2,     2,     3,     2,     1,     1,     3,     2,
       2,     0,     8,     0,     4,     1,     1,     0,     0,     0,
      10,     0,     0,     4,     1,     1,     1,     2,     1,     5,
       0,     0,     5,     1,     3,     1,     0,     0,     6,     0,
       0,     3,     0,     2,     1,     0,     5,     0,     5,     1,
       1,     0,     4,     0,     4,     0,     1,     1,     3,     0,
       4,     2,     1,     1,     2,     3,     1,     2,     2,     3,
       1,     1,     1,     1,     1,     2,     1,     1,     1,     1,
       1,     1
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

  case 10: /* namespace: %empty  */
#line 493 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT);
			}
#line 2445 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 496 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2454 "parser.c"
    break;

  case 14: /* require: T_REQUIRE T_STRING ';'  */
#line 504 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2463 "parser.c"
    break;

  case 23: /* $@4: %empty  */
#line 519 "Parser.y"
                            { parser_startTypeDescriptor(0); }
#line 2469 "parser.c"
    break;

  case 25: /* $@5: %empty  */
#line 521 "Parser.y"
                        { parser_startTypeDescriptor(1); }
#line 2475 "parser.c"
    break;

  case 27: /* $@6: %empty  */
#line 523 "Parser.y"
                                 { parser_startTypeDescriptor(0); }
#line 2481 "parser.c"
    break;

  case 29: /* typedef_identifier: T_IDENT  */
#line 525 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2489 "parser.c"
    break;

  case 30: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 529 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2497 "parser.c"
    break;

  case 33: /* struct_element: type_name variable_identifier ';'  */
#line 536 "Parser.y"
                                                  {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num);
			}
#line 2505 "parser.c"
    break;

  case 38: /* enum_value: T_IDENT opt_enum_assignment  */
#line 546 "Parser.y"
                                            {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num);
			}
#line 2513 "parser.c"
    break;

  case 39: /* opt_enum_value: T_NUM  */
#line 550 "Parser.y"
                      {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2521 "parser.c"
    break;

  case 40: /* opt_enum_value: T_IDENT  */
#line 553 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2530 "parser.c"
    break;

  case 41: /* opt_enum_assignment: %empty  */
#line 558 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2538 "parser.c"
    break;

  case 42: /* opt_enum_assignment: T_ASSIGN opt_enum_value  */
#line 561 "Parser.y"
                                                  {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2546 "parser.c"
    break;

  case 43: /* opt_enum_assignment: T_ASSIGN '-' opt_enum_value  */
#line 564 "Parser.y"
                                                      {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2554 "parser.c"
    break;

  case 44: /* opt_enum_assignment: T_ASSIGN opt_enum_value T_SHIFT_LEFT T_NUM  */
#line 567 "Parser.y"
                                                                     {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2562 "parser.c"
    break;

  case 45: /* opt_enum_assignment: T_ASSIGN opt_enum_value T_SHIFT_RIGHT T_NUM  */
#line 570 "Parser.y"
                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2570 "parser.c"
    break;

  case 46: /* scope: %empty  */
#line 574 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2576 "parser.c"
    break;

  case 47: /* scope: T_STATIC  */
#line 575 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2582 "parser.c"
    break;

  case 51: /* $@7: %empty  */
#line 585 "Parser.y"
                { _bDefiningConst = 1; }
#line 2588 "parser.c"
    break;

  case 52: /* $@8: %empty  */
#line 585 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2594 "parser.c"
    break;

  case 53: /* constdef: $@7 variable_identifier T_ASSIGN constant_literal $@8  */
#line 586 "Parser.y"
                        {
				BOOL bString = (yyvsp[-1].payload.v.type == PKS_VT_STRING);
				sym_createSymbol(_currentIdentifierContext, yyvsp[-3].ident.s,
					S_CONSTANT, yyvsp[-1].payload.v.type, yyvsp[-1].payload.v.data, 0);
				freeident(&yyvsp[-3].ident);
				if (bString) {
					freeitem(&yyvsp[-1].payload.v.data.string);
				}
			}
#line 2608 "parser.c"
    break;

  case 54: /* constant_literal: simple_literal  */
#line 597 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2616 "parser.c"
    break;

  case 55: /* constant_literal: T_STRING  */
#line 600 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2625 "parser.c"
    break;

  case 56: /* variable_identifier: T_IDENT  */
#line 606 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2635 "parser.c"
    break;

  case 57: /* variable_identifier: T_VARIABLE  */
#line 611 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2646 "parser.c"
    break;

  case 58: /* variable_identifier: T_NUM  */
#line 617 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2657 "parser.c"
    break;

  case 59: /* variable_identifier: T_STRING  */
#line 623 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2666 "parser.c"
    break;

  case 60: /* variable_reference: T_VARIABLE  */
#line 629 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2674 "parser.c"
    break;

  case 61: /* variable_reference: T_IDENT  */
#line 632 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2685 "parser.c"
    break;

  case 62: /* macro_declaration: T_IDENT  */
#line 641 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2693 "parser.c"
    break;

  case 63: /* macro_declaration: T_FUNC  */
#line 644 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2703 "parser.c"
    break;

  case 64: /* macro_type: scope T_VOID  */
#line 650 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2716 "parser.c"
    break;

  case 65: /* macro_type: scope type_name  */
#line 659 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2729 "parser.c"
    break;

  case 66: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 669 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2739 "parser.c"
    break;

  case 68: /* var_decl: type_name variable_identifier assignment_expression  */
#line 677 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2751 "parser.c"
    break;

  case 69: /* var_decl: type_name variable_identifier  */
#line 683 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2761 "parser.c"
    break;

  case 71: /* optional_description: T_STRING  */
#line 691 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2770 "parser.c"
    break;

  case 80: /* non_empty_parameters: error  */
#line 709 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2778 "parser.c"
    break;

  case 81: /* type_name_optional: type_name  */
#line 713 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2787 "parser.c"
    break;

  case 82: /* type_name_optional: type_name '?'  */
#line 717 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2796 "parser.c"
    break;

  case 83: /* argument_declaration: type_name_optional variable_identifier  */
#line 722 "Parser.y"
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
#line 2811 "parser.c"
    break;

  case 84: /* argument_declaration: T_ELLIPSIS  */
#line 731 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 2821 "parser.c"
    break;

  case 87: /* $@9: %empty  */
#line 740 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2830 "parser.c"
    break;

  case 89: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 745 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2838 "parser.c"
    break;

  case 90: /* annotation_value: T_IDENT  */
#line 747 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2846 "parser.c"
    break;

  case 91: /* annotation_value: T_STRING  */
#line 749 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2854 "parser.c"
    break;

  case 95: /* $@10: %empty  */
#line 758 "Parser.y"
                                         {
					init_native();
				}
#line 2862 "parser.c"
    break;

  case 96: /* native_function_definition: T_NATIVE $@10 macrostart  */
#line 760 "Parser.y"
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
#line 2895 "parser.c"
    break;

  case 97: /* native_function_definition: error  */
#line 787 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 2904 "parser.c"
    break;

  case 98: /* $@11: %empty  */
#line 792 "Parser.y"
                  { init_macroDefinition(); }
#line 2910 "parser.c"
    break;

  case 99: /* macro_definition: $@11 macrostart block  */
#line 793 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 2918 "parser.c"
    break;

  case 104: /* statement: call_expression ';'  */
#line 803 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2924 "parser.c"
    break;

  case 105: /* statement: assignment ';'  */
#line 804 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2930 "parser.c"
    break;

  case 106: /* statement: if_expression  */
#line 805 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2936 "parser.c"
    break;

  case 107: /* statement: while  */
#line 806 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2942 "parser.c"
    break;

  case 108: /* statement: for_loop_expression  */
#line 807 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2948 "parser.c"
    break;

  case 109: /* statement: switch_expression  */
#line 808 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2954 "parser.c"
    break;

  case 114: /* statement: block  */
#line 813 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2960 "parser.c"
    break;

  case 115: /* statement: increment_expression ';'  */
#line 814 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2966 "parser.c"
    break;

  case 118: /* statement: error ';'  */
#line 817 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 2975 "parser.c"
    break;

  case 119: /* assignment: variable_reference assignment_expression  */
#line 822 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 2986 "parser.c"
    break;

  case 120: /* $@12: %empty  */
#line 829 "Parser.y"
                                                      {
				parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 2994 "parser.c"
    break;

  case 121: /* assignment: assignment_target '.' T_IDENT $@12 assignment_expression  */
#line 831 "Parser.y"
                                                {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3002 "parser.c"
    break;

  case 122: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 835 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3010 "parser.c"
    break;

  case 124: /* @13: %empty  */
#line 841 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3019 "parser.c"
    break;

  case 125: /* shorthand_assignment: variable_reference @13 shorthand_assignment_operator expression  */
#line 844 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3028 "parser.c"
    break;

  case 126: /* assignment_target: variable_reference  */
#line 849 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3037 "parser.c"
    break;

  case 127: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 855 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3043 "parser.c"
    break;

  case 128: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 856 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3049 "parser.c"
    break;

  case 129: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 857 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3055 "parser.c"
    break;

  case 130: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 858 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3061 "parser.c"
    break;

  case 131: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 859 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3067 "parser.c"
    break;

  case 132: /* assignment_expression: T_ASSIGN expression  */
#line 861 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3076 "parser.c"
    break;

  case 133: /* expression: binary_expression  */
#line 866 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3085 "parser.c"
    break;

  case 134: /* expression: range_expression  */
#line 870 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3094 "parser.c"
    break;

  case 135: /* expression: ternary_expression  */
#line 874 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3103 "parser.c"
    break;

  case 137: /* $@14: %empty  */
#line 880 "Parser.y"
                                                                       { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3109 "parser.c"
    break;

  case 140: /* range_increment: T_DOTDOT binary_expression  */
#line 883 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3115 "parser.c"
    break;

  case 141: /* minusminus_plusplus: T_MINUSMINUS  */
#line 886 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3121 "parser.c"
    break;

  case 142: /* minusminus_plusplus: T_PLUSPLUS  */
#line 887 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3127 "parser.c"
    break;

  case 143: /* increment_expression: variable_reference minusminus_plusplus  */
#line 890 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3136 "parser.c"
    break;

  case 144: /* simple_term: value  */
#line 895 "Parser.y"
                   { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3145 "parser.c"
    break;

  case 145: /* simple_term: call_expression  */
#line 899 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3153 "parser.c"
    break;

  case 146: /* simple_term: constructor_expression  */
#line 902 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3161 "parser.c"
    break;

  case 147: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 906 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 3170 "parser.c"
    break;

  case 148: /* unary_expression: '!' binary_expression  */
#line 911 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3178 "parser.c"
    break;

  case 149: /* unary_expression: type_cast expression  */
#line 914 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3187 "parser.c"
    break;

  case 150: /* unary_expression: '~' binary_expression  */
#line 918 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3193 "parser.c"
    break;

  case 151: /* unary_expression: '+' binary_expression  */
#line 919 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3199 "parser.c"
    break;

  case 152: /* unary_expression: '-' variable_reference  */
#line 920 "Parser.y"
                                                 { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3208 "parser.c"
    break;

  case 153: /* unary_expression: '-' '(' expression ')'  */
#line 924 "Parser.y"
                                                 { 
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=-1}); YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3217 "parser.c"
    break;

  case 154: /* $@15: %empty  */
#line 929 "Parser.y"
                                   {
					if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
						yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
							types_nameFor(yyvsp[0].ident.type));
					}
				}
#line 3228 "parser.c"
    break;

  case 155: /* ternary_expression: sub_expression $@15 '?' sub_expression ':' sub_expression  */
#line 934 "Parser.y"
                                                                        {
					yyval.ident.type = yyvsp[-3].ident.type;
				}
#line 3236 "parser.c"
    break;

  case 156: /* sub_expression: simple_term  */
#line 938 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3245 "parser.c"
    break;

  case 157: /* sub_expression: '(' expression ')'  */
#line 942 "Parser.y"
                                             {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3254 "parser.c"
    break;

  case 158: /* binary_expression: simple_term  */
#line 948 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3260 "parser.c"
    break;

  case 159: /* binary_expression: binary_expression '.' T_IDENT  */
#line 950 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3269 "parser.c"
    break;

  case 160: /* binary_expression: unary_expression  */
#line 954 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3277 "parser.c"
    break;

  case 161: /* binary_expression: binary_expression '[' expression ']'  */
#line 957 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3287 "parser.c"
    break;

  case 162: /* binary_expression: binary_expression '~' binary_expression  */
#line 962 "Parser.y"
                                                                    { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); }
#line 3293 "parser.c"
    break;

  case 163: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 963 "Parser.y"
                                                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); }
#line 3299 "parser.c"
    break;

  case 164: /* binary_expression: binary_expression '&' binary_expression  */
#line 964 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); }
#line 3305 "parser.c"
    break;

  case 165: /* binary_expression: binary_expression '|' binary_expression  */
#line 965 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); }
#line 3311 "parser.c"
    break;

  case 166: /* binary_expression: binary_expression '+' binary_expression  */
#line 966 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3317 "parser.c"
    break;

  case 167: /* binary_expression: binary_expression '^' binary_expression  */
#line 967 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); }
#line 3323 "parser.c"
    break;

  case 168: /* binary_expression: binary_expression '-' binary_expression  */
#line 968 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); }
#line 3329 "parser.c"
    break;

  case 169: /* binary_expression: binary_expression '*' binary_expression  */
#line 969 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3338 "parser.c"
    break;

  case 170: /* binary_expression: binary_expression '/' binary_expression  */
#line 973 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3344 "parser.c"
    break;

  case 171: /* binary_expression: binary_expression '%' binary_expression  */
#line 974 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3350 "parser.c"
    break;

  case 172: /* binary_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 975 "Parser.y"
                                                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3356 "parser.c"
    break;

  case 173: /* binary_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 976 "Parser.y"
                                                                            { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3362 "parser.c"
    break;

  case 174: /* binary_expression: binary_expression T_POWER_TO binary_expression  */
#line 977 "Parser.y"
                                                                         { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3368 "parser.c"
    break;

  case 175: /* @16: %empty  */
#line 978 "Parser.y"
                                                  {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3377 "parser.c"
    break;

  case 176: /* binary_expression: binary_expression T_AND @16 binary_expression  */
#line 981 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3386 "parser.c"
    break;

  case 177: /* @17: %empty  */
#line 985 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3395 "parser.c"
    break;

  case 178: /* binary_expression: binary_expression T_OR @17 binary_expression  */
#line 988 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3404 "parser.c"
    break;

  case 179: /* binary_expression: binary_expression '<' binary_expression  */
#line 992 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3410 "parser.c"
    break;

  case 180: /* binary_expression: binary_expression '>' binary_expression  */
#line 993 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3416 "parser.c"
    break;

  case 181: /* binary_expression: binary_expression T_LE binary_expression  */
#line 994 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3422 "parser.c"
    break;

  case 182: /* binary_expression: binary_expression T_GE binary_expression  */
#line 995 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3428 "parser.c"
    break;

  case 183: /* binary_expression: binary_expression T_EQ binary_expression  */
#line 996 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3434 "parser.c"
    break;

  case 184: /* binary_expression: binary_expression T_NE binary_expression  */
#line 997 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3440 "parser.c"
    break;

  case 185: /* binary_expression: '(' binary_expression ')'  */
#line 998 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3446 "parser.c"
    break;

  case 186: /* binary_expression: variable_reference assignment_expression  */
#line 999 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3455 "parser.c"
    break;

  case 188: /* condition: '(' binary_expression  */
#line 1007 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3463 "parser.c"
    break;

  case 189: /* value: T_VARIABLE  */
#line 1011 "Parser.y"
                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3472 "parser.c"
    break;

  case 190: /* value: string  */
#line 1015 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3482 "parser.c"
    break;

  case 191: /* value: simple_literal  */
#line 1020 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3488 "parser.c"
    break;

  case 192: /* value: T_IDENT  */
#line 1021 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3499 "parser.c"
    break;

  case 193: /* string: T_STRING  */
#line 1028 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3505 "parser.c"
    break;

  case 194: /* string: string T_STRING  */
#line 1029 "Parser.y"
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
#line 3520 "parser.c"
    break;

  case 195: /* break: T_BREAK opt_num ';'  */
#line 1041 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3526 "parser.c"
    break;

  case 196: /* continue: T_CONTINUE opt_num ';'  */
#line 1043 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3536 "parser.c"
    break;

  case 197: /* return_expression: T_RETURN ';'  */
#line 1050 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3544 "parser.c"
    break;

  case 198: /* return_expression: T_RETURN expression ';'  */
#line 1053 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3552 "parser.c"
    break;

  case 199: /* opt_num: %empty  */
#line 1057 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3558 "parser.c"
    break;

  case 200: /* opt_num: T_NUM  */
#line 1058 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3564 "parser.c"
    break;

  case 205: /* case_selector: T_DEFAULT ':'  */
#line 1067 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3572 "parser.c"
    break;

  case 206: /* case_condition: integer_literal  */
#line 1072 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3580 "parser.c"
    break;

  case 207: /* case_condition: T_STRING  */
#line 1075 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3588 "parser.c"
    break;

  case 208: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1078 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3596 "parser.c"
    break;

  case 209: /* label: T_IDENT ':'  */
#line 1082 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3605 "parser.c"
    break;

  case 210: /* goto_expression: T_GOTO T_IDENT  */
#line 1088 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3614 "parser.c"
    break;

  case 211: /* $@18: %empty  */
#line 1095 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3624 "parser.c"
    break;

  case 212: /* switch_expression: T_SWITCH '(' expression ')' $@18 '{' case_clauses '}'  */
#line 1101 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3637 "parser.c"
    break;

  case 213: /* $@19: %empty  */
#line 1111 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3646 "parser.c"
    break;

  case 214: /* for_loop_expression: T_FOR for_clause $@19 local_block  */
#line 1114 "Parser.y"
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
#line 3663 "parser.c"
    break;

  case 217: /* $@20: %empty  */
#line 1130 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3671 "parser.c"
    break;

  case 218: /* $@21: %empty  */
#line 1132 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3679 "parser.c"
    break;

  case 219: /* $@22: %empty  */
#line 1134 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3688 "parser.c"
    break;

  case 220: /* for_to_clause: '(' opt_for_initializer $@20 ';' binary_expression ';' $@21 for_increment $@22 ')'  */
#line 1137 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3696 "parser.c"
    break;

  case 222: /* $@23: %empty  */
#line 1142 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3704 "parser.c"
    break;

  case 223: /* opt_for_initializer: type_name variable_identifier $@23 assignment_expression  */
#line 1144 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3712 "parser.c"
    break;

  case 224: /* for_clause: for_to_clause  */
#line 1148 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3720 "parser.c"
    break;

  case 225: /* for_clause: in_clause  */
#line 1151 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3728 "parser.c"
    break;

  case 226: /* for_clause: error  */
#line 1154 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3739 "parser.c"
    break;

  case 227: /* in_clause_begin: type_name variable_identifier  */
#line 1161 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3752 "parser.c"
    break;

  case 228: /* in_clause_begin: T_VARIABLE  */
#line 1170 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3766 "parser.c"
    break;

  case 229: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1180 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3779 "parser.c"
    break;

  case 230: /* $@24: %empty  */
#line 1189 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3787 "parser.c"
    break;

  case 231: /* $@25: %empty  */
#line 1191 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3796 "parser.c"
    break;

  case 232: /* while: T_WHILE $@24 condition $@25 local_block  */
#line 1194 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3808 "parser.c"
    break;

  case 236: /* $@26: %empty  */
#line 1210 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 3817 "parser.c"
    break;

  case 237: /* $@27: %empty  */
#line 1213 "Parser.y"
                                      {
				_iflevel--;
			}
#line 3825 "parser.c"
    break;

  case 238: /* if_expression: T_IF condition $@26 local_block $@27 else_clause  */
#line 1215 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3834 "parser.c"
    break;

  case 239: /* else_clause: %empty  */
#line 1220 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3843 "parser.c"
    break;

  case 240: /* $@28: %empty  */
#line 1224 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3853 "parser.c"
    break;

  case 245: /* @29: %empty  */
#line 1236 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 3865 "parser.c"
    break;

  case 246: /* call_expression: T_FUNC '(' @29 parameter_list closing_paren  */
#line 1242 "Parser.y"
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
#line 3880 "parser.c"
    break;

  case 247: /* @30: %empty  */
#line 1252 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 3891 "parser.c"
    break;

  case 248: /* call_expression: function_id_or_pointer '(' @30 parameter_list closing_paren  */
#line 1257 "Parser.y"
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
#line 3907 "parser.c"
    break;

  case 249: /* call_expression: array_constructor  */
#line 1268 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3915 "parser.c"
    break;

  case 250: /* call_expression: map_constructor  */
#line 1271 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 3923 "parser.c"
    break;

  case 251: /* @31: %empty  */
#line 1275 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 3933 "parser.c"
    break;

  case 252: /* array_constructor: '[' @31 parameter_list ']'  */
#line 1279 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 3943 "parser.c"
    break;

  case 253: /* @32: %empty  */
#line 1285 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 3953 "parser.c"
    break;

  case 254: /* map_constructor: '{' @32 optional_map_associates '}'  */
#line 1289 "Parser.y"
                                      {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 3963 "parser.c"
    break;

  case 259: /* @33: %empty  */
#line 1305 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 3974 "parser.c"
    break;

  case 261: /* function_id_or_pointer: '*' variable_reference  */
#line 1313 "Parser.y"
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
#line 3989 "parser.c"
    break;

  case 262: /* function_id_or_pointer: T_IDENT  */
#line 1324 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 3999 "parser.c"
    break;

  case 263: /* parameter: expression  */
#line 1330 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4005 "parser.c"
    break;

  case 264: /* parameter: T_ELLIPSIS expression  */
#line 1331 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4014 "parser.c"
    break;

  case 265: /* type_cast: '(' type_name ')'  */
#line 1336 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 4023 "parser.c"
    break;

  case 266: /* type_name: T_TYPE_IDENTIFIER  */
#line 1341 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4032 "parser.c"
    break;

  case 267: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1345 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4041 "parser.c"
    break;

  case 269: /* array_size: '[' T_NUM ']'  */
#line 1351 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4049 "parser.c"
    break;

  case 270: /* boolean_literal: T_TRUE  */
#line 1355 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4058 "parser.c"
    break;

  case 271: /* boolean_literal: T_FALSE  */
#line 1358 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4067 "parser.c"
    break;

  case 272: /* null_literal: T_NULL  */
#line 1363 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4076 "parser.c"
    break;

  case 273: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1368 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4085 "parser.c"
    break;

  case 274: /* integer_literal: T_NUM  */
#line 1373 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4094 "parser.c"
    break;

  case 275: /* integer_literal: '-' T_NUM  */
#line 1377 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = -yyvsp[0].payload.num;
		}
#line 4103 "parser.c"
    break;

  case 276: /* character_literal: T_CHARACTER  */
#line 1383 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4113 "parser.c"
    break;

  case 277: /* simple_literal: integer_literal  */
#line 1389 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4126 "parser.c"
    break;

  case 278: /* simple_literal: float_literal  */
#line 1397 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4139 "parser.c"
    break;

  case 279: /* simple_literal: character_literal  */
#line 1405 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4152 "parser.c"
    break;

  case 280: /* simple_literal: null_literal  */
#line 1413 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4165 "parser.c"
    break;

  case 281: /* simple_literal: boolean_literal  */
#line 1421 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4178 "parser.c"
    break;


#line 4182 "parser.c"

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

#line 1429 "Parser.y"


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

