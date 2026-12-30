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

static void parser_finalizeMacroDefinition(YYSTYPE *pYyval) {
	char* pszMacroName = pYyval->ident.s;
	bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lreturnid,0);
	bytecode_destroyAutoLabelNamePrefix(lreturnid,0);
	if (_compilerConfiguration->cb_insertNewMacro) {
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


#line 530 "parser.c"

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
  YYSYMBOL_optional_default_arg_value = 129, /* optional_default_arg_value  */
  YYSYMBOL_annotations = 130,              /* annotations  */
  YYSYMBOL_annotation = 131,               /* annotation  */
  YYSYMBOL_132_10 = 132,                   /* $@10  */
  YYSYMBOL_annotation_value = 133,         /* annotation_value  */
  YYSYMBOL_annotation_values = 134,        /* annotation_values  */
  YYSYMBOL_native_function_definition = 135, /* native_function_definition  */
  YYSYMBOL_136_11 = 136,                   /* $@11  */
  YYSYMBOL_macro_definition = 137,         /* macro_definition  */
  YYSYMBOL_138_12 = 138,                   /* $@12  */
  YYSYMBOL_var_decls = 139,                /* var_decls  */
  YYSYMBOL_statement = 140,                /* statement  */
  YYSYMBOL_assignment = 141,               /* assignment  */
  YYSYMBOL_142_13 = 142,                   /* $@13  */
  YYSYMBOL_shorthand_assignment = 143,     /* shorthand_assignment  */
  YYSYMBOL_144_14 = 144,                   /* @14  */
  YYSYMBOL_assignment_target = 145,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 146, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 147,    /* assignment_expression  */
  YYSYMBOL_expression = 148,               /* expression  */
  YYSYMBOL_range_expression = 149,         /* range_expression  */
  YYSYMBOL_150_15 = 150,                   /* $@15  */
  YYSYMBOL_range_increment = 151,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 152,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 153,     /* increment_expression  */
  YYSYMBOL_simple_term = 154,              /* simple_term  */
  YYSYMBOL_constructor_expression = 155,   /* constructor_expression  */
  YYSYMBOL_type_cast = 156,                /* type_cast  */
  YYSYMBOL_unary_expression = 157,         /* unary_expression  */
  YYSYMBOL_sub_expression = 158,           /* sub_expression  */
  YYSYMBOL_postfix_expression = 159,       /* postfix_expression  */
  YYSYMBOL_binary_expression = 160,        /* binary_expression  */
  YYSYMBOL_logical_expression = 161,       /* logical_expression  */
  YYSYMBOL_162_16 = 162,                   /* @16  */
  YYSYMBOL_163_17 = 163,                   /* @17  */
  YYSYMBOL_bit_expression = 164,           /* bit_expression  */
  YYSYMBOL_relational_expression = 165,    /* relational_expression  */
  YYSYMBOL_equality_expression = 166,      /* equality_expression  */
  YYSYMBOL_shift_expression = 167,         /* shift_expression  */
  YYSYMBOL_additive_expression = 168,      /* additive_expression  */
  YYSYMBOL_multiplicative_expression = 169, /* multiplicative_expression  */
  YYSYMBOL_condition = 170,                /* condition  */
  YYSYMBOL_primary_expression = 171,       /* primary_expression  */
  YYSYMBOL_string = 172,                   /* string  */
  YYSYMBOL_break = 173,                    /* break  */
  YYSYMBOL_continue = 174,                 /* continue  */
  YYSYMBOL_return_expression = 175,        /* return_expression  */
  YYSYMBOL_opt_num = 176,                  /* opt_num  */
  YYSYMBOL_case_clauses = 177,             /* case_clauses  */
  YYSYMBOL_case_clause = 178,              /* case_clause  */
  YYSYMBOL_case_selector = 179,            /* case_selector  */
  YYSYMBOL_case_condition = 180,           /* case_condition  */
  YYSYMBOL_label = 181,                    /* label  */
  YYSYMBOL_goto_expression = 182,          /* goto_expression  */
  YYSYMBOL_switch_expression = 183,        /* switch_expression  */
  YYSYMBOL_184_18 = 184,                   /* $@18  */
  YYSYMBOL_for_loop_expression = 185,      /* for_loop_expression  */
  YYSYMBOL_186_19 = 186,                   /* $@19  */
  YYSYMBOL_for_increment = 187,            /* for_increment  */
  YYSYMBOL_for_to_clause = 188,            /* for_to_clause  */
  YYSYMBOL_189_20 = 189,                   /* $@20  */
  YYSYMBOL_190_21 = 190,                   /* $@21  */
  YYSYMBOL_191_22 = 191,                   /* $@22  */
  YYSYMBOL_opt_for_initializer = 192,      /* opt_for_initializer  */
  YYSYMBOL_193_23 = 193,                   /* $@23  */
  YYSYMBOL_for_clause = 194,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 195,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 196,                /* in_clause  */
  YYSYMBOL_while_expression = 197,         /* while_expression  */
  YYSYMBOL_198_24 = 198,                   /* $@24  */
  YYSYMBOL_199_25 = 199,                   /* $@25  */
  YYSYMBOL_local_block = 200,              /* local_block  */
  YYSYMBOL_block = 201,                    /* block  */
  YYSYMBOL_if_expression = 202,            /* if_expression  */
  YYSYMBOL_203_26 = 203,                   /* $@26  */
  YYSYMBOL_204_27 = 204,                   /* $@27  */
  YYSYMBOL_ternary_expression = 205,       /* ternary_expression  */
  YYSYMBOL_206_28 = 206,                   /* $@28  */
  YYSYMBOL_207_29 = 207,                   /* $@29  */
  YYSYMBOL_208_30 = 208,                   /* $@30  */
  YYSYMBOL_else_clause = 209,              /* else_clause  */
  YYSYMBOL_210_31 = 210,                   /* $@31  */
  YYSYMBOL_stmntlist = 211,                /* stmntlist  */
  YYSYMBOL_closing_paren = 212,            /* closing_paren  */
  YYSYMBOL_call_expression = 213,          /* call_expression  */
  YYSYMBOL_214_32 = 214,                   /* @32  */
  YYSYMBOL_215_33 = 215,                   /* @33  */
  YYSYMBOL_array_constructor = 216,        /* array_constructor  */
  YYSYMBOL_217_34 = 217,                   /* @34  */
  YYSYMBOL_map_constructor = 218,          /* map_constructor  */
  YYSYMBOL_219_35 = 219,                   /* @35  */
  YYSYMBOL_map_associates = 220,           /* map_associates  */
  YYSYMBOL_map_associate = 221,            /* map_associate  */
  YYSYMBOL_222_36 = 222,                   /* @36  */
  YYSYMBOL_function_id_or_pointer = 223,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 224,                /* parameter  */
  YYSYMBOL_type_name = 225,                /* type_name  */
  YYSYMBOL_array_size = 226,               /* array_size  */
  YYSYMBOL_boolean_literal = 227,          /* boolean_literal  */
  YYSYMBOL_null_literal = 228,             /* null_literal  */
  YYSYMBOL_float_literal = 229,            /* float_literal  */
  YYSYMBOL_integer_literal = 230,          /* integer_literal  */
  YYSYMBOL_character_literal = 231,        /* character_literal  */
  YYSYMBOL_simple_literal = 232            /* simple_literal  */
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
#define YYLAST   935

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  79
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  154
/* YYNRULES -- Number of rules.  */
#define YYNRULES  297
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  470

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
       0,   487,   487,   490,   495,   487,   501,   502,   508,   509,
     512,   515,   523,   524,   526,   534,   535,   536,   537,   538,
     540,   541,   542,   543,   545,   545,   547,   547,   549,   549,
     551,   555,   559,   559,   561,   564,   568,   569,   571,   575,
     576,   578,   579,   581,   585,   588,   592,   595,   598,   601,
     604,   607,   610,   615,   618,   622,   623,   627,   630,   631,
     633,   633,   633,   648,   651,   657,   662,   668,   674,   680,
     683,   692,   695,   701,   710,   719,   727,   729,   735,   741,
     743,   748,   749,   752,   754,   756,   757,   759,   760,   761,
     765,   769,   774,   790,   796,   802,   807,   808,   810,   810,
     815,   817,   819,   823,   824,   825,   828,   828,   856,   861,
     861,   866,   867,   869,   870,   871,   872,   873,   874,   875,
     876,   877,   878,   879,   880,   881,   882,   883,   884,   889,
     896,   896,   906,   909,   912,   912,   920,   926,   927,   928,
     929,   930,   932,   937,   941,   947,   947,   949,   950,   953,
     954,   957,   962,   966,   969,   973,   978,   983,   986,   990,
     991,   992,   997,  1001,  1007,  1008,  1014,  1021,  1024,  1027,
    1031,  1035,  1036,  1037,  1038,  1039,  1040,  1041,  1042,  1043,
    1047,  1053,  1053,  1060,  1060,  1069,  1073,  1077,  1083,  1084,
    1085,  1086,  1089,  1090,  1093,  1094,  1097,  1100,  1103,  1104,
    1105,  1106,  1113,  1114,  1119,  1123,  1128,  1129,  1136,  1137,
    1149,  1152,  1159,  1162,  1166,  1167,  1169,  1170,  1172,  1174,
    1176,  1181,  1184,  1187,  1191,  1197,  1204,  1203,  1220,  1220,
    1236,  1237,  1239,  1241,  1243,  1239,  1250,  1251,  1251,  1257,
    1260,  1263,  1270,  1279,  1289,  1299,  1301,  1299,  1313,  1315,
    1317,  1320,  1323,  1320,  1330,  1337,  1339,  1330,  1349,  1353,
    1353,  1360,  1361,  1363,  1364,  1369,  1369,  1391,  1391,  1407,
    1410,  1414,  1414,  1424,  1424,  1435,  1437,  1440,  1440,  1448,
    1459,  1465,  1466,  1471,  1475,  1480,  1481,  1485,  1488,  1493,
    1498,  1503,  1508,  1514,  1522,  1530,  1538,  1546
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
  "type_name_optional", "argument_declaration",
  "optional_default_arg_value", "annotations", "annotation", "$@10",
  "annotation_value", "annotation_values", "native_function_definition",
  "$@11", "macro_definition", "$@12", "var_decls", "statement",
  "assignment", "$@13", "shorthand_assignment", "@14", "assignment_target",
  "shorthand_assignment_operator", "assignment_expression", "expression",
  "range_expression", "$@15", "range_increment", "minusminus_plusplus",
  "increment_expression", "simple_term", "constructor_expression",
  "type_cast", "unary_expression", "sub_expression", "postfix_expression",
  "binary_expression", "logical_expression", "@16", "@17",
  "bit_expression", "relational_expression", "equality_expression",
  "shift_expression", "additive_expression", "multiplicative_expression",
  "condition", "primary_expression", "string", "break", "continue",
  "return_expression", "opt_num", "case_clauses", "case_clause",
  "case_selector", "case_condition", "label", "goto_expression",
  "switch_expression", "$@18", "for_loop_expression", "$@19",
  "for_increment", "for_to_clause", "$@20", "$@21", "$@22",
  "opt_for_initializer", "$@23", "for_clause", "in_clause_begin",
  "in_clause", "while_expression", "$@24", "$@25", "local_block", "block",
  "if_expression", "$@26", "$@27", "ternary_expression", "$@28", "$@29",
  "$@30", "else_clause", "$@31", "stmntlist", "closing_paren",
  "call_expression", "@32", "@33", "array_constructor", "@34",
  "map_constructor", "@35", "map_associates", "map_associate", "@36",
  "function_id_or_pointer", "parameter", "type_name", "array_size",
  "boolean_literal", "null_literal", "float_literal", "integer_literal",
  "character_literal", "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-379)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-281)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -379,    29,    65,  -379,    60,  -379,   -28,   137,  -379,   111,
    -379,  -379,    36,   131,  -379,    21,  -379,  -379,  -379,    79,
     167,   125,   129,    33,   175,  -379,  -379,  -379,   132,  -379,
    -379,  -379,  -379,   167,   147,   138,  -379,    16,    79,  -379,
     171,  -379,    16,  -379,  -379,  -379,  -379,   178,  -379,   174,
     180,   123,  -379,   -16,  -379,    47,  -379,  -379,  -379,  -379,
    -379,   206,  -379,    99,     0,  -379,   210,   245,  -379,   243,
     167,  -379,  -379,  -379,   123,   167,   214,  -379,   194,   188,
    -379,   218,  -379,   191,  -379,   563,  -379,    97,   106,  -379,
     226,   212,  -379,   213,   215,   167,    16,  -379,  -379,   264,
      47,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
    -379,  -379,  -379,  -379,  -379,  -379,  -379,   245,  -379,   271,
     -22,  -379,   216,   242,   563,   563,   563,   563,    20,  -379,
    -379,   470,   210,  -379,  -379,   217,  -379,   563,  -379,  -379,
    -379,   622,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
     270,  -379,  -379,  -379,  -379,   220,  -379,  -379,  -379,  -379,
    -379,   221,    39,  -379,   123,   243,   123,  -379,   222,  -379,
    -379,  -379,   228,   227,  -379,   841,   866,   -18,   -18,  -379,
    -379,  -379,   101,   281,   678,   229,  -379,  -379,   230,   563,
     563,   563,   563,   563,   563,  -379,  -379,   563,   563,   563,
     563,   563,   563,   563,   563,   563,   563,   563,   563,   563,
     563,   563,   287,  -379,  -379,   143,  -379,  -379,    39,    39,
     140,  -379,  -379,  -379,  -379,  -379,  -379,   232,   190,  -379,
     563,   231,   237,  -379,  -379,   233,    95,  -379,   238,  -379,
     594,   791,   866,   866,   866,   211,   211,   563,   563,   586,
     586,   105,   841,   841,   841,   866,   586,   586,   -18,   -18,
     105,   105,   105,   236,  -379,   190,  -379,   240,   244,    16,
    -379,   246,  -379,   113,    39,    39,    39,    39,    39,   392,
    -379,    17,  -379,  -379,   501,  -379,  -379,   281,   247,  -379,
     563,  -379,  -379,   290,   816,   816,  -379,    17,   309,   143,
     277,  -379,  -379,   162,   162,   130,  -379,  -379,   260,    19,
      26,   258,  -379,   318,   263,   321,   321,   532,  -379,   320,
      87,   280,   304,   282,  -379,   161,   283,  -379,  -379,  -379,
    -379,   285,  -379,  -379,  -379,  -379,  -379,   268,   288,  -379,
    -379,  -379,  -379,   200,  -379,   707,   273,   563,  -379,  -379,
    -379,  -379,  -379,   218,  -379,  -379,  -379,    14,  -379,  -379,
    -379,  -379,   563,  -379,   258,  -379,   563,  -379,   289,   291,
    -379,   293,  -379,  -379,   114,  -379,  -379,  -379,  -379,  -379,
    -379,   563,   325,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
    -379,  -379,  -379,  -379,  -379,   279,    16,   436,   736,   436,
    -379,   295,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
     563,   647,  -379,   594,   296,   563,   300,   348,  -379,  -379,
    -379,  -379,   436,  -379,  -379,   210,   210,  -379,   563,   306,
     210,   299,   330,  -379,   294,  -379,  -379,   765,  -379,  -379,
    -379,  -379,  -379,   192,  -379,   436,   181,   305,   310,   192,
     304,    20,  -379,   342,  -379,   307,  -379,  -379,  -379,  -379,
    -379,   219,  -379,  -379,  -379,   367,  -379,   312,  -379,  -379
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    10,     1,     0,    12,     0,     3,    11,     0,
      15,    13,     0,     4,    14,    32,    98,    56,    60,     6,
       0,     0,     0,     0,    96,    26,    24,    28,     0,    21,
      20,    22,    23,     0,     0,    57,    58,     0,     6,     8,
     283,    76,     0,    17,    18,   108,   106,     0,    97,     0,
       0,     0,    19,     0,    34,   103,    60,    65,    67,    68,
      66,     0,     7,    96,     0,   284,    78,    55,    16,    39,
       0,    31,    30,    29,     0,     0,   101,   102,   104,     0,
      59,     0,   109,     0,   285,     0,    77,     0,     0,   107,
      53,     0,    40,    41,     0,    36,     0,    33,    35,     0,
     103,    99,   291,   290,    64,   292,   287,   288,   289,    61,
     297,   296,   294,   293,   295,    63,     9,    55,   286,     0,
     207,   208,     0,   204,     0,     0,     0,     0,     0,   271,
     273,     0,     0,   142,   144,   164,   154,     0,   168,   254,
     167,   143,   177,   171,   175,   174,   176,   173,   172,   152,
     205,   179,   153,   269,   270,     0,   206,    73,    74,    71,
      72,     0,     0,    43,     0,     0,     0,    37,     0,   100,
     105,    62,     0,     0,   265,   157,   159,   160,   161,    70,
      69,   279,     0,     0,     0,     0,   180,   158,     0,     0,
       0,     0,     0,     0,     0,   183,   181,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   209,   267,    81,    45,    44,     0,     0,
      54,    27,    42,    25,    38,   111,   110,     0,     0,    89,
       0,     0,    86,   281,    87,     0,     0,   275,   178,   156,
       0,   145,   170,   193,   192,   194,   195,     0,     0,   190,
     191,   199,   185,   186,   187,   169,   188,   189,   197,   196,
     201,   198,   200,     0,   166,     0,    93,     0,    82,     0,
      83,    90,    46,     0,     0,     0,     0,     0,     0,     0,
     155,     0,   282,   272,     0,   277,   274,     0,   207,   204,
       0,   162,   255,   147,   184,   182,   165,     0,    79,     0,
      94,    91,    52,    47,    51,    49,    48,    50,     0,     0,
      70,     0,   245,     0,     0,   214,   214,     0,   113,   111,
     134,   127,     0,     0,   133,     0,     0,   120,   121,   122,
     126,     0,   119,   118,   117,   124,   116,     0,     0,   264,
     263,   266,    88,     0,   276,     0,     0,     0,   146,   268,
      80,    75,    84,     0,    92,   128,   241,   236,   239,   228,
     240,   224,     0,   251,     0,   225,     0,   215,     0,     0,
     212,     0,   150,   149,     0,   129,   151,   112,   127,   262,
     115,     0,     0,   125,   123,   250,   114,   207,   278,   163,
     256,   148,    95,   243,   232,     0,     0,     0,   203,     0,
     246,     0,   210,   211,   213,   140,   141,   137,   138,   139,
       0,     0,   130,     0,     0,     0,   237,     0,   248,   229,
     202,   252,     0,   226,   135,     0,     0,   257,     0,     0,
       0,     0,   258,   247,     0,   132,   131,     0,   244,   238,
     249,   259,   253,   216,   233,     0,     0,     0,     0,   216,
       0,     0,   260,   291,   222,     0,   221,   220,   227,   217,
     218,   134,   231,   230,   234,     0,   219,     0,   223,   235
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -379,  -379,  -379,  -379,  -379,   350,  -379,  -379,  -379,  -379,
    -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,   -59,  -379,
    -379,  -379,   301,  -379,  -379,   234,  -379,  -180,  -379,   381,
    -379,  -379,   339,  -379,  -379,    44,   -42,  -126,  -379,  -379,
     284,  -379,    -9,  -379,  -379,  -379,  -203,  -379,  -379,   103,
    -379,    -2,  -379,  -379,  -379,   298,  -379,  -379,  -379,  -379,
    -379,  -378,  -379,  -379,   -48,  -379,  -379,  -379,  -128,   -84,
    -379,  -379,  -379,  -379,   -47,  -230,  -379,  -379,  -379,  -227,
    -379,  -119,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
    -379,    41,    64,  -379,  -379,  -379,  -379,    93,   -39,  -379,
    -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
    -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
    -379,  -376,   239,  -379,  -379,  -379,  -379,  -379,  -379,  -379,
    -379,  -379,  -308,   115,  -263,  -379,  -379,  -379,  -379,  -379,
    -379,  -379,   127,  -379,  -379,   141,   -30,  -379,  -379,  -379,
    -379,   -31,  -379,   -72
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    39,    63,     5,     7,    11,
      13,    28,    29,    50,    30,    49,    31,    51,    73,    32,
      33,    53,    94,    95,    91,    92,    93,   220,   163,    87,
      21,    35,    36,    37,   171,   109,    61,   132,   161,    88,
      89,    22,   378,   351,   267,   268,   231,   232,   269,   270,
     354,    23,    24,    34,    78,    79,    47,    67,   116,   117,
     279,   322,   323,   426,   324,   374,   325,   410,    86,   233,
     134,   293,   348,   376,   326,   135,   136,   137,   138,   139,
     140,   141,   142,   248,   247,   143,   144,   145,   146,   147,
     148,   363,   149,   150,   327,   328,   329,   368,   448,   449,
     450,   455,   330,   331,   332,   434,   333,   397,   464,   358,
     414,   451,   467,   394,   430,   359,   395,   360,   334,   364,
     422,   419,   335,   336,   399,   432,   151,   188,   346,   413,
     442,   445,   337,   341,   152,   228,   265,   153,   182,   154,
     183,   236,   237,   343,   155,   234,    42,    65,   110,   111,
     112,   113,   114,   156
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      66,   133,   181,    54,   186,   175,   176,   177,   178,   115,
     291,    41,   184,   292,   379,    97,   338,    83,   339,   418,
     356,   418,    48,   421,   -70,   281,    25,    26,    40,     3,
      74,    27,    57,    58,    45,    59,   179,   199,   272,   273,
      96,    75,     8,    46,   418,    98,   433,   208,   209,   210,
     211,   212,  -280,   187,   168,   216,   217,   158,   393,   338,
      60,    82,   297,    76,   180,    96,    77,   418,     4,   452,
     241,   242,   243,   244,   245,   246,     6,    84,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,   262,   340,   357,   303,   304,   305,   306,   307,    -5,
    -280,   185,   229,   218,   361,   221,    14,   223,    16,   431,
     157,    40,   119,   219,   372,   373,   230,   120,   102,   103,
     121,   105,   159,   106,   107,   108,   122,   263,   294,   295,
      12,   160,   -96,    85,   338,    15,   338,    71,    38,    72,
      16,   -96,   460,    17,     9,   123,   282,   405,   406,   407,
     408,   409,    18,   320,   338,  -136,  -136,    40,   266,   338,
     124,   125,   274,   275,   126,   127,   128,   286,   287,   129,
     276,   345,   130,   211,   212,   131,   277,   278,   -85,   274,
     275,    40,   338,   291,    16,   271,   427,   338,   302,   274,
     275,   229,   375,   277,   278,    43,   320,   276,   453,    44,
     454,   119,    52,   277,   278,   230,   120,   102,   103,   121,
     105,    56,   106,   107,   108,   122,   387,   102,   103,   121,
     105,    55,   106,   107,   108,   277,   278,   300,   391,   381,
     382,   446,   447,   371,   123,   102,   103,   104,   105,    64,
     106,   107,   108,   398,   289,    69,   372,   373,    68,   124,
     125,    70,    81,   126,   127,   128,    85,    17,   129,    90,
      99,   130,   411,   101,   131,   -85,   199,   100,   118,   271,
     321,   320,   162,   320,   206,   207,   208,   209,   210,   211,
     212,   115,   401,   169,   164,   173,   165,   166,   -69,   213,
     174,   320,   224,  -162,   214,   215,   320,   435,   436,   225,
     235,   227,   439,   264,   239,   308,   240,   280,   283,   437,
     284,   285,   309,   296,  -163,   298,   347,   299,    40,   320,
     310,  -280,   301,   353,   320,   461,   424,   396,   350,   122,
     355,   429,   362,   311,   365,   312,   313,   366,   367,  -273,
     385,   412,   314,  -261,  -261,   315,   316,   317,   180,   308,
     377,   390,   380,   383,   416,   384,   309,   415,   386,   402,
     441,   403,    40,   404,   310,   443,   428,  -273,   465,   128,
     423,   440,   129,   122,   318,   319,  -261,   311,  -242,   312,
     313,   438,   458,   457,   468,   466,   314,   469,    62,   315,
     316,   317,   180,   308,    20,    80,   167,   392,   170,   222,
     309,   172,   352,   462,   463,   400,    40,   388,   310,   369,
     459,   226,   349,   128,   344,   456,   129,   122,   318,   319,
    -111,   311,     0,   312,   313,   342,     0,     0,     0,     0,
     314,     0,     0,   315,   316,   317,   180,   308,     0,     0,
       0,     0,     0,     0,   309,     0,     0,     0,     0,     0,
      40,     0,   310,     0,     0,     0,     0,   128,     0,     0,
     129,   122,   318,   319,  -261,   311,     0,   312,   313,     0,
       0,     0,     0,     0,   314,     0,     0,   315,   316,   317,
     180,   119,     0,     0,    40,     0,   120,   102,   103,   121,
     105,     0,   106,   107,   108,   122,     0,     0,     0,     0,
       0,   128,     0,     0,   129,     0,   318,   417,     0,     0,
       0,     0,   119,     0,   123,     0,   230,   120,   102,   103,
     121,   105,     0,   106,   107,   108,   122,     0,     0,   124,
     125,     0,     0,   126,   127,   128,     0,     0,   129,     0,
       0,   130,     0,   119,   131,   123,     0,     0,   120,   102,
     103,   121,   105,     0,   106,   107,   108,   122,     0,     0,
     124,   125,     0,     0,   126,   127,   128,     0,     0,   129,
       0,     0,   130,     0,   119,   131,   123,     0,     0,   120,
     102,   103,   121,   105,     0,   106,   107,   108,   122,     0,
       0,   124,   125,     0,     0,   126,   127,   128,     0,     0,
     129,     0,   370,   130,     0,   119,   131,   123,     0,     0,
     288,   102,   103,   121,   105,     0,   106,   107,   108,   122,
       0,     0,   124,   125,     0,     0,   126,   127,   128,     0,
       0,   129,     0,     0,   130,   193,   194,   131,   289,     0,
       0,   199,     0,     0,     0,     0,     0,     0,   189,   206,
     207,   208,   209,   210,   211,   212,     0,     0,     0,   128,
       0,     0,   129,     0,     0,   130,     0,   190,   290,   191,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,     0,   203,   204,   205,   206,   207,   208,   209,   210,
     211,   212,   190,     0,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,     0,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,     0,     0,     0,
       0,     0,     0,   190,   425,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,     0,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,     0,     0,
       0,     0,   190,   238,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,     0,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,     0,     0,     0,
       0,   190,   389,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,     0,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,     0,     0,     0,     0,
     190,   420,   191,   192,   193,   194,   195,   196,   197,   198,
     199,   200,   201,   202,     0,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   444,   190,     0,   191,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
       0,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   190,     0,   191,   192,   193,   194,     0,     0,   197,
     198,   199,   200,   201,   202,     0,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   190,     0,   191,   192,
     193,   194,     0,     0,   197,   198,   199,     0,     0,     0,
       0,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,  -281,     0,  -281,  -281,   193,   194,     0,     0,   197,
     198,   199,     0,     0,     0,     0,  -281,   204,   205,   206,
     207,   208,   209,   210,   211,   212
};

