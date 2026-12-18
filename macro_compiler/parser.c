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
	_currentTypeDescriptor->ptd_name = pszTypename;
	BOOL bUnionType = _currentTypeDescriptor->ptd_isUnionType;
	types_register(-1, _currentTypeDescriptor);
	int nParams = 4;
	YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=pszTypename});
	YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=(char*)_currentTypeDescriptor->ptd_documentation});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_currentTypeDescriptor->ptd_isEnumType});
	YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_currentTypeDescriptor->ptd_numberOfProperties});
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


#line 536 "parser.c"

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
  YYSYMBOL_union_type_definition = 98,     /* union_type_definition  */
  YYSYMBOL_99_7 = 99,                      /* $@7  */
  YYSYMBOL_union_types = 100,              /* union_types  */
  YYSYMBOL_struct_element_definitions = 101, /* struct_element_definitions  */
  YYSYMBOL_struct_element = 102,           /* struct_element  */
  YYSYMBOL_enum_value_definitions = 103,   /* enum_value_definitions  */
  YYSYMBOL_enum_values = 104,              /* enum_values  */
  YYSYMBOL_enum_value = 105,               /* enum_value  */
  YYSYMBOL_constant_integer_expression = 106, /* constant_integer_expression  */
  YYSYMBOL_opt_enum_assignment = 107,      /* opt_enum_assignment  */
  YYSYMBOL_scope = 108,                    /* scope  */
  YYSYMBOL_constants = 109,                /* constants  */
  YYSYMBOL_constant_list = 110,            /* constant_list  */
  YYSYMBOL_constdef = 111,                 /* constdef  */
  YYSYMBOL_112_8 = 112,                    /* $@8  */
  YYSYMBOL_113_9 = 113,                    /* $@9  */
  YYSYMBOL_constant_literal = 114,         /* constant_literal  */
  YYSYMBOL_variable_identifier = 115,      /* variable_identifier  */
  YYSYMBOL_variable_reference = 116,       /* variable_reference  */
  YYSYMBOL_macro_declaration = 117,        /* macro_declaration  */
  YYSYMBOL_macro_type = 118,               /* macro_type  */
  YYSYMBOL_macrostart = 119,               /* macrostart  */
  YYSYMBOL_global_var = 120,               /* global_var  */
  YYSYMBOL_var_decl = 121,                 /* var_decl  */
  YYSYMBOL_optional_description = 122,     /* optional_description  */
  YYSYMBOL_argument_list = 123,            /* argument_list  */
  YYSYMBOL_non_empty_arguments = 124,      /* non_empty_arguments  */
  YYSYMBOL_parameter_list = 125,           /* parameter_list  */
  YYSYMBOL_non_empty_parameters = 126,     /* non_empty_parameters  */
  YYSYMBOL_type_name_optional = 127,       /* type_name_optional  */
  YYSYMBOL_argument_declaration = 128,     /* argument_declaration  */
  YYSYMBOL_annotations = 129,              /* annotations  */
  YYSYMBOL_annotation = 130,               /* annotation  */
  YYSYMBOL_131_10 = 131,                   /* $@10  */
  YYSYMBOL_annotation_value = 132,         /* annotation_value  */
  YYSYMBOL_annotation_values = 133,        /* annotation_values  */
  YYSYMBOL_native_function_definition = 134, /* native_function_definition  */
  YYSYMBOL_135_11 = 135,                   /* $@11  */
  YYSYMBOL_macro_definition = 136,         /* macro_definition  */
  YYSYMBOL_137_12 = 137,                   /* $@12  */
  YYSYMBOL_var_decls = 138,                /* var_decls  */
  YYSYMBOL_statement = 139,                /* statement  */
  YYSYMBOL_assignment = 140,               /* assignment  */
  YYSYMBOL_141_13 = 141,                   /* $@13  */
  YYSYMBOL_shorthand_assignment = 142,     /* shorthand_assignment  */
  YYSYMBOL_143_14 = 143,                   /* @14  */
  YYSYMBOL_assignment_target = 144,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 145, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 146,    /* assignment_expression  */
  YYSYMBOL_expression = 147,               /* expression  */
  YYSYMBOL_range_expression = 148,         /* range_expression  */
  YYSYMBOL_149_15 = 149,                   /* $@15  */
  YYSYMBOL_range_increment = 150,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 151,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 152,     /* increment_expression  */
  YYSYMBOL_simple_term = 153,              /* simple_term  */
  YYSYMBOL_constructor_expression = 154,   /* constructor_expression  */
  YYSYMBOL_type_cast = 155,                /* type_cast  */
  YYSYMBOL_unary_expression = 156,         /* unary_expression  */
  YYSYMBOL_sub_expression = 157,           /* sub_expression  */
  YYSYMBOL_postfix_expression = 158,       /* postfix_expression  */
  YYSYMBOL_binary_expression = 159,        /* binary_expression  */
  YYSYMBOL_logical_expression = 160,       /* logical_expression  */
  YYSYMBOL_161_16 = 161,                   /* @16  */
  YYSYMBOL_162_17 = 162,                   /* @17  */
  YYSYMBOL_bit_expression = 163,           /* bit_expression  */
  YYSYMBOL_relational_expression = 164,    /* relational_expression  */
  YYSYMBOL_equality_expression = 165,      /* equality_expression  */
  YYSYMBOL_shift_expression = 166,         /* shift_expression  */
  YYSYMBOL_additive_expression = 167,      /* additive_expression  */
  YYSYMBOL_multiplicative_expression = 168, /* multiplicative_expression  */
  YYSYMBOL_condition = 169,                /* condition  */
  YYSYMBOL_primary_expression = 170,       /* primary_expression  */
  YYSYMBOL_string = 171,                   /* string  */
  YYSYMBOL_break = 172,                    /* break  */
  YYSYMBOL_continue = 173,                 /* continue  */
  YYSYMBOL_return_expression = 174,        /* return_expression  */
  YYSYMBOL_opt_num = 175,                  /* opt_num  */
  YYSYMBOL_case_clauses = 176,             /* case_clauses  */
  YYSYMBOL_case_clause = 177,              /* case_clause  */
  YYSYMBOL_case_selector = 178,            /* case_selector  */
  YYSYMBOL_case_condition = 179,           /* case_condition  */
  YYSYMBOL_label = 180,                    /* label  */
  YYSYMBOL_goto_expression = 181,          /* goto_expression  */
  YYSYMBOL_switch_expression = 182,        /* switch_expression  */
  YYSYMBOL_183_18 = 183,                   /* $@18  */
  YYSYMBOL_for_loop_expression = 184,      /* for_loop_expression  */
  YYSYMBOL_185_19 = 185,                   /* $@19  */
  YYSYMBOL_for_increment = 186,            /* for_increment  */
  YYSYMBOL_for_to_clause = 187,            /* for_to_clause  */
  YYSYMBOL_188_20 = 188,                   /* $@20  */
  YYSYMBOL_189_21 = 189,                   /* $@21  */
  YYSYMBOL_190_22 = 190,                   /* $@22  */
  YYSYMBOL_opt_for_initializer = 191,      /* opt_for_initializer  */
  YYSYMBOL_192_23 = 192,                   /* $@23  */
  YYSYMBOL_for_clause = 193,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 194,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 195,                /* in_clause  */
  YYSYMBOL_while_expression = 196,         /* while_expression  */
  YYSYMBOL_197_24 = 197,                   /* $@24  */
  YYSYMBOL_198_25 = 198,                   /* $@25  */
  YYSYMBOL_local_block = 199,              /* local_block  */
  YYSYMBOL_block = 200,                    /* block  */
  YYSYMBOL_if_expression = 201,            /* if_expression  */
  YYSYMBOL_202_26 = 202,                   /* $@26  */
  YYSYMBOL_203_27 = 203,                   /* $@27  */
  YYSYMBOL_ternary_expression = 204,       /* ternary_expression  */
  YYSYMBOL_205_28 = 205,                   /* $@28  */
  YYSYMBOL_206_29 = 206,                   /* $@29  */
  YYSYMBOL_207_30 = 207,                   /* $@30  */
  YYSYMBOL_else_clause = 208,              /* else_clause  */
  YYSYMBOL_209_31 = 209,                   /* $@31  */
  YYSYMBOL_stmntlist = 210,                /* stmntlist  */
  YYSYMBOL_closing_paren = 211,            /* closing_paren  */
  YYSYMBOL_call_expression = 212,          /* call_expression  */
  YYSYMBOL_213_32 = 213,                   /* @32  */
  YYSYMBOL_214_33 = 214,                   /* @33  */
  YYSYMBOL_array_constructor = 215,        /* array_constructor  */
  YYSYMBOL_216_34 = 216,                   /* @34  */
  YYSYMBOL_map_constructor = 217,          /* map_constructor  */
  YYSYMBOL_218_35 = 218,                   /* @35  */
  YYSYMBOL_map_associates = 219,           /* map_associates  */
  YYSYMBOL_map_associate = 220,            /* map_associate  */
  YYSYMBOL_221_36 = 221,                   /* @36  */
  YYSYMBOL_function_id_or_pointer = 222,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 223,                /* parameter  */
  YYSYMBOL_type_name = 224,                /* type_name  */
  YYSYMBOL_array_size = 225,               /* array_size  */
  YYSYMBOL_boolean_literal = 226,          /* boolean_literal  */
  YYSYMBOL_null_literal = 227,             /* null_literal  */
  YYSYMBOL_float_literal = 228,            /* float_literal  */
  YYSYMBOL_integer_literal = 229,          /* integer_literal  */
  YYSYMBOL_character_literal = 230,        /* character_literal  */
  YYSYMBOL_simple_literal = 231            /* simple_literal  */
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
#define YYLAST   934

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  79
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  153
/* YYNRULES -- Number of rules.  */
#define YYNRULES  295
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  467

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
       0,   493,   493,   496,   501,   493,   507,   508,   514,   515,
     518,   521,   529,   530,   532,   540,   541,   542,   543,   544,
     546,   547,   548,   549,   551,   551,   553,   553,   555,   555,
     557,   561,   565,   565,   567,   570,   574,   575,   577,   581,
     582,   584,   585,   587,   591,   594,   598,   601,   604,   607,
     610,   613,   616,   621,   624,   628,   629,   633,   636,   637,
     639,   639,   639,   653,   656,   662,   667,   673,   679,   685,
     688,   697,   700,   706,   715,   724,   731,   733,   739,   745,
     747,   752,   753,   756,   758,   760,   761,   763,   764,   765,
     769,   773,   778,   787,   793,   794,   796,   796,   801,   803,
     805,   809,   810,   811,   814,   814,   843,   848,   848,   853,
     854,   856,   857,   858,   859,   860,   861,   862,   863,   864,
     865,   866,   867,   868,   869,   870,   871,   876,   883,   883,
     893,   896,   899,   899,   907,   913,   914,   915,   916,   917,
     919,   924,   928,   934,   934,   936,   937,   940,   941,   944,
     949,   953,   956,   960,   965,   970,   973,   977,   978,   979,
     984,   988,   994,   995,  1001,  1008,  1011,  1014,  1018,  1022,
    1023,  1024,  1025,  1026,  1027,  1028,  1029,  1030,  1034,  1040,
    1040,  1047,  1047,  1056,  1060,  1064,  1070,  1071,  1072,  1073,
    1076,  1077,  1080,  1081,  1084,  1087,  1090,  1091,  1092,  1093,
    1100,  1101,  1106,  1110,  1115,  1116,  1123,  1124,  1136,  1139,
    1146,  1149,  1153,  1154,  1156,  1157,  1159,  1161,  1163,  1168,
    1171,  1174,  1178,  1184,  1191,  1190,  1207,  1207,  1223,  1224,
    1226,  1228,  1230,  1226,  1237,  1238,  1238,  1244,  1247,  1250,
    1257,  1266,  1276,  1286,  1288,  1286,  1300,  1302,  1304,  1307,
    1310,  1307,  1317,  1324,  1326,  1317,  1336,  1340,  1340,  1347,
    1348,  1350,  1351,  1356,  1356,  1378,  1378,  1394,  1397,  1401,
    1401,  1411,  1411,  1422,  1424,  1427,  1427,  1435,  1446,  1452,
    1453,  1458,  1462,  1467,  1468,  1472,  1475,  1480,  1485,  1490,
    1495,  1501,  1509,  1517,  1525,  1533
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
  "typedef_identifier", "union_type_definition", "$@7", "union_types",
  "struct_element_definitions", "struct_element", "enum_value_definitions",
  "enum_values", "enum_value", "constant_integer_expression",
  "opt_enum_assignment", "scope", "constants", "constant_list", "constdef",
  "$@8", "$@9", "constant_literal", "variable_identifier",
  "variable_reference", "macro_declaration", "macro_type", "macrostart",
  "global_var", "var_decl", "optional_description", "argument_list",
  "non_empty_arguments", "parameter_list", "non_empty_parameters",
  "type_name_optional", "argument_declaration", "annotations",
  "annotation", "$@10", "annotation_value", "annotation_values",
  "native_function_definition", "$@11", "macro_definition", "$@12",
  "var_decls", "statement", "assignment", "$@13", "shorthand_assignment",
  "@14", "assignment_target", "shorthand_assignment_operator",
  "assignment_expression", "expression", "range_expression", "$@15",
  "range_increment", "minusminus_plusplus", "increment_expression",
  "simple_term", "constructor_expression", "type_cast", "unary_expression",
  "sub_expression", "postfix_expression", "binary_expression",
  "logical_expression", "@16", "@17", "bit_expression",
  "relational_expression", "equality_expression", "shift_expression",
  "additive_expression", "multiplicative_expression", "condition",
  "primary_expression", "string", "break", "continue", "return_expression",
  "opt_num", "case_clauses", "case_clause", "case_selector",
  "case_condition", "label", "goto_expression", "switch_expression",
  "$@18", "for_loop_expression", "$@19", "for_increment", "for_to_clause",
  "$@20", "$@21", "$@22", "opt_for_initializer", "$@23", "for_clause",
  "in_clause_begin", "in_clause", "while_expression", "$@24", "$@25",
  "local_block", "block", "if_expression", "$@26", "$@27",
  "ternary_expression", "$@28", "$@29", "$@30", "else_clause", "$@31",
  "stmntlist", "closing_paren", "call_expression", "@32", "@33",
  "array_constructor", "@34", "map_constructor", "@35", "map_associates",
  "map_associate", "@36", "function_id_or_pointer", "parameter",
  "type_name", "array_size", "boolean_literal", "null_literal",
  "float_literal", "integer_literal", "character_literal",
  "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-380)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-279)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -380,    41,    68,  -380,    63,  -380,    65,   112,  -380,   120,
    -380,  -380,    71,   244,  -380,   123,  -380,  -380,  -380,    85,
     136,   104,   108,    27,   174,  -380,  -380,  -380,   129,  -380,
    -380,  -380,  -380,   136,    84,   107,  -380,    16,    85,  -380,
     125,  -380,    16,  -380,  -380,  -380,  -380,   131,  -380,   119,
     137,   110,  -380,   -21,  -380,    80,  -380,  -380,  -380,  -380,
    -380,   167,  -380,    34,     1,  -380,   170,   205,  -380,   202,
     136,  -380,  -380,  -380,   110,   136,   173,  -380,   150,   157,
    -380,   312,  -380,   147,  -380,   562,  -380,    17,    22,  -380,
     179,   169,  -380,   176,   172,   136,    16,  -380,  -380,   223,
      80,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,   205,  -380,   243,
     -22,  -380,   185,   214,   562,   562,   562,   562,    26,  -380,
    -380,   469,   170,  -380,  -380,   190,  -380,   562,  -380,  -380,
    -380,   621,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
     248,  -380,  -380,  -380,  -380,   195,  -380,  -380,  -380,  -380,
    -380,   196,    49,  -380,   110,   202,   110,  -380,   201,  -380,
    -380,  -380,   217,   216,  -380,   840,   865,   234,   234,  -380,
    -380,  -380,   187,   272,   677,   221,  -380,  -380,   228,   562,
     562,   562,   562,   562,   562,  -380,  -380,   562,   562,   562,
     562,   562,   562,   562,   562,   562,   562,   562,   562,   562,
     562,   562,   290,  -380,  -380,    87,  -380,  -380,    49,    49,
     165,  -380,  -380,  -380,  -380,  -380,  -380,   232,   294,  -380,
     562,   238,   249,  -380,  -380,   255,   -24,  -380,   245,  -380,
     593,   790,   865,   865,   865,   218,   218,   562,   562,   171,
     171,    79,   840,   840,   840,   865,   171,   171,   234,   234,
      79,    79,    79,   250,  -380,   294,  -380,   262,   266,    16,
    -380,   264,  -380,   122,    49,    49,    49,    49,    49,   391,
    -380,    19,  -380,  -380,   500,  -380,  -380,   272,   267,  -380,
     562,  -380,  -380,   316,   815,   815,  -380,    19,   324,    87,
    -380,  -380,  -380,    88,    88,    48,  -380,  -380,   274,    21,
     -17,   271,  -380,   330,   273,   332,   332,   531,  -380,   331,
      -1,   282,   124,   286,  -380,    92,   297,  -380,  -380,  -380,
    -380,   300,  -380,  -380,  -380,  -380,  -380,   288,   301,  -380,
    -380,  -380,  -380,    98,  -380,   706,   295,   562,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,    15,  -380,  -380,  -380,  -380,
     562,  -380,   271,  -380,   562,  -380,   304,   305,  -380,   307,
    -380,  -380,   242,  -380,  -380,  -380,  -380,  -380,  -380,   562,
     348,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,   302,    16,   435,   735,   435,  -380,   306,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,   562,   646,  -380,
     593,   313,   562,   308,   347,  -380,  -380,  -380,  -380,   435,
    -380,  -380,   170,   170,  -380,   562,   309,   170,   310,   357,
    -380,   322,  -380,  -380,   764,  -380,  -380,  -380,  -380,  -380,
     130,  -380,   435,   126,   317,   325,   130,   124,    26,  -380,
     368,  -380,   318,  -380,  -380,  -380,  -380,  -380,   149,  -380,
    -380,  -380,   381,  -380,   326,  -380,  -380
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    12,     0,     3,    11,     0,
      15,    13,     0,     4,    14,    32,    96,    56,    60,     6,
       0,     0,     0,     0,    94,    26,    24,    28,     0,    21,
      20,    22,    23,     0,     0,    57,    58,     0,     6,     8,
     281,    76,     0,    17,    18,   106,   104,     0,    95,     0,
       0,     0,    19,     0,    34,   101,    60,    65,    67,    68,
      66,     0,     7,    94,     0,   282,    78,    55,    16,    39,
       0,    31,    30,    29,     0,     0,    99,   100,   102,     0,
      59,     0,   107,     0,   283,     0,    77,     0,     0,   105,
      53,     0,    40,    41,     0,    36,     0,    33,    35,     0,
     101,    97,   289,   288,    64,   290,   285,   286,   287,    61,
     295,   294,   292,   291,   293,    63,     9,    55,   284,     0,
     205,   206,     0,   202,     0,     0,     0,     0,     0,   269,
     271,     0,     0,   140,   142,   162,   152,     0,   166,   252,
     165,   141,   175,   169,   173,   172,   174,   171,   170,   150,
     203,   177,   151,   267,   268,     0,   204,    73,    74,    71,
      72,     0,     0,    43,     0,     0,     0,    37,     0,    98,
     103,    62,     0,     0,   263,   155,   157,   158,   159,    70,
      69,   277,     0,     0,     0,     0,   178,   156,     0,     0,
       0,     0,     0,     0,     0,   181,   179,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   207,   265,    81,    45,    44,     0,     0,
      54,    27,    42,    25,    38,   109,   108,     0,     0,    89,
       0,     0,    86,   279,    87,     0,     0,   273,   176,   154,
       0,   143,   168,   191,   190,   192,   193,     0,     0,   188,
     189,   197,   183,   184,   185,   167,   186,   187,   195,   194,
     199,   196,   198,     0,   164,     0,    93,     0,    82,     0,
      83,    90,    46,     0,     0,     0,     0,     0,     0,     0,
     153,     0,   280,   270,     0,   275,   272,     0,   205,   202,
       0,   160,   253,   145,   182,   180,   163,     0,    79,     0,
      92,    91,    52,    47,    51,    49,    48,    50,     0,     0,
      70,     0,   243,     0,     0,   212,   212,     0,   111,   109,
     132,   125,     0,     0,   131,     0,     0,   118,   119,   120,
     124,     0,   117,   116,   115,   122,   114,     0,     0,   262,
     261,   264,    88,     0,   274,     0,     0,     0,   144,   266,
      80,    75,    84,   126,   239,   234,   237,   226,   238,   222,
       0,   249,     0,   223,     0,   213,     0,     0,   210,     0,
     148,   147,     0,   127,   149,   110,   125,   260,   113,     0,
       0,   123,   121,   248,   112,   205,   276,   161,   254,   146,
     241,   230,     0,     0,     0,   201,     0,   244,     0,   208,
     209,   211,   138,   139,   135,   136,   137,     0,     0,   128,
       0,     0,     0,   235,     0,   246,   227,   200,   250,     0,
     224,   133,     0,     0,   255,     0,     0,     0,     0,   256,
     245,     0,   130,   129,     0,   242,   236,   247,   257,   251,
     214,   231,     0,     0,     0,     0,   214,     0,     0,   258,
     289,   220,     0,   219,   218,   225,   215,   216,   132,   229,
     228,   232,     0,   217,     0,   221,   233
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -380,  -380,  -380,  -380,  -380,   362,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,   -61,  -380,
    -380,  -380,   311,  -380,  -380,   237,  -380,  -168,  -380,   390,
    -380,  -380,   352,  -380,  -380,  -380,   -42,  -122,  -380,  -380,
     287,  -380,   -16,  -380,  -380,  -380,  -207,  -380,  -380,   111,
      -8,  -380,  -380,  -380,   314,  -380,  -380,  -380,  -380,  -380,
    -379,  -380,  -380,   -39,  -380,  -380,  -380,  -129,   -84,  -380,
    -380,  -380,  -380,   -37,  -235,  -380,  -380,  -380,  -229,  -380,
    -117,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
      51,    78,  -380,  -380,  -380,  -380,   109,   -20,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -373,   252,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -310,   133,  -260,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,   140,  -380,  -380,   144,   -31,  -380,  -380,  -380,  -380,
     -12,  -380,   356
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    39,    63,     5,     7,    11,
      13,    28,    29,    50,    30,    49,    31,    51,    73,    32,
      33,    53,    94,    95,    91,    92,    93,   220,   163,    87,
      21,    35,    36,    37,   171,   109,    61,   132,   161,    88,
      89,    22,   376,   351,   267,   268,   231,   232,   269,   270,
      23,    24,    34,    78,    79,    47,    67,   116,   117,   279,
     322,   323,   423,   324,   372,   325,   407,    86,   233,   134,
     293,   348,   374,   326,   135,   136,   137,   138,   139,   140,
     141,   142,   248,   247,   143,   144,   145,   146,   147,   148,
     361,   149,   150,   327,   328,   329,   366,   445,   446,   447,
     452,   330,   331,   332,   431,   333,   394,   461,   356,   411,
     448,   464,   391,   427,   357,   392,   358,   334,   362,   419,
     416,   335,   336,   396,   429,   151,   188,   346,   410,   439,
     442,   337,   341,   152,   228,   265,   153,   182,   154,   183,
     236,   237,   343,   155,   234,    42,    65,   110,   111,   112,
     113,   114,   156
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      66,   133,    54,   186,    41,   291,   181,   175,   176,   177,
     178,   292,   377,    97,   184,   415,    48,   415,    83,   338,
     339,   281,   354,   418,   -70,    74,   370,   371,    45,    40,
     157,    40,    57,    58,    -5,    59,    75,    46,   159,    96,
     415,     3,   179,    16,    98,    85,   430,   160,   286,   287,
     272,   273,  -278,   187,   168,    82,   158,  -278,   297,   390,
      60,   359,   338,   415,    96,   216,   217,  -134,  -134,   449,
     180,     4,   241,   242,   243,   244,   245,   246,    84,     6,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   262,   340,   355,    76,   274,   275,    77,
     185,    40,   266,   221,   428,   223,   303,   304,   305,   306,
     307,   277,   278,   218,   385,   102,   103,   121,   105,     9,
     106,   107,   108,   219,    71,   308,    72,   263,    25,    26,
     294,   295,   309,    27,   338,     8,   338,   457,    40,    12,
     310,    14,   289,   450,    38,   451,   282,   211,   212,   122,
      40,   277,   278,   311,   338,   312,   313,   320,    55,   338,
     379,   380,   314,  -259,  -259,   315,   316,   317,   180,   443,
     444,   274,   275,   345,    43,   291,   370,   371,    44,   276,
      56,   424,   338,    16,   271,   277,   278,   338,   229,   128,
      69,   373,   129,    64,   318,   319,  -259,   302,   119,    52,
     320,    68,   230,   120,   102,   103,   121,   105,    70,   106,
     107,   108,   122,    81,   274,   275,    85,    17,    90,    99,
     193,   194,   276,   100,   118,   162,   199,   300,   277,   278,
     389,   123,   101,   369,   206,   207,   208,   209,   210,   211,
     212,   164,   169,   395,   166,   -94,   124,   125,    15,   165,
     126,   127,   128,    16,   -94,   129,    17,   173,   130,   174,
     -69,   131,   408,   321,   -85,    18,  -160,   213,   271,   214,
     215,   224,   320,   199,   320,   402,   403,   404,   405,   406,
     398,   206,   207,   208,   209,   210,   211,   212,   225,   199,
     227,   235,   320,   432,   433,   229,   239,   320,   436,   208,
     209,   210,   211,   212,   240,   119,   264,   280,   434,   230,
     120,   102,   103,   121,   105,   283,   106,   107,   108,   122,
     320,  -161,   284,   421,   393,   320,   458,   296,   426,   102,
     103,   104,   105,   285,   106,   107,   108,   298,   123,   299,
     301,  -278,   347,   350,   353,   360,   363,   364,   308,   365,
    -271,   413,   375,   124,   125,   309,   378,   126,   127,   128,
     383,    40,   129,   310,   409,   130,  -271,   381,   131,   -85,
     382,   384,   122,   388,   399,   400,   311,   401,   312,   313,
     412,   420,   437,   425,   435,   314,  -240,   438,   315,   316,
     317,   180,   308,   440,   462,   454,   463,   455,   465,   309,
      62,   466,   222,    20,   172,    40,   167,   310,    80,   459,
     352,   460,   128,   397,   170,   129,   122,   318,   319,  -109,
     311,   386,   312,   313,   226,   367,   456,   344,   342,   314,
     349,   453,   315,   316,   317,   180,   308,   115,     0,     0,
       0,     0,     0,   309,     0,     0,     0,     0,     0,    40,
       0,   310,     0,     0,     0,     0,   128,     0,     0,   129,
     122,   318,   319,  -259,   311,     0,   312,   313,     0,     0,
       0,     0,     0,   314,     0,     0,   315,   316,   317,   180,
     119,     0,     0,    40,     0,   120,   102,   103,   121,   105,
       0,   106,   107,   108,   122,     0,     0,     0,     0,     0,
     128,     0,     0,   129,     0,   318,   414,     0,     0,     0,
       0,   119,     0,   123,     0,   230,   120,   102,   103,   121,
     105,     0,   106,   107,   108,   122,     0,     0,   124,   125,
       0,     0,   126,   127,   128,     0,     0,   129,     0,     0,
     130,     0,   119,   131,   123,     0,     0,   120,   102,   103,
     121,   105,     0,   106,   107,   108,   122,     0,     0,   124,
     125,     0,     0,   126,   127,   128,     0,     0,   129,     0,
       0,   130,     0,   119,   131,   123,     0,     0,   120,   102,
     103,   121,   105,     0,   106,   107,   108,   122,     0,     0,
     124,   125,     0,     0,   126,   127,   128,     0,     0,   129,
       0,   368,   130,     0,   119,   131,   123,     0,     0,   288,
     102,   103,   121,   105,     0,   106,   107,   108,   122,     0,
       0,   124,   125,     0,     0,   126,   127,   128,     0,     0,
     129,     0,     0,   130,     0,     0,   131,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   189,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   128,     0,
       0,   129,     0,     0,   130,     0,   190,   290,   191,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
       0,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   190,     0,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,     0,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,     0,     0,     0,     0,
       0,     0,   190,   422,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,     0,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,     0,     0,     0,
       0,   190,   238,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,     0,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,     0,     0,     0,     0,
     190,   387,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,     0,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,     0,     0,     0,     0,   190,
     417,   191,   192,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,     0,   203,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   441,   190,     0,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,     0,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
     190,     0,   191,   192,   193,   194,     0,     0,   197,   198,
     199,   200,   201,   202,     0,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   190,     0,   191,   192,   193,
     194,     0,     0,   197,   198,   199,     0,     0,     0,     0,
     203,   204,   205,   206,   207,   208,   209,   210,   211,   212,
    -279,     0,  -279,  -279,   193,   194,     0,     0,   197,   198,
     199,     0,     0,     0,     0,  -279,   204,   205,   206,   207,
     208,   209,   210,   211,   212
};