static const yytype_int16 yycheck[] =
{
      42,    85,   128,    33,   132,   124,   125,   126,   127,    81,
     240,    20,   131,   240,   322,    74,   279,    17,     1,   397,
       1,   399,    24,   399,    46,   228,     5,     6,    14,     0,
      46,    10,    16,    17,     1,    19,    16,    55,   218,   219,
      70,    57,    70,    10,   422,    75,   422,    65,    66,    67,
      68,    69,    74,   137,    96,    16,    17,    87,    44,   322,
      44,    63,   265,    16,    44,    95,    19,   445,     3,   445,
     189,   190,   191,   192,   193,   194,    16,    77,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   207,   208,
     209,   210,    75,    74,   274,   275,   276,   277,   278,     0,
      74,   131,     1,    64,    78,   164,    70,   166,     9,   417,
      13,    14,    11,    74,    27,    28,    15,    16,    17,    18,
      19,    20,    16,    22,    23,    24,    25,   211,   247,   248,
      19,    25,     1,    46,   397,     4,   399,    14,    59,    16,
       9,    10,   450,    12,     7,    44,   230,    33,    34,    35,
      36,    37,    21,   279,   417,    68,    69,    14,    15,   422,
      59,    60,    49,    50,    63,    64,    65,    72,    73,    68,
      57,   290,    71,    68,    69,    74,    63,    64,    77,    49,
      50,    14,   445,   413,     9,   215,   413,   450,    75,    49,
      50,     1,   320,    63,    64,    70,   322,    57,    17,    70,
      19,    11,    70,    63,    64,    15,    16,    17,    18,    19,
      20,    73,    22,    23,    24,    25,    16,    17,    18,    19,
      20,    74,    22,    23,    24,    63,    64,   269,   347,    68,
      69,    39,    40,   317,    44,    17,    18,    19,    20,    68,
      22,    23,    24,   362,    44,    71,    27,    28,    70,    59,
      60,    71,    46,    63,    64,    65,    46,    12,    68,    16,
      46,    71,   381,    75,    74,    75,    55,    73,    77,   299,
     279,   397,    46,   399,    63,    64,    65,    66,    67,    68,
      69,   353,   366,    19,    72,    14,    73,    72,    46,    19,
      74,   417,    70,    76,    74,    74,   422,   425,   426,    71,
      19,    74,   430,    16,    75,     1,    76,    75,    77,   428,
      73,    78,     8,    77,    76,    75,    26,    73,    14,   445,
      16,    74,    76,    46,   450,   451,   410,   357,    19,    25,
      70,   415,    74,    29,    16,    31,    32,    74,    17,    19,
      72,    16,    38,    39,    40,    41,    42,    43,    44,     1,
      70,    78,    70,    70,   396,    70,     8,    78,    70,    70,
      30,    70,    14,    70,    16,    71,    70,    19,    26,    65,
      75,    72,    68,    25,    70,    71,    72,    29,    78,    31,
      32,    75,    72,    78,    17,    78,    38,    75,    38,    41,
      42,    43,    44,     1,    13,    56,    95,   353,   100,   165,
       8,   117,   299,   451,   451,   364,    14,   343,    16,   316,
     449,   172,   297,    65,   287,   446,    68,    25,    70,    71,
      72,    29,    -1,    31,    32,   284,    -1,    -1,    -1,    -1,
      38,    -1,    -1,    41,    42,    43,    44,     1,    -1,    -1,
      -1,    -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,    -1,
      14,    -1,    16,    -1,    -1,    -1,    -1,    65,    -1,    -1,
      68,    25,    70,    71,    72,    29,    -1,    31,    32,    -1,
      -1,    -1,    -1,    -1,    38,    -1,    -1,    41,    42,    43,
      44,    11,    -1,    -1,    14,    -1,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    -1,    -1,    -1,    -1,
      -1,    65,    -1,    -1,    68,    -1,    70,    71,    -1,    -1,
      -1,    -1,    11,    -1,    44,    -1,    15,    16,    17,    18,
      19,    20,    -1,    22,    23,    24,    25,    -1,    -1,    59,
      60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,
      -1,    71,    -1,    11,    74,    44,    -1,    -1,    16,    17,
      18,    19,    20,    -1,    22,    23,    24,    25,    -1,    -1,
      59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,    68,
      -1,    -1,    71,    -1,    11,    74,    44,    -1,    -1,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    -1,
      -1,    59,    60,    -1,    -1,    63,    64,    65,    -1,    -1,
      68,    -1,    70,    71,    -1,    11,    74,    44,    -1,    -1,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      -1,    -1,    59,    60,    -1,    -1,    63,    64,    65,    -1,
      -1,    68,    -1,    -1,    71,    49,    50,    74,    44,    -1,
      -1,    55,    -1,    -1,    -1,    -1,    -1,    -1,    26,    63,
      64,    65,    66,    67,    68,    69,    -1,    -1,    -1,    65,
      -1,    -1,    68,    -1,    -1,    71,    -1,    45,    74,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    45,    -1,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      -1,    -1,    -1,    45,    77,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    -1,    -1,
      -1,    -1,    45,    75,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    -1,    -1,    -1,
      -1,    45,    75,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    -1,    -1,    -1,    -1,
      45,    75,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    45,    -1,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    45,    -1,    47,    48,    49,    50,    -1,    -1,    53,
      54,    55,    56,    57,    58,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    45,    -1,    47,    48,
      49,    50,    -1,    -1,    53,    54,    55,    -1,    -1,    -1,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    45,    -1,    47,    48,    49,    50,    -1,    -1,    53,
      54,    55,    -1,    -1,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    80,    81,     0,     3,    86,    16,    87,    70,     7,
      82,    88,    19,    89,    70,     4,     9,    12,    21,    83,
     108,   109,   120,   130,   131,     5,     6,    10,    90,    91,
      93,    95,    98,    99,   132,   110,   111,   112,    59,    84,
      14,   121,   225,    70,    70,     1,    10,   135,   130,    94,
      92,    96,    70,   100,   225,    74,    73,    16,    17,    19,
      44,   115,    84,    85,    68,   226,   115,   136,    70,    71,
      71,    14,    16,    97,    46,    57,    16,    19,   133,   134,
     111,    46,   130,    17,    77,    46,   147,   108,   118,   119,
      16,   103,   104,   105,   101,   102,   225,    97,   225,    46,
      73,    75,    17,    18,    19,    20,    22,    23,    24,   114,
     227,   228,   229,   230,   231,   232,   137,   138,    77,    11,
      16,    19,    25,    44,    59,    60,    63,    64,    65,    68,
      71,    74,   116,   148,   149,   154,   155,   156,   157,   158,
     159,   160,   161,   164,   165,   166,   167,   168,   169,   171,
     172,   205,   213,   216,   218,   223,   232,    13,   225,    16,
      25,   117,    46,   107,    72,    73,    72,   101,   115,    19,
     134,   113,   119,    14,    74,   160,   160,   160,   160,    16,
      44,   116,   217,   219,   160,   225,   147,   148,   206,    26,
      45,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    19,    74,    74,    16,    17,    64,    74,
     106,    97,   104,    97,    70,    71,   201,    74,   214,     1,
      15,   125,   126,   148,   224,    19,   220,   221,    75,    75,
      76,   160,   160,   160,   160,   160,   160,   163,   162,   160,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   160,
     160,   160,   160,   148,    16,   215,    15,   123,   124,   127,
     128,   225,   106,   106,    49,    50,    57,    63,    64,   139,
      75,   125,   148,    77,    73,    78,    72,    73,    16,    44,
      74,   154,   158,   150,   160,   160,    77,   125,    75,    73,
     115,    76,    75,   106,   106,   106,   106,   106,     1,     8,
      16,    29,    31,    32,    38,    41,    42,    43,    70,    71,
     116,   121,   140,   141,   143,   145,   153,   173,   174,   175,
     181,   182,   183,   185,   197,   201,   202,   211,   213,     1,
      75,   212,   224,   222,   221,   160,   207,    26,   151,   212,
      19,   122,   128,    46,   129,    70,     1,    74,   188,   194,
     196,    78,    74,   170,   198,    16,    74,    17,   176,   176,
      70,   148,    27,    28,   144,   147,   152,    70,   121,   211,
      70,    68,    69,    70,    70,    72,    70,    16,   171,    75,
      78,   160,   114,    44,   192,   195,   225,   186,   160,   203,
     170,   148,    70,    70,    70,    33,    34,    35,    36,    37,
     146,   160,    16,   208,   189,    78,   115,    71,   140,   200,
      75,   200,   199,    75,   148,    77,   142,   158,    70,   148,
     193,   211,   204,   200,   184,   147,   147,   160,    75,   147,
      72,    30,   209,    71,    70,   210,    39,    40,   177,   178,
     179,   190,   200,    17,    19,   180,   230,    78,    72,   177,
     211,   116,   143,   153,   187,    26,    78,   191,    17,    75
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
     127,   127,   128,   128,   129,   129,   130,   130,   132,   131,
     133,   133,   133,   134,   134,   134,   136,   135,   135,   138,
     137,   139,   139,   140,   140,   140,   140,   140,   140,   140,
     140,   140,   140,   140,   140,   140,   140,   140,   140,   141,
     142,   141,   141,   141,   144,   143,   145,   146,   146,   146,
     146,   146,   147,   148,   148,   150,   149,   151,   151,   152,
     152,   153,   154,   154,   154,   155,   156,   157,   157,   157,
     157,   157,   158,   158,   159,   159,   159,   160,   160,   160,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   160,
     160,   162,   161,   163,   161,   164,   164,   164,   165,   165,
     165,   165,   166,   166,   167,   167,   168,   168,   169,   169,
     169,   169,   170,   170,   171,   171,   171,   171,   172,   172,
     173,   174,   175,   175,   176,   176,   177,   177,   178,   179,
     179,   180,   180,   180,   181,   182,   184,   183,   186,   185,
     187,   187,   189,   190,   191,   188,   192,   193,   192,   194,
     194,   194,   195,   195,   196,   198,   199,   197,   200,   200,
     201,   203,   204,   202,   206,   207,   208,   205,   209,   210,
     209,   211,   211,   212,   212,   214,   213,   215,   213,   213,
     213,   217,   216,   219,   218,   220,   220,   222,   221,   223,
     223,   224,   224,   225,   225,   226,   226,   227,   227,   228,
     229,   230,   231,   232,   232,   232,   232,   232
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
       1,     2,     3,     1,     0,     2,     0,     2,     0,     5,
       3,     1,     1,     0,     1,     3,     0,     3,     1,     0,
       3,     0,     3,     1,     2,     2,     1,     1,     1,     1,
       1,     1,     1,     2,     1,     2,     1,     1,     2,     2,
       0,     5,     5,     1,     0,     4,     1,     1,     1,     1,
       1,     1,     2,     1,     1,     0,     5,     0,     2,     1,
       1,     2,     1,     1,     1,     4,     3,     2,     2,     2,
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
#line 487 "Parser.y"
                {
				init_header();
			}
#line 2451 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 490 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2461 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 495 "Parser.y"
                                            {
				finalize_header();
			}
#line 2469 "parser.c"
    break;

  case 7: /* header_delimiter: '!' header_delimiter  */
#line 502 "Parser.y"
                                               {
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2479 "parser.c"
    break;

  case 10: /* namespace: %empty  */
#line 512 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT, 0);
			}
#line 2487 "parser.c"
    break;

  case 11: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 515 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s, _yyCurrentComment ? stringbuf_getString(_yyCurrentComment) : 0);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2499 "parser.c"
    break;

  case 14: /* require: T_REQUIRE T_STRING ';'  */
#line 526 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
				if (_yyCurrentComment) {
					stringbuf_reset(_yyCurrentComment);
				}
			}
#line 2511 "parser.c"
    break;

  case 24: /* $@4: %empty  */
#line 545 "Parser.y"
                            { parser_startTypeDescriptor(tc_struct); }
#line 2517 "parser.c"
    break;

  case 26: /* $@5: %empty  */
#line 547 "Parser.y"
                        { parser_startTypeDescriptor(tc_enum); }
#line 2523 "parser.c"
    break;

  case 28: /* $@6: %empty  */
#line 549 "Parser.y"
                                 { parser_startTypeDescriptor(tc_struct); }
#line 2529 "parser.c"
    break;

  case 30: /* typedef_identifier: T_IDENT  */
#line 551 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2537 "parser.c"
    break;

  case 31: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 555 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2545 "parser.c"
    break;

  case 32: /* $@7: %empty  */
#line 559 "Parser.y"
                       { parser_startTypeDescriptor(tc_union); }
#line 2551 "parser.c"
    break;

  case 34: /* union_types: type_name  */
#line 561 "Parser.y"
                       {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2559 "parser.c"
    break;

  case 35: /* union_types: union_types '|' type_name  */
#line 564 "Parser.y"
                                                    {
				parser_addUnionType(yyvsp[0].ident.type);
			}
#line 2567 "parser.c"
    break;

  case 38: /* struct_element: type_name variable_identifier ';'  */
#line 571 "Parser.y"
                                                  {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[-2].payload.num, yyvsp[-2].ident.type);
			}