static const yytype_int16 yycheck[] =
{
      42,    85,    33,   132,    20,   240,   128,   124,   125,   126,
     127,   240,   322,    74,   131,   394,    24,   396,    17,   279,
       1,   228,     1,   396,    46,    46,    27,    28,     1,    14,
      13,    14,    16,    17,     0,    19,    57,    10,    16,    70,
     419,     0,    16,     9,    75,    46,   419,    25,    72,    73,
     218,   219,    74,   137,    96,    63,    87,    74,   265,    44,
      44,    78,   322,   442,    95,    16,    17,    68,    69,   442,
      44,     3,   189,   190,   191,   192,   193,   194,    77,    16,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,    75,    74,    16,    49,    50,    19,
     131,    14,    15,   164,   414,   166,   274,   275,   276,   277,
     278,    63,    64,    64,    16,    17,    18,    19,    20,     7,
      22,    23,    24,    74,    14,     1,    16,   211,     5,     6,
     247,   248,     8,    10,   394,    70,   396,   447,    14,    19,
      16,    70,    44,    17,    59,    19,   230,    68,    69,    25,
      14,    63,    64,    29,   414,    31,    32,   279,    74,   419,
      68,    69,    38,    39,    40,    41,    42,    43,    44,    39,
      40,    49,    50,   290,    70,   410,    27,    28,    70,    57,
      73,   410,   442,     9,   215,    63,    64,   447,     1,    65,
      71,   320,    68,    68,    70,    71,    72,    75,    11,    70,
     322,    70,    15,    16,    17,    18,    19,    20,    71,    22,
      23,    24,    25,    46,    49,    50,    46,    12,    16,    46,
      49,    50,    57,    73,    77,    46,    55,   269,    63,    64,
     347,    44,    75,   317,    63,    64,    65,    66,    67,    68,
      69,    72,    19,   360,    72,     1,    59,    60,     4,    73,
      63,    64,    65,     9,    10,    68,    12,    14,    71,    74,
      46,    74,   379,   279,    77,    21,    76,    19,   299,    74,
      74,    70,   394,    55,   396,    33,    34,    35,    36,    37,
     364,    63,    64,    65,    66,    67,    68,    69,    71,    55,
      74,    19,   414,   422,   423,     1,    75,   419,   427,    65,
      66,    67,    68,    69,    76,    11,    16,    75,   425,    15,
      16,    17,    18,    19,    20,    77,    22,    23,    24,    25,
     442,    76,    73,   407,   355,   447,   448,    77,   412,    17,
      18,    19,    20,    78,    22,    23,    24,    75,    44,    73,
      76,    74,    26,    19,    70,    74,    16,    74,     1,    17,
      19,   393,    70,    59,    60,     8,    70,    63,    64,    65,
      72,    14,    68,    16,    16,    71,    19,    70,    74,    75,
      70,    70,    25,    78,    70,    70,    29,    70,    31,    32,
      78,    75,    72,    70,    75,    38,    78,    30,    41,    42,
      43,    44,     1,    71,    26,    78,    78,    72,    17,     8,
      38,    75,   165,    13,   117,    14,    95,    16,    56,   448,
     299,   448,    65,   362,   100,    68,    25,    70,    71,    72,
      29,   343,    31,    32,   172,   316,   446,   287,   284,    38,
     297,   443,    41,    42,    43,    44,     1,    81,    -1,    -1,
      -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,    -1,    14,
      -1,    16,    -1,    -1,    -1,    -1,    65,    -1,    -1,    68,
      25,    70,    71,    72,    29,    -1,    31,    32,    -1,    -1,
      -1,    -1,    -1,    38,    -1,    -1,    41,    42,    43,    44,
      11,    -1,    -1,    14,    -1,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    -1,    -1,    -1,    -1,    -1,
      65,    -1,    -1,    68,    -1,    70,    71,    -1,    -1,    -1,
      -1,    11,    -1,    44,    -1,    15,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    -1,    -1,    59,    60,
      -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,    -1,
      71,    -1,    11,    74,    44,    -1,    -1,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    -1,    -1,    59,
      60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,
      -1,    71,    -1,    11,    74,    44,    -1,    -1,    16,    17,
      18,    19,    20,    -1,    22,    23,    24,    25,    -1,    -1,
      59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,
      -1,    70,    71,    -1,    11,    74,    44,    -1,    -1,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    -1,
      -1,    59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,
      68,    -1,    -1,    71,    -1,    -1,    74,    44,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    65,    -1,
      -1,    68,    -1,    -1,    71,    -1,    45,    74,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    45,    -1,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    -1,    -1,    -1,    -1,
      -1,    -1,    45,    77,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      -1,    45,    75,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    -1,    -1,    -1,    -1,
      45,    75,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    -1,    -1,    -1,    -1,    45,
      75,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    45,    -1,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      45,    -1,    47,    48,    49,    50,    -1,    -1,    53,    54,
      55,    56,    57,    58,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    45,    -1,    47,    48,    49,
      50,    -1,    -1,    53,    54,    55,    -1,    -1,    -1,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      45,    -1,    47,    48,    49,    50,    -1,    -1,    53,    54,
      55,    -1,    -1,    -1,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    80,    81,     0,     3,    86,    16,    87,    70,     7,
      82,    88,    19,    89,    70,     4,     9,    12,    21,    83,
     108,   109,   120,   129,   130,     5,     6,    10,    90,    91,
      93,    95,    98,    99,   131,   110,   111,   112,    59,    84,
      14,   121,   224,    70,    70,     1,    10,   134,   129,    94,
      92,    96,    70,   100,   224,    74,    73,    16,    17,    19,
      44,   115,    84,    85,    68,   225,   115,   135,    70,    71,
      71,    14,    16,    97,    46,    57,    16,    19,   132,   133,
     111,    46,   129,    17,    77,    46,   146,   108,   118,   119,
      16,   103,   104,   105,   101,   102,   224,    97,   224,    46,
      73,    75,    17,    18,    19,    20,    22,    23,    24,   114,
     226,   227,   228,   229,   230,   231,   136,   137,    77,    11,
      16,    19,    25,    44,    59,    60,    63,    64,    65,    68,
      71,    74,   116,   147,   148,   153,   154,   155,   156,   157,
     158,   159,   160,   163,   164,   165,   166,   167,   168,   170,
     171,   204,   212,   215,   217,   222,   231,    13,   224,    16,
      25,   117,    46,   107,    72,    73,    72,   101,   115,    19,
     133,   113,   119,    14,    74,   159,   159,   159,   159,    16,
      44,   116,   216,   218,   159,   224,   146,   147,   205,    26,
      45,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    19,    74,    74,    16,    17,    64,    74,
     106,    97,   104,    97,    70,    71,   200,    74,   213,     1,
      15,   125,   126,   147,   223,    19,   219,   220,    75,    75,
      76,   159,   159,   159,   159,   159,   159,   162,   161,   159,
     159,   159,   159,   159,   159,   159,   159,   159,   159,   159,
     159,   159,   159,   147,    16,   214,    15,   123,   124,   127,
     128,   224,   106,   106,    49,    50,    57,    63,    64,   138,
      75,   125,   147,    77,    73,    78,    72,    73,    16,    44,
      74,   153,   157,   149,   159,   159,    77,   125,    75,    73,
     115,    76,    75,   106,   106,   106,   106,   106,     1,     8,
      16,    29,    31,    32,    38,    41,    42,    43,    70,    71,
     116,   121,   139,   140,   142,   144,   152,   172,   173,   174,
     180,   181,   182,   184,   196,   200,   201,   210,   212,     1,
      75,   211,   223,   221,   220,   159,   206,    26,   150,   211,
      19,   122,   128,    70,     1,    74,   187,   193,   195,    78,
      74,   169,   197,    16,    74,    17,   175,   175,    70,   147,
      27,    28,   143,   146,   151,    70,   121,   210,    70,    68,
      69,    70,    70,    72,    70,    16,   170,    75,    78,   159,
      44,   191,   194,   224,   185,   159,   202,   169,   147,    70,
      70,    70,    33,    34,    35,    36,    37,   145,   159,    16,
     207,   188,    78,   115,    71,   139,   199,    75,   199,   198,
      75,   147,    77,   141,   157,    70,   147,   192,   210,   203,
     199,   183,   146,   146,   159,    75,   146,    72,    30,   208,
      71,    70,   209,    39,    40,   176,   177,   178,   189,   199,
      17,    19,   179,   229,    78,    72,   176,   210,   116,   142,
     152,   186,    26,    78,   190,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    79,    81,    82,    83,    80,    84,    84,    85,    85,
      86,    86,    87,    87,    88,    89,    89,    89,    89,    89,
      90,    90,    90,    90,    92,    91,    94,    93,    96,    95,
      97,    97,    99,    98,   100,   100,   101,   101,   102,   103,
     103,   104,   104,   105,   106,   106,   106,   106,   106,   106,
     106,   106,   106,   107,   107,   108,   108,   109,   110,   110,
     112,   113,   111,   114,   114,   115,   115,   115,   115,   116,
     116,   117,   117,   118,   118,   119,   120,   121,   121,   122,
     122,   123,   123,   124,   124,   125,   125,   126,   126,   126,
     127,   127,   128,   128,   129,   129,   131,   130,   132,   132,
     132,   133,   133,   133,   135,   134,   134,   137,   136,   138,
     138,   139,   139,   139,   139,   139,   139,   139,   139,   139,
     139,   139,   139,   139,   139,   139,   139,   140,   141,   140,
     140,   140,   143,   142,   144,   145,   145,   145,   145,   145,
     146,   147,   147,   149,   148,   150,   150,   151,   151,   152,
     153,   153,   153,   154,   155,   156,   156,   156,   156,   156,
     157,   157,   158,   158,   158,   159,   159,   159,   159,   159,
     159,   159,   159,   159,   159,   159,   159,   159,   159,   161,
     160,   162,   160,   163,   163,   163,   164,   164,   164,   164,
     165,   165,   166,   166,   167,   167,   168,   168,   168,   168,
     169,   169,   170,   170,   170,   170,   171,   171,   172,   173,
     174,   174,   175,   175,   176,   176,   177,   178,   178,   179,
     179,   179,   180,   181,   183,   182,   185,   184,   186,   186,
     188,   189,   190,   187,   191,   192,   191,   193,   193,   193,
     194,   194,   195,   197,   198,   196,   199,   199,   200,   202,
     203,   201,   205,   206,   207,   204,   208,   209,   208,   210,
     210,   211,   211,   213,   212,   214,   212,   212,   212,   216,
     215,   218,   217,   219,   219,   221,   220,   222,   222,   223,
     223,   224,   224,   225,   225,   226,   226,   227,   228,   229,
     230,   231,   231,   231,   231,   231
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,     8,     0,     2,     0,     3,
       0,     3,     0,     2,     3,     0,     4,     3,     3,     4,
       1,     1,     1,     1,     0,     6,     0,     6,     0,     3,
       1,     1,     0,     4,     1,     3,     1,     2,     3,     0,
       1,     1,     3,     2,     1,     1,     2,     3,     3,     3,
       3,     3,     3,     0,     2,     0,     1,     2,     1,     3,
       0,     0,     5,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     2,     6,     2,     3,     2,     0,
       1,     0,     1,     1,     3,     0,     1,     1,     3,     1,
       1,     2,     2,     1,     0,     2,     0,     5,     3,     1,
       1,     0,     1,     3,     0,     3,     1,     0,     3,     0,
       3,     1,     2,     2,     1,     1,     1,     1,     1,     1,
       1,     2,     1,     2,     1,     1,     2,     2,     0,     5,
       5,     1,     0,     4,     1,     1,     1,     1,     1,     1,
       2,     1,     1,     0,     5,     0,     2,     1,     1,     2,
       1,     1,     1,     4,     3,     2,     2,     2,     2,     2,
       1,     3,     1,     4,     3,     1,     1,     3,     3,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     2,     0,
       4,     0,     4,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     1,     1,     1,     1,     1,     2,     3,     3,
       2,     3,     0,     1,     0,     2,     2,     3,     2,     1,
       1,     3,     2,     2,     0,     8,     0,     4,     1,     1,
       0,     0,     0,    10,     0,     0,     4,     1,     1,     1,
       2,     1,     5,     0,     0,     5,     1,     3,     4,     0,
       0,     6,     0,     0,     0,     8,     0,     0,     3,     0,
       2,     1,     1,     0,     5,     0,     5,     1,     1,     0,
       4,     0,     4,     1,     3,     0,     4,     2,     1,     1,
       2,     1,     2,     2,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1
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
#line 493 "Parser.y"
                {
				init_header();
			}
#line 2456 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 496 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2466 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 501 "Parser.y"
                                            {
				finalize_header();
			}
#line 2474 "parser.c"
    break;

  case 7: /* header_delimiter: '!' header_delimiter  */
#line 508 "Parser.y"
                                               {
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2484 "parser.c"
    break;

  case 10: /* namespace: %empty  */
#line 518 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
#line 2492 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 521 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s, _yyCurrentComment ? stringbuf_getString(_yyCurrentComment) : 0);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2504 "parser.c"
    break;

  case 14: /* require: T_REQUIRE T_STRING ';'  */
#line 532 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2516 "parser.c"
    break;

  case 24: /* $@4: %empty  */
#line 551 "Parser.y"
                            { parser_startTypeDescriptor(tc_struct); }
#line 2522 "parser.c"
    break;

  case 26: /* $@5: %empty  */
#line 553 "Parser.y"
                        { parser_startTypeDescriptor(tc_enum); }
#line 2528 "parser.c"
    break;

  case 28: /* $@6: %empty  */
#line 555 "Parser.y"
                                 { parser_startTypeDescriptor(tc_struct); }
#line 2534 "parser.c"
    break;

  case 30: /* typedef_identifier: T_IDENT  */
#line 557 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2542 "parser.c"
    break;

  case 31: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 561 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2550 "parser.c"
    break;

  case 32: /* $@7: %empty  */
#line 565 "Parser.y"
                       { parser_startTypeDescriptor(tc_union); }
#line 2556 "parser.c"
    break;

  case 34: /* union_types: type_name  */
#line 567 "Parser.y"
                       {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2564 "parser.c"
    break;

  case 35: /* union_types: union_types '|' type_name  */
#line 570 "Parser.y"
                                                    {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2572 "parser.c"
    break;

  case 38: /* struct_element: type_name variable_identifier ';'  */
#line 577 "Parser.y"
                                                  {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num, yyvsp[-2].ident.type);
			}
#line 2580 "parser.c"
    break;

  case 43: /* enum_value: T_IDENT opt_enum_assignment  */
#line 587 "Parser.y"
                                            {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num, PKS_VT_NUMBER);
			}
#line 2588 "parser.c"
    break;

  case 44: /* constant_integer_expression: T_NUM  */
#line 591 "Parser.y"
                                   {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2596 "parser.c"
    break;

  case 45: /* constant_integer_expression: T_IDENT  */
#line 594 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2605 "parser.c"
    break;

  case 46: /* constant_integer_expression: '-' constant_integer_expression  */
#line 598 "Parser.y"
                                                          {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2613 "parser.c"
    break;

  case 47: /* constant_integer_expression: constant_integer_expression T_SHIFT_LEFT constant_integer_expression  */
#line 601 "Parser.y"
                                                                                               {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2621 "parser.c"
    break;

  case 48: /* constant_integer_expression: constant_integer_expression '+' constant_integer_expression  */
#line 604 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num + yyvsp[0].payload.num;
			}
#line 2629 "parser.c"
    break;

  case 49: /* constant_integer_expression: constant_integer_expression '|' constant_integer_expression  */
#line 607 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num | yyvsp[0].payload.num;
			}
#line 2637 "parser.c"
    break;

  case 50: /* constant_integer_expression: constant_integer_expression '-' constant_integer_expression  */
#line 610 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num - yyvsp[0].payload.num;
			}
#line 2645 "parser.c"
    break;

  case 51: /* constant_integer_expression: constant_integer_expression T_SHIFT_RIGHT constant_integer_expression  */
#line 613 "Parser.y"
                                                                                                {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2653 "parser.c"
    break;

  case 52: /* constant_integer_expression: '(' constant_integer_expression ')'  */
#line 617 "Parser.y"
                        { 
				yyval.payload.num = yyvsp[-1].payload.num; 
			}
#line 2661 "parser.c"
    break;

  case 53: /* opt_enum_assignment: %empty  */
#line 621 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2669 "parser.c"
    break;

  case 54: /* opt_enum_assignment: T_ASSIGN constant_integer_expression  */
#line 624 "Parser.y"
                                                               {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2677 "parser.c"
    break;

  case 55: /* scope: %empty  */
#line 628 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2683 "parser.c"
    break;

  case 56: /* scope: T_STATIC  */
#line 629 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2689 "parser.c"
    break;

  case 60: /* $@8: %empty  */
#line 639 "Parser.y"
                { _bDefiningConst = 1; }
#line 2695 "parser.c"
    break;

  case 61: /* $@9: %empty  */
#line 639 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2701 "parser.c"
    break;

  case 62: /* constdef: $@8 variable_identifier T_ASSIGN constant_literal $@9  */
#line 640 "Parser.y"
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
#line 2717 "parser.c"
    break;

  case 63: /* constant_literal: simple_literal  */
#line 653 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2725 "parser.c"
    break;

  case 64: /* constant_literal: T_STRING  */
#line 656 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2734 "parser.c"
    break;

  case 65: /* variable_identifier: T_IDENT  */
#line 662 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2744 "parser.c"
    break;

  case 66: /* variable_identifier: T_VARIABLE  */
#line 667 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2755 "parser.c"
    break;

  case 67: /* variable_identifier: T_NUM  */
#line 673 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2766 "parser.c"
    break;

  case 68: /* variable_identifier: T_STRING  */
#line 679 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2775 "parser.c"
    break;

  case 69: /* variable_reference: T_VARIABLE  */
#line 685 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2783 "parser.c"
    break;

  case 70: /* variable_reference: T_IDENT  */
#line 688 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2794 "parser.c"
    break;

  case 71: /* macro_declaration: T_IDENT  */
#line 697 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2802 "parser.c"
    break;

  case 72: /* macro_declaration: T_FUNC  */
#line 700 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2812 "parser.c"
    break;

  case 73: /* macro_type: scope T_VOID  */
#line 706 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2825 "parser.c"
    break;

  case 74: /* macro_type: scope type_name  */
#line 715 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2838 "parser.c"
    break;

  case 75: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 725 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2848 "parser.c"
    break;

  case 77: /* var_decl: type_name variable_identifier assignment_expression  */
#line 733 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2860 "parser.c"
    break;

  case 78: /* var_decl: type_name variable_identifier  */
#line 739 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2870 "parser.c"
    break;

  case 80: /* optional_description: T_STRING  */
#line 747 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2879 "parser.c"
    break;

  case 89: /* non_empty_parameters: error  */
#line 765 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2887 "parser.c"
    break;

  case 90: /* type_name_optional: type_name  */
#line 769 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2896 "parser.c"
    break;

  case 91: /* type_name_optional: type_name '?'  */
#line 773 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2905 "parser.c"
    break;

  case 92: /* argument_declaration: type_name_optional variable_identifier  */
#line 778 "Parser.y"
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
#line 2920 "parser.c"
    break;

  case 93: /* argument_declaration: T_ELLIPSIS  */
#line 787 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 2930 "parser.c"
    break;

  case 96: /* $@10: %empty  */
#line 796 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2939 "parser.c"
    break;

  case 98: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 801 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2947 "parser.c"
    break;

  case 99: /* annotation_value: T_IDENT  */
#line 803 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2955 "parser.c"
    break;

  case 100: /* annotation_value: T_STRING  */
#line 805 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2963 "parser.c"
    break;

  case 104: /* $@11: %empty  */
#line 814 "Parser.y"
                                         {
					init_native();
				}
#line 2971 "parser.c"
    break;

  case 105: /* native_function_definition: T_NATIVE $@11 macrostart  */
#line 816 "Parser.y"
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
#line 3004 "parser.c"
    break;

  case 106: /* native_function_definition: error  */
#line 843 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 3013 "parser.c"
    break;

  case 107: /* $@12: %empty  */
#line 848 "Parser.y"
                  { init_macroDefinition(); }
#line 3019 "parser.c"
    break;

  case 108: /* macro_definition: $@12 macrostart block  */
#line 849 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 3027 "parser.c"
    break;

  case 112: /* statement: call_expression ';'  */
#line 857 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3033 "parser.c"
    break;

  case 113: /* statement: assignment ';'  */
#line 858 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3039 "parser.c"
    break;

  case 114: /* statement: if_expression  */
#line 859 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3045 "parser.c"
    break;

  case 115: /* statement: while_expression  */
#line 860 "Parser.y"
                                           { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3051 "parser.c"
    break;

  case 116: /* statement: for_loop_expression  */
#line 861 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3057 "parser.c"
    break;

  case 117: /* statement: switch_expression  */
#line 862 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3063 "parser.c"
    break;

  case 122: /* statement: block  */
#line 867 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3069 "parser.c"
    break;

  case 123: /* statement: increment_expression ';'  */
#line 868 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3075 "parser.c"
    break;

  case 126: /* statement: error ';'  */
#line 871 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 3084 "parser.c"
    break;

  case 127: /* assignment: variable_reference assignment_expression  */
#line 876 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 3095 "parser.c"
    break;

  case 128: /* $@13: %empty  */
#line 883 "Parser.y"
                                                      {
				_assignedSlotType = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 3103 "parser.c"
    break;

  case 129: /* assignment: assignment_target '.' T_IDENT $@13 assignment_expression  */
#line 885 "Parser.y"
                                                      {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
				if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-2].ident.s, types_nameFor(_assignedSlotType));
				}
				freeident(&yyvsp[-2].ident);
			}
#line 3115 "parser.c"
    break;

  case 130: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 893 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3123 "parser.c"
    break;

  case 132: /* @14: %empty  */
#line 899 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3132 "parser.c"
    break;

  case 133: /* shorthand_assignment: variable_reference @14 shorthand_assignment_operator expression  */
#line 902 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3141 "parser.c"
    break;

  case 134: /* assignment_target: variable_reference  */
#line 907 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3150 "parser.c"
    break;

  case 135: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 913 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3156 "parser.c"
    break;

  case 136: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 914 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3162 "parser.c"
    break;

  case 137: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 915 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3168 "parser.c"
    break;

  case 138: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 916 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3174 "parser.c"
    break;

  case 139: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 917 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3180 "parser.c"
    break;

  case 140: /* assignment_expression: T_ASSIGN expression  */
#line 919 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3189 "parser.c"
    break;

  case 141: /* expression: binary_expression  */
#line 924 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3198 "parser.c"
    break;

  case 142: /* expression: range_expression  */
#line 928 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3207 "parser.c"
    break;

  case 143: /* $@15: %empty  */
#line 934 "Parser.y"
                                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3213 "parser.c"
    break;

  case 146: /* range_increment: T_DOTDOT binary_expression  */
#line 937 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3219 "parser.c"
    break;

  case 147: /* minusminus_plusplus: T_MINUSMINUS  */
#line 940 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3225 "parser.c"
    break;

  case 148: /* minusminus_plusplus: T_PLUSPLUS  */
#line 941 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3231 "parser.c"
    break;

  case 149: /* increment_expression: variable_reference minusminus_plusplus  */
#line 944 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3240 "parser.c"
    break;

  case 150: /* simple_term: primary_expression  */
#line 949 "Parser.y"
                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3249 "parser.c"
    break;

  case 151: /* simple_term: call_expression  */
#line 953 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3257 "parser.c"
    break;

  case 152: /* simple_term: constructor_expression  */
#line 956 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3265 "parser.c"
    break;

  case 153: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 960 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 3274 "parser.c"
    break;

  case 154: /* type_cast: '(' type_name ')'  */
#line 965 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3283 "parser.c"
    break;

  case 155: /* unary_expression: '!' binary_expression  */
#line 970 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3291 "parser.c"
    break;

  case 156: /* unary_expression: type_cast expression  */
#line 973 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3300 "parser.c"
    break;

  case 157: /* unary_expression: '~' binary_expression  */
#line 977 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = yyvsp[0].ident.type; }
#line 3306 "parser.c"
    break;

  case 158: /* unary_expression: '+' binary_expression  */
#line 978 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3312 "parser.c"
    break;

  case 159: /* unary_expression: '-' binary_expression  */
#line 979 "Parser.y"
                                                { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3321 "parser.c"
    break;

  case 160: /* sub_expression: simple_term  */
#line 984 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3330 "parser.c"
    break;

  case 161: /* sub_expression: '(' binary_expression ')'  */
#line 988 "Parser.y"
                                                    {
				yyval.payload.v = yyvsp[-1].payload.v;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3339 "parser.c"
    break;

  case 162: /* postfix_expression: simple_term  */
#line 994 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3345 "parser.c"
    break;

  case 163: /* postfix_expression: binary_expression '[' expression ']'  */
#line 995 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3355 "parser.c"
    break;

  case 164: /* postfix_expression: binary_expression '.' T_IDENT  */
#line 1001 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3365 "parser.c"
    break;

  case 165: /* binary_expression: postfix_expression  */
#line 1008 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3373 "parser.c"
    break;

  case 166: /* binary_expression: unary_expression  */
#line 1011 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3381 "parser.c"
    break;

  case 167: /* binary_expression: binary_expression '~' binary_expression  */
#line 1014 "Parser.y"
                                                                    { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); 
			}
#line 3390 "parser.c"
    break;

  case 168: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 1018 "Parser.y"
                                                                         { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); 
			}
#line 3399 "parser.c"
    break;

  case 169: /* binary_expression: bit_expression  */
#line 1022 "Parser.y"
                                         { yyval.ident.type = yyvsp[0].ident.type; }
#line 3405 "parser.c"
    break;

  case 170: /* binary_expression: multiplicative_expression  */
#line 1023 "Parser.y"
                                                    { yyval.ident.type = yyvsp[0].ident.type; }
#line 3411 "parser.c"
    break;

  case 171: /* binary_expression: additive_expression  */
#line 1024 "Parser.y"
                                              { yyval.ident.type = yyvsp[0].ident.type; }
#line 3417 "parser.c"
    break;

  case 172: /* binary_expression: equality_expression  */
#line 1025 "Parser.y"
                                              { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3423 "parser.c"
    break;

  case 173: /* binary_expression: relational_expression  */
#line 1026 "Parser.y"
                                                { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3429 "parser.c"
    break;

  case 174: /* binary_expression: shift_expression  */
#line 1027 "Parser.y"
                                           { yyval.ident.type = yyvsp[0].ident.type; }
#line 3435 "parser.c"
    break;

  case 175: /* binary_expression: logical_expression  */
#line 1028 "Parser.y"
                                             { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3441 "parser.c"
    break;

  case 176: /* binary_expression: '(' binary_expression ')'  */
#line 1029 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3447 "parser.c"
    break;

  case 177: /* binary_expression: ternary_expression  */
#line 1030 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3456 "parser.c"
    break;

  case 178: /* binary_expression: variable_reference assignment_expression  */
#line 1034 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3465 "parser.c"
    break;

  case 179: /* @16: %empty  */
#line 1040 "Parser.y"
                                                {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3474 "parser.c"
    break;

  case 180: /* logical_expression: binary_expression T_AND @16 binary_expression  */
#line 1043 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3483 "parser.c"
    break;

  case 181: /* @17: %empty  */
#line 1047 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3492 "parser.c"
    break;

  case 182: /* logical_expression: binary_expression T_OR @17 binary_expression  */
#line 1050 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3501 "parser.c"
    break;

  case 183: /* bit_expression: binary_expression '&' binary_expression  */
#line 1056 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type;
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); 
			}
#line 3510 "parser.c"
    break;

  case 184: /* bit_expression: binary_expression '|' binary_expression  */
#line 1060 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); 
			}
#line 3519 "parser.c"
    break;

  case 185: /* bit_expression: binary_expression '^' binary_expression  */
#line 1064 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); 
			}
#line 3528 "parser.c"
    break;

  case 186: /* relational_expression: binary_expression '<' binary_expression  */
#line 1070 "Parser.y"
                                                                { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3534 "parser.c"
    break;

  case 187: /* relational_expression: binary_expression '>' binary_expression  */
#line 1071 "Parser.y"
                                                                  { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3540 "parser.c"
    break;

  case 188: /* relational_expression: binary_expression T_LE binary_expression  */
#line 1072 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3546 "parser.c"
    break;

  case 189: /* relational_expression: binary_expression T_GE binary_expression  */
#line 1073 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3552 "parser.c"
    break;

  case 190: /* equality_expression: binary_expression T_EQ binary_expression  */
#line 1076 "Parser.y"
                                                                 { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3558 "parser.c"
    break;

  case 191: /* equality_expression: binary_expression T_NE binary_expression  */
#line 1077 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3564 "parser.c"
    break;

  case 192: /* shift_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 1080 "Parser.y"
                                                                                { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3570 "parser.c"
    break;

  case 193: /* shift_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 1081 "Parser.y"
                                                                            { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3576 "parser.c"
    break;

  case 194: /* additive_expression: binary_expression '-' binary_expression  */
#line 1084 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); 
			}
#line 3584 "parser.c"
    break;

  case 195: /* additive_expression: binary_expression '+' binary_expression  */
#line 1087 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3590 "parser.c"
    break;

  case 196: /* multiplicative_expression: binary_expression '/' binary_expression  */
#line 1090 "Parser.y"
                                                                        { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3596 "parser.c"
    break;

  case 197: /* multiplicative_expression: binary_expression T_POWER_TO binary_expression  */
#line 1091 "Parser.y"
                                                                         { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3602 "parser.c"
    break;

  case 198: /* multiplicative_expression: binary_expression '%' binary_expression  */
#line 1092 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3608 "parser.c"
    break;

  case 199: /* multiplicative_expression: binary_expression '*' binary_expression  */
#line 1093 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3617 "parser.c"
    break;

  case 201: /* condition: '(' binary_expression  */
#line 1101 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3625 "parser.c"
    break;

  case 202: /* primary_expression: T_VARIABLE  */
#line 1106 "Parser.y"
                                   {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3634 "parser.c"
    break;

  case 203: /* primary_expression: string  */
#line 1110 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3644 "parser.c"
    break;

  case 204: /* primary_expression: simple_literal  */
#line 1115 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3650 "parser.c"
    break;

  case 205: /* primary_expression: T_IDENT  */
#line 1116 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3661 "parser.c"
    break;

  case 206: /* string: T_STRING  */
#line 1123 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3667 "parser.c"
    break;

  case 207: /* string: string T_STRING  */
#line 1124 "Parser.y"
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
#line 3683 "parser.c"
    break;

  case 208: /* break: T_BREAK opt_num ';'  */
#line 1137 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3689 "parser.c"
    break;

  case 209: /* continue: T_CONTINUE opt_num ';'  */
#line 1139 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3699 "parser.c"
    break;

  case 210: /* return_expression: T_RETURN ';'  */
#line 1146 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3707 "parser.c"
    break;

  case 211: /* return_expression: T_RETURN expression ';'  */
#line 1149 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3715 "parser.c"
    break;

  case 212: /* opt_num: %empty  */
#line 1153 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3721 "parser.c"
    break;

  case 213: /* opt_num: T_NUM  */
#line 1154 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3727 "parser.c"
    break;

  case 218: /* case_selector: T_DEFAULT ':'  */
#line 1163 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3735 "parser.c"
    break;

  case 219: /* case_condition: integer_literal  */
#line 1168 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3743 "parser.c"
    break;

  case 220: /* case_condition: T_STRING  */
#line 1171 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3751 "parser.c"
    break;

  case 221: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1174 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3759 "parser.c"
    break;

  case 222: /* label: T_IDENT ':'  */
#line 1178 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3768 "parser.c"
    break;

  case 223: /* goto_expression: T_GOTO T_IDENT  */
#line 1184 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3777 "parser.c"
    break;

  case 224: /* $@18: %empty  */
#line 1191 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3787 "parser.c"
    break;

  case 225: /* switch_expression: T_SWITCH '(' expression ')' $@18 '{' case_clauses '}'  */
#line 1197 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3800 "parser.c"
    break;

  case 226: /* $@19: %empty  */
#line 1207 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3809 "parser.c"
    break;

  case 227: /* for_loop_expression: T_FOR for_clause $@19 local_block  */
#line 1210 "Parser.y"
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
#line 3826 "parser.c"
    break;

  case 230: /* $@20: %empty  */
#line 1226 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3834 "parser.c"
    break;

  case 231: /* $@21: %empty  */
#line 1228 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3842 "parser.c"
    break;

  case 232: /* $@22: %empty  */
#line 1230 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3851 "parser.c"
    break;

  case 233: /* for_to_clause: '(' opt_for_initializer $@20 ';' binary_expression ';' $@21 for_increment $@22 ')'  */
#line 1233 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3859 "parser.c"
    break;

  case 235: /* $@23: %empty  */
#line 1238 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3867 "parser.c"
    break;

  case 236: /* opt_for_initializer: type_name variable_identifier $@23 assignment_expression  */
#line 1240 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3875 "parser.c"
    break;

  case 237: /* for_clause: for_to_clause  */
#line 1244 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3883 "parser.c"
    break;

  case 238: /* for_clause: in_clause  */
#line 1247 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3891 "parser.c"
    break;

  case 239: /* for_clause: error  */
#line 1250 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3902 "parser.c"
    break;

  case 240: /* in_clause_begin: type_name variable_identifier  */
#line 1257 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3915 "parser.c"
    break;

  case 241: /* in_clause_begin: T_VARIABLE  */
#line 1266 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3929 "parser.c"
    break;

  case 242: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1276 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3942 "parser.c"
    break;

  case 243: /* $@24: %empty  */
#line 1286 "Parser.y"
                                {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3950 "parser.c"
    break;

  case 244: /* $@25: %empty  */
#line 1288 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3959 "parser.c"
    break;

  case 245: /* while_expression: T_WHILE $@24 condition $@25 local_block  */
#line 1291 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3971 "parser.c"
    break;

  case 249: /* $@26: %empty  */
#line 1307 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 3980 "parser.c"
    break;

  case 250: /* $@27: %empty  */
#line 1310 "Parser.y"
                                      {
				_iflevel--;
			}
#line 3988 "parser.c"
    break;

  case 251: /* if_expression: T_IF condition $@26 local_block $@27 else_clause  */
#line 1312 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3997 "parser.c"
    break;

  case 252: /* $@28: %empty  */
#line 1317 "Parser.y"
                                   {
				if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor(yyvsp[0].ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			}
#line 4010 "parser.c"
    break;

  case 253: /* $@29: %empty  */
#line 1324 "Parser.y"
                                             {
				_iflevel--;
			}
#line 4018 "parser.c"
    break;

  case 254: /* $@30: %empty  */
#line 1326 "Parser.y"
                              {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			}
#line 4027 "parser.c"
    break;

  case 255: /* ternary_expression: sub_expression $@28 '?' sub_expression $@29 ':' $@30 sub_expression  */
#line 1329 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4038 "parser.c"
    break;

  case 256: /* else_clause: %empty  */
#line 1336 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4047 "parser.c"
    break;

  case 257: /* $@31: %empty  */
#line 1340 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4057 "parser.c"
    break;

  case 262: /* closing_paren: error  */
#line 1351 "Parser.y"
                                {
				yyerror("Missing closing parenthesis )");
				yyerrok;
			}
#line 4066 "parser.c"
    break;

  case 263: /* @32: %empty  */
#line 1356 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 4078 "parser.c"
    break;

  case 264: /* call_expression: T_FUNC '(' @32 parameter_list closing_paren  */
#line 1362 "Parser.y"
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
#line 4099 "parser.c"
    break;

  case 265: /* @33: %empty  */
#line 1378 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 4110 "parser.c"
    break;

  case 266: /* call_expression: function_id_or_pointer '(' @33 parameter_list closing_paren  */
#line 1383 "Parser.y"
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
#line 4126 "parser.c"
    break;

  case 267: /* call_expression: array_constructor  */
#line 1394 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 4134 "parser.c"
    break;

  case 268: /* call_expression: map_constructor  */
#line 1397 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 4142 "parser.c"
    break;

  case 269: /* @34: %empty  */
#line 1401 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 4152 "parser.c"
    break;

  case 270: /* array_constructor: '[' @34 parameter_list ']'  */
#line 1405 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 4162 "parser.c"
    break;

  case 271: /* @35: %empty  */
#line 1411 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 4172 "parser.c"
    break;

  case 272: /* map_constructor: '{' @35 map_associates '}'  */
#line 1415 "Parser.y"
                             {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 4182 "parser.c"
    break;

  case 275: /* @36: %empty  */
#line 1427 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 4193 "parser.c"
    break;

  case 277: /* function_id_or_pointer: '*' variable_reference  */
#line 1435 "Parser.y"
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
#line 4208 "parser.c"
    break;

  case 278: /* function_id_or_pointer: T_IDENT  */
#line 1446 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 4218 "parser.c"
    break;

  case 279: /* parameter: expression  */
#line 1452 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4224 "parser.c"
    break;

  case 280: /* parameter: T_ELLIPSIS expression  */
#line 1453 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4233 "parser.c"
    break;

  case 281: /* type_name: T_TYPE_IDENTIFIER  */
#line 1458 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4242 "parser.c"
    break;

  case 282: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1462 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4251 "parser.c"
    break;

  case 284: /* array_size: '[' T_NUM ']'  */
#line 1468 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4259 "parser.c"
    break;

  case 285: /* boolean_literal: T_TRUE  */
#line 1472 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4268 "parser.c"
    break;

  case 286: /* boolean_literal: T_FALSE  */
#line 1475 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4277 "parser.c"
    break;

  case 287: /* null_literal: T_NULL  */
#line 1480 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4286 "parser.c"
    break;

  case 288: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1485 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4295 "parser.c"
    break;

  case 289: /* integer_literal: T_NUM  */
#line 1490 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4304 "parser.c"
    break;

  case 290: /* character_literal: T_CHARACTER  */
#line 1495 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4314 "parser.c"
    break;

  case 291: /* simple_literal: integer_literal  */
#line 1501 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4327 "parser.c"
    break;

  case 292: /* simple_literal: float_literal  */
#line 1509 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4340 "parser.c"
    break;

  case 293: /* simple_literal: character_literal  */
#line 1517 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4353 "parser.c"
    break;

  case 294: /* simple_literal: null_literal  */
#line 1525 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4366 "parser.c"
    break;

  case 295: /* simple_literal: boolean_literal  */
#line 1533 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4379 "parser.c"
    break;


#line 4383 "parser.c"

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

#line 1541 "Parser.y"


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