#line 2575 "parser.c"
    break;

  case 43: /* enum_value: T_IDENT opt_enum_assignment  */
#line 581 "Parser.y"
                                            {
				parser_addTypeElementSpecification(yyvsp[-1].ident.s, (long)yyvsp[0].payload.num, PKS_VT_NUMBER);
			}
#line 2583 "parser.c"
    break;

  case 44: /* constant_integer_expression: T_NUM  */
#line 585 "Parser.y"
                                   {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2591 "parser.c"
    break;

  case 45: /* constant_integer_expression: T_IDENT  */
#line 588 "Parser.y"
                                  {
				yyval.payload.num = parser_getTypeProperty(yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
			}
#line 2600 "parser.c"
    break;

  case 46: /* constant_integer_expression: '-' constant_integer_expression  */
#line 592 "Parser.y"
                                                          {
				yyval.payload.num = -yyvsp[0].payload.num;
			}
#line 2608 "parser.c"
    break;

  case 47: /* constant_integer_expression: constant_integer_expression T_SHIFT_LEFT constant_integer_expression  */
#line 595 "Parser.y"
                                                                                               {
				yyval.payload.num = yyvsp[-2].payload.num << yyvsp[0].payload.num;
			}
#line 2616 "parser.c"
    break;

  case 48: /* constant_integer_expression: constant_integer_expression '+' constant_integer_expression  */
#line 598 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num + yyvsp[0].payload.num;
			}
#line 2624 "parser.c"
    break;

  case 49: /* constant_integer_expression: constant_integer_expression '|' constant_integer_expression  */
#line 601 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num | yyvsp[0].payload.num;
			}
#line 2632 "parser.c"
    break;

  case 50: /* constant_integer_expression: constant_integer_expression '-' constant_integer_expression  */
#line 604 "Parser.y"
                                                                                      {
				yyval.payload.num = yyvsp[-2].payload.num - yyvsp[0].payload.num;
			}
#line 2640 "parser.c"
    break;

  case 51: /* constant_integer_expression: constant_integer_expression T_SHIFT_RIGHT constant_integer_expression  */
#line 607 "Parser.y"
                                                                                                {
				yyval.payload.num = yyvsp[-2].payload.num >> yyvsp[0].payload.num;
			}
#line 2648 "parser.c"
    break;

  case 52: /* constant_integer_expression: '(' constant_integer_expression ')'  */
#line 611 "Parser.y"
                        { 
				yyval.payload.num = yyvsp[-1].payload.num; 
			}
#line 2656 "parser.c"
    break;

  case 53: /* opt_enum_assignment: %empty  */
#line 615 "Parser.y"
                     {
				yyval.payload.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2664 "parser.c"
    break;

  case 54: /* opt_enum_assignment: T_ASSIGN constant_integer_expression  */
#line 618 "Parser.y"
                                                               {
				yyval.payload.num = yyvsp[0].payload.num;
			}
#line 2672 "parser.c"
    break;

  case 55: /* scope: %empty  */
#line 622 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2678 "parser.c"
    break;

  case 56: /* scope: T_STATIC  */
#line 623 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2684 "parser.c"
    break;

  case 60: /* $@8: %empty  */
#line 633 "Parser.y"
                { _bDefiningConst = 1; }
#line 2690 "parser.c"
    break;

  case 61: /* $@9: %empty  */
#line 633 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2696 "parser.c"
    break;

  case 62: /* constdef: $@8 variable_identifier T_ASSIGN constant_literal $@9  */
#line 634 "Parser.y"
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
#line 2713 "parser.c"
    break;

  case 63: /* constant_literal: simple_literal  */
#line 648 "Parser.y"
                                       { 
				yyval.payload = yyvsp[0].payload; 
			}
#line 2721 "parser.c"
    break;

  case 64: /* constant_literal: T_STRING  */
#line 651 "Parser.y"
                                        {
				yyval.payload.v.data.string = yyvsp[0].ident.s;
				yyval.payload.v.type = PKS_VT_STRING;
			}
#line 2730 "parser.c"
    break;

  case 65: /* variable_identifier: T_IDENT  */
#line 657 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.payload.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2740 "parser.c"
    break;

  case 66: /* variable_identifier: T_VARIABLE  */
#line 662 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2751 "parser.c"
    break;

  case 67: /* variable_identifier: T_NUM  */
#line 668 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2762 "parser.c"
    break;

  case 68: /* variable_identifier: T_STRING  */
#line 674 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2771 "parser.c"
    break;

  case 69: /* variable_reference: T_VARIABLE  */
#line 680 "Parser.y"
                                        {	
				yyval.ident = yyvsp[0].ident; 
			}
#line 2779 "parser.c"
    break;

  case 70: /* variable_reference: T_IDENT  */
#line 683 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2790 "parser.c"
    break;

  case 71: /* macro_declaration: T_IDENT  */
#line 692 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2798 "parser.c"
    break;

  case 72: /* macro_declaration: T_FUNC  */
#line 695 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2808 "parser.c"
    break;

  case 73: /* macro_type: scope T_VOID  */
#line 701 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2821 "parser.c"
    break;

  case 74: /* macro_type: scope type_name  */
#line 710 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2834 "parser.c"
    break;

  case 75: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 720 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				compiler_addCrossReference(_compilerConfiguration, yyvsp[-4].ident.s, yylineno, TK_FUNCTION);
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2845 "parser.c"
    break;

  case 77: /* var_decl: type_name variable_identifier assignment_expression  */
#line 729 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 2857 "parser.c"
    break;

  case 78: /* var_decl: type_name variable_identifier  */
#line 735 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 2867 "parser.c"
    break;

  case 80: /* optional_description: T_STRING  */
#line 743 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2876 "parser.c"
    break;

  case 89: /* non_empty_parameters: error  */
#line 761 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2884 "parser.c"
    break;

  case 90: /* type_name_optional: type_name  */
#line 765 "Parser.y"
                              {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.isOptional = 0;
			}
#line 2893 "parser.c"
    break;

  case 91: /* type_name_optional: type_name '?'  */
#line 769 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.isOptional = 1;
			}
#line 2902 "parser.c"
    break;

  case 92: /* argument_declaration: type_name_optional variable_identifier optional_default_arg_value  */
#line 774 "Parser.y"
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
#line 2924 "parser.c"
    break;

  case 93: /* argument_declaration: T_ELLIPSIS  */
#line 790 "Parser.y"
                                       { 
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...",  1);
				}
			}
#line 2934 "parser.c"
    break;

  case 94: /* optional_default_arg_value: %empty  */
#line 796 "Parser.y"
                            {
				yyval.payload.v.type = PKS_VT_AUTO;
				yyval.ident.stringIsAlloced = 0;
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 2944 "parser.c"
    break;

  case 95: /* optional_default_arg_value: T_ASSIGN constant_literal  */
#line 802 "Parser.y"
                                                  {
				yyval.payload = yyvsp[0].payload;
				yyval.ident = yyvsp[0].ident;
			}
#line 2953 "parser.c"
    break;

  case 98: /* $@10: %empty  */
#line 810 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2962 "parser.c"
    break;

  case 100: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 815 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2970 "parser.c"
    break;

  case 101: /* annotation_value: T_IDENT  */
#line 817 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2978 "parser.c"
    break;

  case 102: /* annotation_value: T_STRING  */
#line 819 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2986 "parser.c"
    break;

  case 106: /* $@11: %empty  */
#line 828 "Parser.y"
                                         {
					init_native();
				}
#line 2994 "parser.c"
    break;

  case 107: /* native_function_definition: T_NATIVE $@11 macrostart  */
#line 830 "Parser.y"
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
#line 3026 "parser.c"
    break;

  case 108: /* native_function_definition: error  */
#line 856 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 3035 "parser.c"
    break;

  case 109: /* $@12: %empty  */
#line 861 "Parser.y"
                  { init_macroDefinition(); }
#line 3041 "parser.c"
    break;

  case 110: /* macro_definition: $@12 macrostart block  */
#line 862 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 3049 "parser.c"
    break;

  case 114: /* statement: call_expression ';'  */
#line 870 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3055 "parser.c"
    break;

  case 115: /* statement: assignment ';'  */
#line 871 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3061 "parser.c"
    break;

  case 116: /* statement: if_expression  */
#line 872 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3067 "parser.c"
    break;

  case 117: /* statement: while_expression  */
#line 873 "Parser.y"
                                           { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3073 "parser.c"
    break;

  case 118: /* statement: for_loop_expression  */
#line 874 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 3079 "parser.c"
    break;

  case 119: /* statement: switch_expression  */
#line 875 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3085 "parser.c"
    break;

  case 124: /* statement: block  */
#line 880 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3091 "parser.c"
    break;

  case 125: /* statement: increment_expression ';'  */
#line 881 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 3097 "parser.c"
    break;

  case 128: /* statement: error ';'  */
#line 884 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 3106 "parser.c"
    break;

  case 129: /* assignment: variable_reference assignment_expression  */
#line 889 "Parser.y"
                                                     {
				if (typesAreAssignmentIncompatible(yyvsp[-1].ident.type, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to variable of type %s", types_nameFor(yyvsp[0].ident.type), types_nameFor(yyvsp[-1].ident.type));
				}
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
			}
#line 3117 "parser.c"
    break;

  case 130: /* $@13: %empty  */
#line 896 "Parser.y"
                                                      {
				_assignedSlotType = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 3125 "parser.c"
    break;

  case 131: /* assignment: assignment_target '.' T_IDENT $@13 assignment_expression  */
#line 898 "Parser.y"
                                                      {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
				if (typesAreAssignmentIncompatible(_assignedSlotType, yyvsp[0].ident.type)) {
					yywarning("Assigning expression of type %s to struct member %s of type %s", types_nameFor(yyvsp[0].ident.type), yyvsp[-2].ident.s, types_nameFor(_assignedSlotType));
				}
				freeident(&yyvsp[-2].ident);
			}
#line 3137 "parser.c"
    break;

  case 132: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 906 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 3145 "parser.c"
    break;

  case 134: /* @14: %empty  */
#line 912 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3154 "parser.c"
    break;

  case 135: /* shorthand_assignment: variable_reference @14 shorthand_assignment_operator expression  */
#line 915 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].payload.binop});
				parser_emitAssignment(&yyvsp[-3].ident, yyvsp[-3].payload.heapIndex);
			}
#line 3163 "parser.c"
    break;

  case 136: /* assignment_target: variable_reference  */
#line 920 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3172 "parser.c"
    break;

  case 137: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 926 "Parser.y"
                                         { yyval.payload.binop = BIN_MUL; }
#line 3178 "parser.c"
    break;

  case 138: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 927 "Parser.y"
                                          { yyval.payload.binop = BIN_DIV; }
#line 3184 "parser.c"
    break;

  case 139: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 928 "Parser.y"
                                          { yyval.payload.binop = BIN_MOD; }
#line 3190 "parser.c"
    break;

  case 140: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 929 "Parser.y"
                                           { yyval.payload.binop = BIN_ADD; }
#line 3196 "parser.c"
    break;

  case 141: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 930 "Parser.y"
                                            { yyval.payload.binop = BIN_SUB; }
#line 3202 "parser.c"
    break;

  case 142: /* assignment_expression: T_ASSIGN expression  */
#line 932 "Parser.y"
                                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3211 "parser.c"
    break;

  case 143: /* expression: binary_expression  */
#line 937 "Parser.y"
                              { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3220 "parser.c"
    break;

  case 144: /* expression: range_expression  */
#line 941 "Parser.y"
                                           { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = PKS_VT_RANGE;
			}
#line 3229 "parser.c"
    break;

  case 145: /* $@15: %empty  */
#line 947 "Parser.y"
                                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3235 "parser.c"
    break;

  case 148: /* range_increment: T_DOTDOT binary_expression  */
#line 950 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 3241 "parser.c"
    break;

  case 149: /* minusminus_plusplus: T_MINUSMINUS  */
#line 953 "Parser.y"
                                     { yyval.payload.num = -1; }
#line 3247 "parser.c"
    break;

  case 150: /* minusminus_plusplus: T_PLUSPLUS  */
#line 954 "Parser.y"
                                     { yyval.payload.num = 1; }
#line 3253 "parser.c"
    break;

  case 151: /* increment_expression: variable_reference minusminus_plusplus  */
#line 957 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].payload.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].payload.num);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3262 "parser.c"
    break;

  case 152: /* simple_term: primary_expression  */
#line 962 "Parser.y"
                                { 
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3271 "parser.c"
    break;

  case 153: /* simple_term: call_expression  */
#line 966 "Parser.y"
                                          {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3279 "parser.c"
    break;

  case 154: /* simple_term: constructor_expression  */
#line 969 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3287 "parser.c"
    break;

  case 155: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 973 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
				yyval.ident.type = yyvsp[-2].ident.type;
			}
#line 3296 "parser.c"
    break;

  case 156: /* type_cast: '(' type_name ')'  */
#line 978 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3305 "parser.c"
    break;

  case 157: /* unary_expression: '!' binary_expression  */
#line 983 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT});
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3313 "parser.c"
    break;

  case 158: /* unary_expression: type_cast expression  */
#line 986 "Parser.y"
                                               {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyvsp[-1].ident.type);
			}
#line 3322 "parser.c"
    break;

  case 159: /* unary_expression: '~' binary_expression  */
#line 990 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); yyval.ident.type = yyvsp[0].ident.type; }
#line 3328 "parser.c"
    break;

  case 160: /* unary_expression: '+' binary_expression  */
#line 991 "Parser.y"
                                                { yyval.payload.v = yyvsp[0].payload.v; yyval.ident.type = yyvsp[0].ident.type; }
#line 3334 "parser.c"
    break;

  case 161: /* unary_expression: '-' binary_expression  */
#line 992 "Parser.y"
                                                { 
				_currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].payload.v, -1);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3343 "parser.c"
    break;

  case 162: /* sub_expression: simple_term  */
#line 997 "Parser.y"
                            {
				yyval.payload.v = yyvsp[0].payload.v;
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3352 "parser.c"
    break;

  case 163: /* sub_expression: '(' binary_expression ')'  */
#line 1001 "Parser.y"
                                                    {
				yyval.payload.v = yyvsp[-1].payload.v;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3361 "parser.c"
    break;

  case 164: /* postfix_expression: simple_term  */
#line 1007 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3367 "parser.c"
    break;

  case 165: /* postfix_expression: binary_expression '[' expression ']'  */
#line 1008 "Parser.y"
                                                               { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
				// cannot tell for now.
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3377 "parser.c"
    break;

  case 166: /* postfix_expression: binary_expression '.' T_IDENT  */
#line 1014 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3387 "parser.c"
    break;

  case 167: /* binary_expression: postfix_expression  */
#line 1021 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3395 "parser.c"
    break;

  case 168: /* binary_expression: unary_expression  */
#line 1024 "Parser.y"
                                           {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3403 "parser.c"
    break;

  case 169: /* binary_expression: binary_expression '~' binary_expression  */
#line 1027 "Parser.y"
                                                                    { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); 
			}
#line 3412 "parser.c"
    break;

  case 170: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 1031 "Parser.y"
                                                                         { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); 
			}
#line 3421 "parser.c"
    break;

  case 171: /* binary_expression: bit_expression  */
#line 1035 "Parser.y"
                                         { yyval.ident.type = yyvsp[0].ident.type; }
#line 3427 "parser.c"
    break;

  case 172: /* binary_expression: multiplicative_expression  */
#line 1036 "Parser.y"
                                                    { yyval.ident.type = yyvsp[0].ident.type; }
#line 3433 "parser.c"
    break;

  case 173: /* binary_expression: additive_expression  */
#line 1037 "Parser.y"
                                              { yyval.ident.type = yyvsp[0].ident.type; }
#line 3439 "parser.c"
    break;

  case 174: /* binary_expression: equality_expression  */
#line 1038 "Parser.y"
                                              { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3445 "parser.c"
    break;

  case 175: /* binary_expression: relational_expression  */
#line 1039 "Parser.y"
                                                { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3451 "parser.c"
    break;

  case 176: /* binary_expression: shift_expression  */
#line 1040 "Parser.y"
                                           { yyval.ident.type = yyvsp[0].ident.type; }
#line 3457 "parser.c"
    break;

  case 177: /* binary_expression: logical_expression  */
#line 1041 "Parser.y"
                                             { yyval.ident.type = PKS_VT_BOOLEAN; }
#line 3463 "parser.c"
    break;

  case 178: /* binary_expression: '(' binary_expression ')'  */
#line 1042 "Parser.y"
                                                        { yyval.payload.v = yyvsp[-1].payload.v; yyval.ident.type = yyvsp[-1].ident.type; }
#line 3469 "parser.c"
    break;

  case 179: /* binary_expression: ternary_expression  */
#line 1043 "Parser.y"
                                             { 
				yyval.payload.v = yyvsp[0].payload.v; 
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3478 "parser.c"
    break;

  case 180: /* binary_expression: variable_reference assignment_expression  */
#line 1047 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident, yyvsp[-1].payload.heapIndex);
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3487 "parser.c"
    break;

  case 181: /* @16: %empty  */
#line 1053 "Parser.y"
                                                {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3496 "parser.c"
    break;

  case 182: /* logical_expression: binary_expression T_AND @16 binary_expression  */
#line 1056 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].payload.num);
			}
#line 3505 "parser.c"
    break;

  case 183: /* @17: %empty  */
#line 1060 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.payload.num = _shortcutJumpLevel++;
			}
#line 3514 "parser.c"
    break;

  case 184: /* logical_expression: binary_expression T_OR @17 binary_expression  */
#line 1063 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].payload.num);
			}
#line 3523 "parser.c"
    break;

  case 185: /* bit_expression: binary_expression '&' binary_expression  */
#line 1069 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type;
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); 
			}
#line 3532 "parser.c"
    break;

  case 186: /* bit_expression: binary_expression '|' binary_expression  */
#line 1073 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); 
			}
#line 3541 "parser.c"
    break;

  case 187: /* bit_expression: binary_expression '^' binary_expression  */
#line 1077 "Parser.y"
                                                                        { 
				yyval.ident.type = yyvsp[-2].ident.type; 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); 
			}
#line 3550 "parser.c"
    break;

  case 188: /* relational_expression: binary_expression '<' binary_expression  */
#line 1083 "Parser.y"
                                                                { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3556 "parser.c"
    break;

  case 189: /* relational_expression: binary_expression '>' binary_expression  */
#line 1084 "Parser.y"
                                                                  { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3562 "parser.c"
    break;

  case 190: /* relational_expression: binary_expression T_LE binary_expression  */
#line 1085 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3568 "parser.c"
    break;

  case 191: /* relational_expression: binary_expression T_GE binary_expression  */
#line 1086 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3574 "parser.c"
    break;

  case 192: /* equality_expression: binary_expression T_EQ binary_expression  */
#line 1089 "Parser.y"
                                                                 { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3580 "parser.c"
    break;

  case 193: /* equality_expression: binary_expression T_NE binary_expression  */
#line 1090 "Parser.y"
                                                                   { YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3586 "parser.c"
    break;

  case 194: /* shift_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 1093 "Parser.y"
                                                                                { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3592 "parser.c"
    break;

  case 195: /* shift_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 1094 "Parser.y"
                                                                            { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3598 "parser.c"
    break;

  case 196: /* additive_expression: binary_expression '-' binary_expression  */
#line 1097 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); 
			}
#line 3606 "parser.c"
    break;

  case 197: /* additive_expression: binary_expression '+' binary_expression  */
#line 1100 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3612 "parser.c"
    break;

  case 198: /* multiplicative_expression: binary_expression '/' binary_expression  */
#line 1103 "Parser.y"
                                                                        { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3618 "parser.c"
    break;

  case 199: /* multiplicative_expression: binary_expression T_POWER_TO binary_expression  */
#line 1104 "Parser.y"
                                                                         { yyval.ident.type = yyvsp[-2].ident.type; YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3624 "parser.c"
    break;

  case 200: /* multiplicative_expression: binary_expression '%' binary_expression  */
#line 1105 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3630 "parser.c"
    break;

  case 201: /* multiplicative_expression: binary_expression '*' binary_expression  */
#line 1106 "Parser.y"
                                                                        { 
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); 
				yyval.ident.type = PKS_VT_AUTO;
			}
#line 3639 "parser.c"
    break;

  case 203: /* condition: '(' binary_expression  */
#line 1114 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3647 "parser.c"
    break;

  case 204: /* primary_expression: T_VARIABLE  */
#line 1119 "Parser.y"
                                   {
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3656 "parser.c"
    break;

  case 205: /* primary_expression: string  */
#line 1123 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.ident.type = PKS_VT_STRING;
				freeident(&yyvsp[0].ident);
			}
#line 3666 "parser.c"
    break;

  case 206: /* primary_expression: simple_literal  */
#line 1128 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3672 "parser.c"
    break;

  case 207: /* primary_expression: T_IDENT  */
#line 1129 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident, yyvsp[0].payload.heapIndex);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3683 "parser.c"
    break;

  case 208: /* string: T_STRING  */
#line 1136 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3689 "parser.c"
    break;

  case 209: /* string: string T_STRING  */
#line 1137 "Parser.y"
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
#line 3705 "parser.c"
    break;

  case 210: /* break: T_BREAK opt_num ';'  */
#line 1150 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); }
#line 3711 "parser.c"
    break;

  case 211: /* continue: T_CONTINUE opt_num ';'  */
#line 1152 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].payload.num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].payload.num,BRA_ALWAYS); 
			}
#line 3721 "parser.c"
    break;

  case 212: /* return_expression: T_RETURN ';'  */
#line 1159 "Parser.y"
                                     {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3729 "parser.c"
    break;

  case 213: /* return_expression: T_RETURN expression ';'  */
#line 1162 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3737 "parser.c"
    break;

  case 214: /* opt_num: %empty  */
#line 1166 "Parser.y"
                {	yyval.payload.num = 1;	}
#line 3743 "parser.c"
    break;

  case 215: /* opt_num: T_NUM  */
#line 1167 "Parser.y"
                                {	yyval.payload.num = yyvsp[0].payload.num; }
#line 3749 "parser.c"
    break;

  case 220: /* case_selector: T_DEFAULT ':'  */
#line 1176 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3757 "parser.c"
    break;

  case 221: /* case_condition: integer_literal  */
#line 1181 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].payload.v.data.longValue});
			}
#line 3765 "parser.c"
    break;

  case 222: /* case_condition: T_STRING  */
#line 1184 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3773 "parser.c"
    break;

  case 223: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 1187 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].payload.num, .range.r_end=yyvsp[0].payload.num});
			}
#line 3781 "parser.c"
    break;

  case 224: /* label: T_IDENT ':'  */
#line 1191 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3790 "parser.c"
    break;

  case 225: /* goto_expression: T_GOTO T_IDENT  */
#line 1197 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3799 "parser.c"
    break;

  case 226: /* $@18: %empty  */
#line 1204 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3809 "parser.c"
    break;

  case 227: /* switch_expression: T_SWITCH '(' expression ')' $@18 '{' case_clauses '}'  */
#line 1210 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3822 "parser.c"
    break;

  case 228: /* $@19: %empty  */
#line 1220 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3831 "parser.c"
    break;

  case 229: /* for_loop_expression: T_FOR for_clause $@19 local_block  */
#line 1223 "Parser.y"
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
#line 3848 "parser.c"
    break;

  case 232: /* $@20: %empty  */
#line 1239 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3856 "parser.c"
    break;

  case 233: /* $@21: %empty  */
#line 1241 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3864 "parser.c"
    break;

  case 234: /* $@22: %empty  */
#line 1243 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3873 "parser.c"
    break;

  case 235: /* for_to_clause: '(' opt_for_initializer $@20 ';' binary_expression ';' $@21 for_increment $@22 ')'  */
#line 1246 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3881 "parser.c"
    break;

  case 237: /* $@23: %empty  */
#line 1251 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3889 "parser.c"
    break;

  case 238: /* opt_for_initializer: type_name variable_identifier $@23 assignment_expression  */
#line 1253 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3897 "parser.c"
    break;

  case 239: /* for_clause: for_to_clause  */
#line 1257 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3905 "parser.c"
    break;

  case 240: /* for_clause: in_clause  */
#line 1260 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3913 "parser.c"
    break;

  case 241: /* for_clause: error  */
#line 1263 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3924 "parser.c"
    break;

  case 242: /* in_clause_begin: type_name variable_identifier  */
#line 1270 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3937 "parser.c"
    break;

  case 243: /* in_clause_begin: T_VARIABLE  */
#line 1279 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3951 "parser.c"
    break;

  case 244: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1289 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3964 "parser.c"
    break;

  case 245: /* $@24: %empty  */
#line 1299 "Parser.y"
                                {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3972 "parser.c"
    break;

  case 246: /* $@25: %empty  */
#line 1301 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3981 "parser.c"
    break;

  case 247: /* while_expression: T_WHILE $@24 condition $@25 local_block  */
#line 1304 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3993 "parser.c"
    break;

  case 251: /* $@26: %empty  */
#line 1320 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 4002 "parser.c"
    break;

  case 252: /* $@27: %empty  */
#line 1323 "Parser.y"
                                      {
				_iflevel--;
			}
#line 4010 "parser.c"
    break;

  case 253: /* if_expression: T_IF condition $@26 local_block $@27 else_clause  */
#line 1325 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4019 "parser.c"
    break;

  case 254: /* $@28: %empty  */
#line 1330 "Parser.y"
                                   {
				if (yyvsp[0].ident.type != PKS_VT_BOOLEAN && yyvsp[0].ident.type != PKS_VT_AUTO) {
					yyerror("Illegal condition of type %s. Ternary expression requires a boolean expression as condition.", 
						types_nameFor(yyvsp[0].ident.type));
				}
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_TERNARY_IF_FALSE);
				_iflevel++;
			}
#line 4032 "parser.c"
    break;

  case 255: /* $@29: %empty  */
#line 1337 "Parser.y"
                                             {
				_iflevel--;
			}
#line 4040 "parser.c"
    break;

  case 256: /* $@30: %empty  */
#line 1339 "Parser.y"
                              {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
			}
#line 4049 "parser.c"
    break;

  case 257: /* ternary_expression: sub_expression $@28 '?' sub_expression $@29 ':' $@30 sub_expression  */
#line 1342 "Parser.y"
                                                 {
				yyval.ident.type = yyvsp[0].ident.type;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 4060 "parser.c"
    break;

  case 258: /* else_clause: %empty  */
#line 1349 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4069 "parser.c"
    break;

  case 259: /* $@31: %empty  */
#line 1353 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 4079 "parser.c"
    break;

  case 264: /* closing_paren: error  */
#line 1364 "Parser.y"
                                {
				yyerror("Missing closing parenthesis )");
				yyerrok;
			}
#line 4088 "parser.c"
    break;

  case 265: /* @32: %empty  */
#line 1369 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].payload.funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = yyvsp[-1].payload.funcp;
			}
#line 4100 "parser.c"
    break;

  case 266: /* call_expression: T_FUNC '(' @32 parameter_list closing_paren  */
#line 1375 "Parser.y"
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
#line 4121 "parser.c"
    break;

  case 267: /* @33: %empty  */
#line 1391 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = 0;
			}
#line 4132 "parser.c"
    break;

  case 268: /* call_expression: function_id_or_pointer '(' @33 parameter_list closing_paren  */
#line 1396 "Parser.y"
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
#line 4148 "parser.c"
    break;

  case 269: /* call_expression: array_constructor  */
#line 1407 "Parser.y"
                                            {
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 4156 "parser.c"
    break;

  case 270: /* call_expression: map_constructor  */
#line 1410 "Parser.y"
                                          {
				yyval.ident.type = PKS_VT_MAP;
			}
#line 4164 "parser.c"
    break;

  case 271: /* @34: %empty  */
#line 1414 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.payload.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 4174 "parser.c"
    break;

  case 272: /* array_constructor: '[' @34 parameter_list ']'  */
#line 1418 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 4184 "parser.c"
    break;

  case 273: /* @35: %empty  */
#line 1424 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.payload.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 4194 "parser.c"
    break;

  case 274: /* map_constructor: '{' @35 map_associates '}'  */
#line 1428 "Parser.y"
                             {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 4204 "parser.c"
    break;

  case 277: /* @36: %empty  */
#line 1440 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.payload.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 4215 "parser.c"
    break;

  case 279: /* function_id_or_pointer: '*' variable_reference  */
#line 1448 "Parser.y"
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
#line 4230 "parser.c"
    break;

  case 280: /* function_id_or_pointer: T_IDENT  */
#line 1459 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
				yyval.ident.type = macro_getReturnTypeOf(yyvsp[0].ident.s);
			}
#line 4240 "parser.c"
    break;

  case 281: /* parameter: expression  */
#line 1465 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 4246 "parser.c"
    break;

  case 282: /* parameter: T_ELLIPSIS expression  */
#line 1466 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 4255 "parser.c"
    break;

  case 283: /* type_name: T_TYPE_IDENTIFIER  */
#line 1471 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 4264 "parser.c"
    break;

  case 284: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1475 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 4273 "parser.c"
    break;

  case 286: /* array_size: '[' T_NUM ']'  */
#line 1481 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].payload.num;
			}
#line 4281 "parser.c"
    break;

  case 287: /* boolean_literal: T_TRUE  */
#line 1485 "Parser.y"
                        {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 1;
		}
#line 4290 "parser.c"
    break;

  case 288: /* boolean_literal: T_FALSE  */
#line 1488 "Parser.y"
                            {
			yyval.payload.v.type = PKS_VT_BOOLEAN; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4299 "parser.c"
    break;

  case 289: /* null_literal: T_NULL  */
#line 1493 "Parser.y"
                     {
			yyval.payload.v.type = PKS_VT_NIL; 
			yyval.payload.v.data.booleanValue = 0;
		}
#line 4308 "parser.c"
    break;

  case 290: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1498 "Parser.y"
                                       {
			yyval.payload.v.type = PKS_VT_FLOAT; 
			yyval.payload.v.data.doubleValue = yyvsp[0].payload.v.data.doubleValue;
		}
#line 4317 "parser.c"
    break;

  case 291: /* integer_literal: T_NUM  */
#line 1503 "Parser.y"
                       {
			yyval.payload.v.type = PKS_VT_NUMBER; 
			yyval.payload.v.data.longValue  = yyvsp[0].payload.num;
		}
#line 4326 "parser.c"
    break;

  case 292: /* character_literal: T_CHARACTER  */
#line 1508 "Parser.y"
                               {
				yyval.ident.type = PKS_VT_CHAR; 
				yyval.payload.v.type = PKS_VT_CHAR;
				yyval.payload.v.data.uchar = (char)yyvsp[0].payload.num;
			}
#line 4336 "parser.c"
    break;

  case 293: /* simple_literal: integer_literal  */
#line 1514 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].payload.v.data.longValue);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 4349 "parser.c"
    break;

  case 294: /* simple_literal: float_literal  */
#line 1522 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 4362 "parser.c"
    break;

  case 295: /* simple_literal: character_literal  */
#line 1530 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 4375 "parser.c"
    break;

  case 296: /* simple_literal: null_literal  */
#line 1538 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 4388 "parser.c"
    break;

  case 297: /* simple_literal: boolean_literal  */
#line 1546 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].payload.v.data);
				} else {
					yyval.payload = yyvsp[0].payload;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 4401 "parser.c"
    break;


#line 4405 "parser.c"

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

#line 1554 "Parser.y"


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

