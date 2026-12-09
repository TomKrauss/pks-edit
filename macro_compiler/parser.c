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
#include "pksmacro.h"
#include "pksmacrocvm.h"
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
void 		bytecode_defineVariable(BYTECODE_BUFFER* pBuffer, const char *name, int nBytecode, int typ, unsigned short arraySizeOrParamIndex, int nHeapIndex);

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

static void parser_nativeMethodAddParam(PKS_VALUE_TYPE type, char* pszParamName) {
	if (strcmp("...", pszParamName) == 0) {
		stringbuf_appendString(_nativeMethodArgs, pszParamName);
	} else {
		stringbuf_appendString(_nativeMethodSignature, parser_signatureForType(type));
		stringbuf_appendString(_nativeMethodArgs, (char*)types_nameFor(type));
		stringbuf_appendChar(_nativeMethodArgs,' ');
		stringbuf_appendString(_nativeMethodArgs, pszParamName);
	}
	stringbuf_appendChar(_nativeMethodArgs,',');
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
	_currentTypeDescriptor->ptd_documentation = _strdup(stringbuf_getString(_yyCurrentComment));
	_currentTypeDescriptor->ptd_elements.ptd_properties = calloc(MAX_TYPE_PROPERTIES, sizeof (PARAMETER_ENUM_VALUE));
	stringbuf_reset(_yyCurrentComment);
}

static void parser_finalizeTypeDescriptor(char* pszTypename) {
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

static void parser_addTypeProperty(char* pszName, int nValue) {
	if (_currentTypeDescriptor->ptd_numberOfProperties >= MAX_TYPE_PROPERTIES) {
		yyerror("Type too complex - to many struct elements / enum values.");
		return;
	}
	int i = _currentTypeDescriptor->ptd_numberOfProperties++;
	TYPE_PROPERTY_DESCRIPTOR* pDescriptor = &_currentTypeDescriptor->ptd_elements.ptd_properties[i];
	pDescriptor->tpd_name = pszName;
	pDescriptor->tpd_documentation = _strdup(stringbuf_getString(_yyCurrentComment));
	stringbuf_reset(_yyCurrentComment);
	pDescriptor->tpd_type = nValue;
}

static void parser_emitAssignment(struct tagPARSE_IDENTIFIER* pIdent) {
	if (pIdent->isLocalVar) {
		_currentBytecodeBuffer->bb_current = bytecode_emitLocalAssignment(_currentBytecodeBuffer, pIdent->heapIndex);
	} else {
		_currentBytecodeBuffer->bb_current = bytecode_emitAssignment(_currentBytecodeBuffer, pIdent->s);
	}
}

static void parser_emitPushVariable(struct tagPARSE_IDENTIFIER* pIdent) {
	if (pIdent->isLocalVar) {
		_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_PUSH_LOCAL_VARIABLE, (GENERIC_DATA){.intValue=pIdent->heapIndex});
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
		yyerror("unknown field %s of type %s", pszFieldName, types_nameFor(t));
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


#line 472 "parser.c"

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
  YYSYMBOL_76_ = 76,                       /* ']'  */
  YYSYMBOL_77_ = 77,                       /* ':'  */
  YYSYMBOL_YYACCEPT = 78,                  /* $accept  */
  YYSYMBOL_file_structure = 79,            /* file_structure  */
  YYSYMBOL_80_1 = 80,                      /* $@1  */
  YYSYMBOL_81_2 = 81,                      /* $@2  */
  YYSYMBOL_82_3 = 82,                      /* $@3  */
  YYSYMBOL_header_delimiter = 83,          /* header_delimiter  */
  YYSYMBOL_macro_definitions = 84,         /* macro_definitions  */
  YYSYMBOL_element_with_annotations = 85,  /* element_with_annotations  */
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
  YYSYMBOL_opt_enum_assignment = 103,      /* opt_enum_assignment  */
  YYSYMBOL_scope = 104,                    /* scope  */
  YYSYMBOL_constants = 105,                /* constants  */
  YYSYMBOL_constant_list = 106,            /* constant_list  */
  YYSYMBOL_constdef = 107,                 /* constdef  */
  YYSYMBOL_108_7 = 108,                    /* $@7  */
  YYSYMBOL_109_8 = 109,                    /* $@8  */
  YYSYMBOL_constant_literal = 110,         /* constant_literal  */
  YYSYMBOL_variable_identifier = 111,      /* variable_identifier  */
  YYSYMBOL_variable_reference = 112,       /* variable_reference  */
  YYSYMBOL_macro_declaration = 113,        /* macro_declaration  */
  YYSYMBOL_macro_type = 114,               /* macro_type  */
  YYSYMBOL_macrostart = 115,               /* macrostart  */
  YYSYMBOL_global_var = 116,               /* global_var  */
  YYSYMBOL_var_decl = 117,                 /* var_decl  */
  YYSYMBOL_optional_description = 118,     /* optional_description  */
  YYSYMBOL_argument_list = 119,            /* argument_list  */
  YYSYMBOL_non_empty_arguments = 120,      /* non_empty_arguments  */
  YYSYMBOL_parameter_list = 121,           /* parameter_list  */
  YYSYMBOL_non_empty_parameters = 122,     /* non_empty_parameters  */
  YYSYMBOL_argument_declaration = 123,     /* argument_declaration  */
  YYSYMBOL_annotations = 124,              /* annotations  */
  YYSYMBOL_annotation = 125,               /* annotation  */
  YYSYMBOL_126_9 = 126,                    /* $@9  */
  YYSYMBOL_annotation_value = 127,         /* annotation_value  */
  YYSYMBOL_annotation_values = 128,        /* annotation_values  */
  YYSYMBOL_native_function_definition = 129, /* native_function_definition  */
  YYSYMBOL_130_10 = 130,                   /* $@10  */
  YYSYMBOL_macro_definition = 131,         /* macro_definition  */
  YYSYMBOL_132_11 = 132,                   /* $@11  */
  YYSYMBOL_block = 133,                    /* block  */
  YYSYMBOL_var_decls = 134,                /* var_decls  */
  YYSYMBOL_statement = 135,                /* statement  */
  YYSYMBOL_assignment = 136,               /* assignment  */
  YYSYMBOL_137_12 = 137,                   /* $@12  */
  YYSYMBOL_shorthand_assignment = 138,     /* shorthand_assignment  */
  YYSYMBOL_139_13 = 139,                   /* $@13  */
  YYSYMBOL_assignment_target = 140,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 141, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 142,    /* assignment_expression  */
  YYSYMBOL_expression = 143,               /* expression  */
  YYSYMBOL_range_expression = 144,         /* range_expression  */
  YYSYMBOL_145_14 = 145,                   /* $@14  */
  YYSYMBOL_range_increment = 146,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 147,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 148,     /* increment_expression  */
  YYSYMBOL_simple_term = 149,              /* simple_term  */
  YYSYMBOL_constructor_expression = 150,   /* constructor_expression  */
  YYSYMBOL_unary_expression = 151,         /* unary_expression  */
  YYSYMBOL_binary_expression = 152,        /* binary_expression  */
  YYSYMBOL_153_15 = 153,                   /* @15  */
  YYSYMBOL_154_16 = 154,                   /* @16  */
  YYSYMBOL_condition = 155,                /* condition  */
  YYSYMBOL_value = 156,                    /* value  */
  YYSYMBOL_string = 157,                   /* string  */
  YYSYMBOL_break = 158,                    /* break  */
  YYSYMBOL_continue = 159,                 /* continue  */
  YYSYMBOL_return_expression = 160,        /* return_expression  */
  YYSYMBOL_optional_bterm = 161,           /* optional_bterm  */
  YYSYMBOL_opt_num = 162,                  /* opt_num  */
  YYSYMBOL_case_clauses = 163,             /* case_clauses  */
  YYSYMBOL_case_clause = 164,              /* case_clause  */
  YYSYMBOL_case_selector = 165,            /* case_selector  */
  YYSYMBOL_case_condition = 166,           /* case_condition  */
  YYSYMBOL_label = 167,                    /* label  */
  YYSYMBOL_goto_expression = 168,          /* goto_expression  */
  YYSYMBOL_switch_expression = 169,        /* switch_expression  */
  YYSYMBOL_170_17 = 170,                   /* $@17  */
  YYSYMBOL_for_loop_expression = 171,      /* for_loop_expression  */
  YYSYMBOL_172_18 = 172,                   /* $@18  */
  YYSYMBOL_for_increment = 173,            /* for_increment  */
  YYSYMBOL_for_to_clause = 174,            /* for_to_clause  */
  YYSYMBOL_175_19 = 175,                   /* $@19  */
  YYSYMBOL_176_20 = 176,                   /* $@20  */
  YYSYMBOL_177_21 = 177,                   /* $@21  */
  YYSYMBOL_opt_for_initializer = 178,      /* opt_for_initializer  */
  YYSYMBOL_179_22 = 179,                   /* $@22  */
  YYSYMBOL_for_clause = 180,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 181,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 182,                /* in_clause  */
  YYSYMBOL_while = 183,                    /* while  */
  YYSYMBOL_184_23 = 184,                   /* $@23  */
  YYSYMBOL_185_24 = 185,                   /* $@24  */
  YYSYMBOL_local_block = 186,              /* local_block  */
  YYSYMBOL_closing_brace = 187,            /* closing_brace  */
  YYSYMBOL_if_expression = 188,            /* if_expression  */
  YYSYMBOL_189_25 = 189,                   /* $@25  */
  YYSYMBOL_190_26 = 190,                   /* $@26  */
  YYSYMBOL_else_clause = 191,              /* else_clause  */
  YYSYMBOL_192_27 = 192,                   /* $@27  */
  YYSYMBOL_stmntlist = 193,                /* stmntlist  */
  YYSYMBOL_closing_paren = 194,            /* closing_paren  */
  YYSYMBOL_call_expression = 195,          /* call_expression  */
  YYSYMBOL_196_28 = 196,                   /* @28  */
  YYSYMBOL_197_29 = 197,                   /* @29  */
  YYSYMBOL_array_constructor = 198,        /* array_constructor  */
  YYSYMBOL_199_30 = 199,                   /* @30  */
  YYSYMBOL_map_constructor = 200,          /* map_constructor  */
  YYSYMBOL_201_31 = 201,                   /* @31  */
  YYSYMBOL_optional_map_associates = 202,  /* optional_map_associates  */
  YYSYMBOL_map_associates = 203,           /* map_associates  */
  YYSYMBOL_map_associate = 204,            /* map_associate  */
  YYSYMBOL_205_32 = 205,                   /* @32  */
  YYSYMBOL_function_id_or_pointer = 206,   /* function_id_or_pointer  */
  YYSYMBOL_parameter = 207,                /* parameter  */
  YYSYMBOL_type_cast = 208,                /* type_cast  */
  YYSYMBOL_type_name = 209,                /* type_name  */
  YYSYMBOL_array_size = 210,               /* array_size  */
  YYSYMBOL_boolean_literal = 211,          /* boolean_literal  */
  YYSYMBOL_null_literal = 212,             /* null_literal  */
  YYSYMBOL_float_literal = 213,            /* float_literal  */
  YYSYMBOL_integer_literal = 214,          /* integer_literal  */
  YYSYMBOL_character_literal = 215,        /* character_literal  */
  YYSYMBOL_simple_literal = 216            /* simple_literal  */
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
#define YYLAST   836

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  78
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  139
/* YYNRULES -- Number of rules.  */
#define YYNRULES  271
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  424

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
       2,     2,     2,     2,     2,     2,     2,     2,    77,    70,
      61,     2,    62,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    68,     2,    76,    58,     2,     2,     2,     2,     2,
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
       0,   429,   429,   432,   437,   429,   443,   444,   446,   447,
     450,   451,   453,   456,   461,   462,   464,   469,   470,   471,
     472,   474,   475,   476,   478,   478,   480,   480,   482,   482,
     484,   488,   492,   493,   495,   499,   500,   502,   503,   505,
     509,   512,   515,   519,   520,   524,   527,   528,   530,   530,
     530,   542,   545,   551,   556,   562,   568,   574,   575,   584,
     587,   593,   602,   611,   618,   620,   625,   630,   632,   637,
     638,   641,   643,   645,   646,   648,   649,   650,   654,   663,
     669,   670,   672,   672,   677,   679,   681,   685,   686,   687,
     690,   690,   719,   724,   724,   729,   731,   732,   734,   735,
     736,   737,   738,   739,   740,   741,   742,   743,   744,   745,
     746,   747,   748,   751,   756,   760,   760,   766,   769,   772,
     772,   779,   784,   785,   786,   787,   788,   790,   792,   793,
     795,   796,   796,   798,   799,   802,   803,   806,   810,   811,
     812,   814,   818,   819,   820,   821,   824,   825,   830,   834,
     835,   836,   837,   838,   839,   840,   841,   842,   843,   844,
     845,   846,   847,   848,   849,   849,   856,   856,   863,   864,
     865,   866,   867,   868,   869,   870,   876,   877,   881,   885,
     890,   891,   898,   899,   910,   913,   920,   924,   925,   927,
     928,   930,   931,   933,   935,   937,   942,   945,   948,   952,
     958,   965,   964,   981,   981,   997,   998,  1000,  1002,  1004,
    1000,  1011,  1012,  1012,  1018,  1021,  1024,  1031,  1040,  1050,
    1059,  1061,  1059,  1073,  1075,  1077,  1080,  1083,  1080,  1090,
    1094,  1094,  1101,  1102,  1104,  1106,  1106,  1117,  1117,  1131,
    1132,  1134,  1134,  1144,  1144,  1154,  1156,  1159,  1161,  1164,
    1164,  1172,  1181,  1186,  1187,  1192,  1197,  1201,  1206,  1207,
    1211,  1214,  1219,  1224,  1229,  1233,  1240,  1245,  1253,  1261,
    1269,  1277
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
  "'{'", "'}'", "','", "'('", "')'", "']'", "':'", "$accept",
  "file_structure", "$@1", "$@2", "$@3", "header_delimiter",
  "macro_definitions", "element_with_annotations", "namespace",
  "prerequisites", "require", "global_declarations", "typedef",
  "struct_definition", "$@4", "enum_definition", "$@5",
  "native_type_definition", "$@6", "typedef_identifier",
  "struct_element_definitions", "struct_element", "enum_value_definitions",
  "enum_values", "enum_value", "opt_enum_assignment", "scope", "constants",
  "constant_list", "constdef", "$@7", "$@8", "constant_literal",
  "variable_identifier", "variable_reference", "macro_declaration",
  "macro_type", "macrostart", "global_var", "var_decl",
  "optional_description", "argument_list", "non_empty_arguments",
  "parameter_list", "non_empty_parameters", "argument_declaration",
  "annotations", "annotation", "$@9", "annotation_value",
  "annotation_values", "native_function_definition", "$@10",
  "macro_definition", "$@11", "block", "var_decls", "statement",
  "assignment", "$@12", "shorthand_assignment", "$@13",
  "assignment_target", "shorthand_assignment_operator",
  "assignment_expression", "expression", "range_expression", "$@14",
  "range_increment", "minusminus_plusplus", "increment_expression",
  "simple_term", "constructor_expression", "unary_expression",
  "binary_expression", "@15", "@16", "condition", "value", "string",
  "break", "continue", "return_expression", "optional_bterm", "opt_num",
  "case_clauses", "case_clause", "case_selector", "case_condition",
  "label", "goto_expression", "switch_expression", "$@17",
  "for_loop_expression", "$@18", "for_increment", "for_to_clause", "$@19",
  "$@20", "$@21", "opt_for_initializer", "$@22", "for_clause",
  "in_clause_begin", "in_clause", "while", "$@23", "$@24", "local_block",
  "closing_brace", "if_expression", "$@25", "$@26", "else_clause", "$@27",
  "stmntlist", "closing_paren", "call_expression", "@28", "@29",
  "array_constructor", "@30", "map_constructor", "@31",
  "optional_map_associates", "map_associates", "map_associate", "@32",
  "function_id_or_pointer", "parameter", "type_cast", "type_name",
  "array_size", "boolean_literal", "null_literal", "float_literal",
  "integer_literal", "character_literal", "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-274)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-253)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -274,    31,    51,  -274,    98,  -274,    30,   110,  -274,   102,
    -274,  -274,    57,   135,  -274,   127,  -274,  -274,    75,   124,
      78,    85,  -274,  -274,  -274,    88,  -274,  -274,  -274,    91,
    -274,    72,    75,  -274,    93,  -274,    72,  -274,  -274,   123,
     134,    36,  -274,  -274,  -274,  -274,  -274,  -274,   145,  -274,
     115,     4,  -274,   166,   197,   124,  -274,  -274,  -274,  -274,
      18,  -274,  -274,   164,   205,   139,  -274,   525,  -274,   170,
     148,  -274,   144,   149,   124,    72,  -274,  -274,  -274,  -274,
    -274,  -274,  -274,   207,  -274,  -274,  -274,  -274,  -274,  -274,
    -274,   151,  -274,  -274,   156,  -274,   210,  -274,  -274,   213,
      48,  -274,   155,   199,   525,   525,   525,     9,    79,  -274,
    -274,   463,   166,  -274,  -274,  -274,  -274,  -274,   553,  -274,
     229,  -274,  -274,  -274,   175,   179,  -274,    17,  -274,    36,
     197,    36,  -274,   182,  -274,  -274,    32,   210,  -274,   129,
     103,   192,   190,  -274,   742,   767,   265,  -274,  -274,  -274,
    -274,    86,   246,   608,   193,  -274,   525,   525,   525,   525,
     525,   525,  -274,  -274,   525,   525,   525,   525,   525,   525,
     525,   525,   525,   525,   525,   525,   525,   525,   525,   251,
    -274,  -274,   196,  -274,  -274,  -274,   256,  -274,  -274,  -274,
    -274,   232,  -274,   206,   208,  -274,  -274,  -274,  -274,  -274,
     212,  -274,  -274,   214,   217,  -274,   525,   211,   220,  -274,
    -274,   218,   222,   224,  -274,  -274,  -274,   692,   767,   767,
     767,   191,   191,   525,   525,   120,   120,    84,   742,   742,
     742,   767,   120,   120,   265,   265,    84,    84,    84,   223,
    -274,   217,  -274,   284,    32,  -274,   152,   385,  -274,   231,
    -274,  -274,   494,  -274,  -274,   246,   281,   717,   717,  -274,
     231,  -274,  -274,  -274,   233,   236,  -274,    72,   240,    11,
     -45,   238,  -274,   298,   241,   299,   299,   525,  -274,   300,
     -13,   248,  -274,   297,   253,  -274,   104,   254,  -274,  -274,
     255,  -274,   257,  -274,  -274,  -274,  -274,   249,   273,  -274,
    -274,  -274,     0,  -274,   525,  -274,  -274,   325,   152,  -274,
    -274,  -274,    13,  -274,  -274,  -274,  -274,   525,  -274,   238,
    -274,     0,  -274,   275,   276,   692,  -274,  -274,  -274,   174,
    -274,  -274,  -274,  -274,  -274,  -274,   525,   331,  -274,  -274,
    -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,
    -274,  -274,   271,    72,   429,   637,   429,  -274,   277,  -274,
    -274,  -274,  -274,  -274,  -274,  -274,   525,   578,  -274,   280,
     525,   274,   341,  -274,  -274,  -274,  -274,   429,  -274,  -274,
     166,   166,   525,   278,   166,   249,   324,  -274,   285,  -274,
    -274,   666,  -274,  -274,  -274,  -274,  -274,   142,  -274,   429,
      26,   282,   286,   142,   297,    79,  -274,   335,  -274,   287,
    -274,  -274,  -274,  -274,  -274,   165,  -274,  -274,  -274,   346,
    -274,   296,  -274,  -274
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    12,     1,     0,    14,     0,     3,    13,     0,
      17,    15,     0,     4,    16,     0,    44,    48,     6,     0,
       0,     0,    26,    24,    28,     0,    22,    21,    23,    45,
      46,     0,     6,     8,   256,    64,     0,    18,    19,     0,
       0,     0,    20,    48,    53,    55,    56,    54,     0,     7,
      80,     0,   257,    66,    35,     0,    31,    30,    29,    47,
       0,    82,     9,     0,    80,     0,   258,   130,    65,    40,
       0,    36,    37,     0,    32,     0,   264,   263,    52,   266,
     260,   261,   262,     0,    49,   271,   270,   268,   267,   269,
      51,     0,    92,    90,     0,    11,    43,    81,   259,     0,
     181,   182,     0,   178,     0,     0,     0,     0,     0,   241,
     243,     0,     0,   127,   129,   146,   140,   149,   128,   138,
     179,   139,   239,   240,     0,     0,   180,     0,    39,     0,
       0,     0,    33,     0,   265,    50,    87,    43,    10,     0,
       0,     0,     0,   235,   142,   143,   144,    58,    57,   145,
     251,     0,   245,     0,     0,   175,     0,     0,     0,     0,
       0,     0,   166,   164,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   130,     0,
     183,   237,   181,   178,   147,    41,     0,    27,    38,    25,
      34,    85,    86,    88,     0,    91,    61,    62,    59,    60,
       0,    96,    94,     0,     0,    77,   130,     0,    74,   253,
      75,     0,     0,   246,   247,   174,   255,   131,   152,   173,
     172,   161,   162,     0,     0,   170,   171,   163,   153,   154,
     156,   151,   168,   169,   155,   157,   158,   159,   160,     0,
     148,     0,    42,     0,    87,    83,    69,     0,   141,     0,
     254,   242,   130,   249,   244,     0,   133,   167,   165,   150,
       0,    84,    89,    79,     0,    70,    71,     0,     0,     0,
      58,     0,   220,     0,     0,   189,   189,   187,    98,    96,
     119,   112,   109,     0,     0,   118,     0,     0,   105,   106,
       0,   111,     0,   104,   103,   102,   101,     0,     0,   234,
     236,    76,     0,   248,     0,   132,   238,    67,     0,    78,
     113,   216,   211,   214,   203,   215,   199,     0,   226,     0,
     200,     0,   190,     0,     0,   188,   186,   136,   135,     0,
     114,   137,    97,   112,   233,   100,     0,     0,   110,   107,
     108,   225,    95,    99,   181,   250,   134,    68,    63,    72,
     218,   207,     0,     0,     0,   177,     0,   221,     0,   184,
     185,   125,   126,   122,   123,   124,   130,     0,   115,     0,
     130,   212,     0,   223,   204,   176,   227,     0,   201,   120,
       0,     0,     0,     0,     0,     0,   229,   222,     0,   117,
     116,     0,   219,   213,   224,   230,   228,   191,   208,     0,
       0,     0,     0,   191,     0,     0,   231,   264,   197,     0,
     196,   195,   202,   192,   193,   119,   206,   205,   209,     0,
     194,     0,   198,   210
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -274,  -274,  -274,  -274,  -274,   342,  -274,  -274,  -274,  -274,
    -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,   -33,
     301,  -274,  -274,   247,  -274,  -274,   363,  -274,  -274,   337,
    -274,  -274,  -274,   -36,  -103,  -274,  -274,   244,  -274,   -17,
    -274,  -274,  -274,  -158,  -274,    70,   323,  -274,  -274,  -274,
     146,  -274,  -274,  -274,  -274,   250,  -274,  -270,  -274,  -274,
     -16,  -274,  -274,  -274,  -109,   -66,  -274,  -274,  -274,  -274,
     -11,   263,  -274,  -274,   -98,  -274,  -274,    73,  -272,  -274,
    -274,  -274,  -274,  -274,   119,    -7,  -274,  -274,  -274,  -274,
    -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,
    -274,  -274,  -274,  -274,  -274,  -274,  -274,  -274,  -264,    12,
    -274,  -274,  -274,  -274,  -274,  -273,   138,  -236,  -274,  -274,
    -274,  -274,  -274,  -274,  -274,  -274,   147,  -274,  -274,   153,
    -274,   -46,  -274,  -274,  -274,  -274,     3,  -274,   340
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    18,    33,    50,    62,     5,     7,
      11,    13,    25,    26,    40,    27,    39,    28,    41,    58,
      73,    74,    70,    71,    72,   128,   139,    20,    29,    30,
      31,   135,    84,    48,   112,   200,   140,   141,    21,   333,
     348,   264,   265,   207,   208,   266,    63,    64,    91,   193,
     194,    94,   137,    95,    96,   282,   247,   283,   284,   381,
     285,   329,   286,   366,    68,   209,   114,   256,   305,   331,
     287,   115,   116,   117,   118,   224,   223,   318,   119,   120,
     288,   289,   290,   326,   323,   402,   403,   404,   409,   291,
     292,   293,   388,   294,   354,   418,   313,   369,   405,   421,
     351,   384,   314,   352,   315,   295,   319,   377,   374,   342,
     296,   356,   386,   396,   399,   297,   300,   121,   204,   241,
     122,   151,   123,   152,   212,   213,   214,   302,   124,   210,
     125,    36,    52,    85,    86,    87,    88,    89,   126
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      53,   113,    35,   155,   149,   150,   144,   145,   146,    75,
     334,   298,   311,   153,   327,   328,   344,    76,    77,   101,
      79,    65,    80,    81,    82,   147,   134,    34,    75,  -252,
     345,     3,   316,    67,   185,    76,    77,    78,    79,   133,
      80,    81,    82,   407,   183,   408,   249,   298,   191,   358,
      56,   192,    57,   148,     4,  -121,  -121,   350,   217,   218,
     219,   220,   221,   222,    83,   154,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
      66,   186,    83,   260,   373,   312,   373,   205,    44,    45,
      83,    46,   376,   197,   -58,   147,   187,    99,   189,   385,
       8,   206,   100,    76,    77,   101,    79,   373,    80,    81,
      82,   102,   239,   387,     6,    -5,    47,     9,   298,   198,
     298,    12,  -252,   148,    61,   257,   258,    14,   199,   373,
     103,   414,    22,    23,    32,   406,   298,    24,    34,    15,
     250,   298,   196,    34,   280,   104,   105,    16,    37,   106,
     107,   108,   178,   179,   109,    38,    17,   110,    42,  -130,
     111,    51,   -73,   298,    43,    92,    34,   263,   298,   160,
     161,   330,   336,   337,    93,   166,   -93,   -93,   -93,   325,
     280,   400,   401,   173,   174,   175,   176,   177,   178,   179,
      99,    60,   327,   328,    54,   182,    76,    77,   101,    79,
     267,    80,    81,    82,   102,    55,   346,   361,   362,   363,
     364,   365,    67,    69,    61,    98,   127,   130,   205,   355,
     129,   131,    16,   183,   134,   136,   138,   142,    99,   143,
     281,   309,   206,   100,    76,    77,   101,    79,   367,    80,
      81,    82,   102,    83,   108,   -57,   166,   109,   180,   181,
     110,   280,   190,   280,   173,   174,   175,   176,   177,   178,
     179,   103,   267,   201,   203,   211,   353,   240,   216,   280,
    -252,   389,   390,   242,   280,   393,   104,   105,   243,   244,
     106,   107,   108,   245,   391,   109,   246,   251,   110,   248,
    -130,   111,   -73,   252,   254,   253,   280,   255,   268,   259,
     379,   280,   415,   261,   383,   269,   299,   304,   307,   308,
     310,    34,   317,   270,   320,   321,   322,   371,   332,  -243,
     166,   341,   102,   335,   338,   339,   271,   340,   272,   273,
     175,   176,   177,   178,   179,   274,  -232,  -232,   275,   276,
     277,   148,   268,   343,   347,   359,   360,   368,   370,   269,
     382,  -217,   378,   392,   395,    34,   397,   270,   412,   411,
    -243,   419,   108,   422,   420,   109,   102,   278,   279,  -232,
     271,   423,   272,   273,    49,   132,    19,   188,   349,   274,
      59,   195,   275,   276,   277,   148,   268,    97,   184,   416,
     262,   202,   357,   269,   417,   324,   413,   394,   306,    34,
      90,   270,   303,   410,     0,   301,   108,     0,     0,   109,
     102,   278,   279,   -96,   271,     0,   272,   273,     0,     0,
       0,     0,     0,   274,     0,     0,   275,   276,   277,   148,
     268,     0,     0,     0,     0,     0,     0,   269,     0,     0,
       0,     0,     0,    34,     0,   270,     0,     0,     0,     0,
     108,     0,     0,   109,   102,   278,   279,  -232,   271,     0,
     272,   273,     0,     0,     0,     0,     0,   274,     0,     0,
     275,   276,   277,   148,    99,     0,     0,    34,     0,   100,
      76,    77,   101,    79,     0,    80,    81,    82,   102,     0,
       0,     0,     0,     0,   108,     0,     0,   109,     0,   278,
     372,     0,     0,     0,     0,    99,     0,   103,     0,   206,
     100,    76,    77,   101,    79,     0,    80,    81,    82,   102,
       0,     0,   104,   105,     0,     0,   106,   107,   108,     0,
       0,   109,     0,     0,   110,     0,    99,   111,   103,     0,
       0,   100,    76,    77,   101,    79,     0,    80,    81,    82,
     102,     0,     0,   104,   105,     0,     0,   106,   107,   108,
       0,     0,   109,     0,     0,   110,     0,     0,   111,   103,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   156,
       0,     0,     0,     0,   104,   105,     0,     0,   106,   107,
     108,     0,     0,   109,     0,     0,   110,     0,   157,   111,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     168,   169,     0,   170,   171,   172,   173,   174,   175,   176,
     177,   178,   179,   157,     0,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,     0,   170,   171,
     172,   173,   174,   175,   176,   177,   178,   179,     0,     0,
       0,     0,     0,   157,   380,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,     0,   170,   171,
     172,   173,   174,   175,   176,   177,   178,   179,     0,     0,
       0,     0,   157,   215,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,     0,   170,   171,   172,
     173,   174,   175,   176,   177,   178,   179,     0,     0,     0,
       0,   157,   375,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,     0,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,   398,   157,     0,   158,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   168,
     169,     0,   170,   171,   172,   173,   174,   175,   176,   177,
     178,   179,   157,     0,   158,   159,   160,   161,     0,     0,
     164,   165,   166,   167,   168,   169,     0,   170,   171,   172,
     173,   174,   175,   176,   177,   178,   179,   157,     0,   158,
     159,   160,   161,     0,     0,   164,   165,   166,     0,     0,
       0,     0,   170,   171,   172,   173,   174,   175,   176,   177,
     178,   179,  -253,     0,  -253,  -253,   160,   161,     0,     0,
     164,   165,   166,     0,     0,     0,     0,  -253,   171,   172,
     173,   174,   175,   176,   177,   178,   179
};

static const yytype_int16 yycheck[] =
{
      36,    67,    19,   112,   107,   108,   104,   105,   106,    55,
     283,   247,     1,   111,    27,    28,    16,    17,    18,    19,
      20,    17,    22,    23,    24,    16,    17,    14,    74,    74,
     302,     0,    77,    46,    17,    17,    18,    19,    20,    75,
      22,    23,    24,    17,    44,    19,   204,   283,    16,   321,
      14,    19,    16,    44,     3,    68,    69,    44,   156,   157,
     158,   159,   160,   161,    64,   111,   164,   165,   166,   167,
     168,   169,   170,   171,   172,   173,   174,   175,   176,   177,
      76,    64,    64,   241,   354,    74,   356,     1,    16,    17,
      64,    19,   356,   139,    46,    16,   129,    11,   131,   372,
      70,    15,    16,    17,    18,    19,    20,   377,    22,    23,
      24,    25,   178,   377,    16,     0,    44,     7,   354,    16,
     356,    19,    74,    44,     9,   223,   224,    70,    25,   399,
      44,   404,     5,     6,    59,   399,   372,    10,    14,     4,
     206,   377,    13,    14,   247,    59,    60,    12,    70,    63,
      64,    65,    68,    69,    68,    70,    21,    71,    70,    73,
      74,    68,    76,   399,    73,     1,    14,    15,   404,    49,
      50,   280,    68,    69,    10,    55,    12,    13,    14,   277,
     283,    39,    40,    63,    64,    65,    66,    67,    68,    69,
      11,    46,    27,    28,    71,    16,    17,    18,    19,    20,
     246,    22,    23,    24,    25,    71,   304,    33,    34,    35,
      36,    37,    46,    16,     9,    76,    46,    73,     1,   317,
      72,    72,    12,    44,    17,    74,    70,    14,    11,    74,
     247,   267,    15,    16,    17,    18,    19,    20,   336,    22,
      23,    24,    25,    64,    65,    46,    55,    68,    19,    74,
      71,   354,    70,   356,    63,    64,    65,    66,    67,    68,
      69,    44,   308,    71,    74,    19,   312,    16,    75,   372,
      74,   380,   381,    17,   377,   384,    59,    60,    46,    73,
      63,    64,    65,    75,   382,    68,    74,    76,    71,    75,
      73,    74,    75,    73,    72,    77,   399,    73,     1,    76,
     366,   404,   405,    19,   370,     8,    75,    26,    75,    73,
      70,    14,    74,    16,    16,    74,    17,   353,    70,    19,
      55,    72,    25,    70,    70,    70,    29,    70,    31,    32,
      65,    66,    67,    68,    69,    38,    39,    40,    41,    42,
      43,    44,     1,    70,    19,    70,    70,    16,    77,     8,
      70,    77,    75,    75,    30,    14,    71,    16,    72,    77,
      19,    26,    65,    17,    77,    68,    25,    70,    71,    72,
      29,    75,    31,    32,    32,    74,    13,   130,   308,    38,
      43,   137,    41,    42,    43,    44,     1,    64,   125,   405,
     244,   141,   319,     8,   405,   276,   403,   385,   260,    14,
      60,    16,   255,   400,    -1,   252,    65,    -1,    -1,    68,
      25,    70,    71,    72,    29,    -1,    31,    32,    -1,    -1,
      -1,    -1,    -1,    38,    -1,    -1,    41,    42,    43,    44,
       1,    -1,    -1,    -1,    -1,    -1,    -1,     8,    -1,    -1,
      -1,    -1,    -1,    14,    -1,    16,    -1,    -1,    -1,    -1,
      65,    -1,    -1,    68,    25,    70,    71,    72,    29,    -1,
      31,    32,    -1,    -1,    -1,    -1,    -1,    38,    -1,    -1,
      41,    42,    43,    44,    11,    -1,    -1,    14,    -1,    16,
      17,    18,    19,    20,    -1,    22,    23,    24,    25,    -1,
      -1,    -1,    -1,    -1,    65,    -1,    -1,    68,    -1,    70,
      71,    -1,    -1,    -1,    -1,    11,    -1,    44,    -1,    15,
      16,    17,    18,    19,    20,    -1,    22,    23,    24,    25,
      -1,    -1,    59,    60,    -1,    -1,    63,    64,    65,    -1,
      -1,    68,    -1,    -1,    71,    -1,    11,    74,    44,    -1,
      -1,    16,    17,    18,    19,    20,    -1,    22,    23,    24,
      25,    -1,    -1,    59,    60,    -1,    -1,    63,    64,    65,
      -1,    -1,    68,    -1,    -1,    71,    -1,    -1,    74,    44,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,
      -1,    -1,    -1,    -1,    59,    60,    -1,    -1,    63,    64,
      65,    -1,    -1,    68,    -1,    -1,    71,    -1,    45,    74,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    45,    -1,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    -1,    -1,
      -1,    -1,    -1,    45,    76,    47,    48,    49,    50,    51,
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
       0,    79,    80,     0,     3,    86,    16,    87,    70,     7,
      81,    88,    19,    89,    70,     4,    12,    21,    82,   104,
     105,   116,     5,     6,    10,    90,    91,    93,    95,   106,
     107,   108,    59,    83,    14,   117,   209,    70,    70,    94,
      92,    96,    70,    73,    16,    17,    19,    44,   111,    83,
      84,    68,   210,   111,    71,    71,    14,    16,    97,   107,
      46,     9,    85,   124,   125,    17,    76,    46,   142,    16,
     100,   101,   102,    98,    99,   209,    17,    18,    19,    20,
      22,    23,    24,    64,   110,   211,   212,   213,   214,   215,
     216,   126,     1,    10,   129,   131,   132,   124,    76,    11,
      16,    19,    25,    44,    59,    60,    63,    64,    65,    68,
      71,    74,   112,   143,   144,   149,   150,   151,   152,   156,
     157,   195,   198,   200,   206,   208,   216,    46,   103,    72,
      73,    72,    98,   111,    17,   109,    74,   130,    70,   104,
     114,   115,    14,    74,   152,   152,   152,    16,    44,   112,
     112,   199,   201,   152,   209,   142,    26,    45,    47,    48,
      49,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      19,    74,    16,    44,   149,    17,    64,    97,   101,    97,
      70,    16,    19,   127,   128,   115,    13,   209,    16,    25,
     113,    71,   133,    74,   196,     1,    15,   121,   122,   143,
     207,    19,   202,   203,   204,    75,    75,   152,   152,   152,
     152,   152,   152,   154,   153,   152,   152,   152,   152,   152,
     152,   152,   152,   152,   152,   152,   152,   152,   152,   143,
      16,   197,    17,    46,    73,    75,    74,   134,    75,   121,
     143,    76,    73,    77,    72,    73,   145,   152,   152,    76,
     121,    19,   128,    15,   119,   120,   123,   209,     1,     8,
      16,    29,    31,    32,    38,    41,    42,    43,    70,    71,
     112,   117,   133,   135,   136,   138,   140,   148,   158,   159,
     160,   167,   168,   169,   171,   183,   188,   193,   195,    75,
     194,   207,   205,   204,    26,   146,   194,    75,    73,   111,
      70,     1,    74,   174,   180,   182,    77,    74,   155,   184,
      16,    74,    17,   162,   162,   152,   161,    27,    28,   139,
     142,   147,    70,   117,   193,    70,    68,    69,    70,    70,
      70,    72,   187,    70,    16,   156,   152,    19,   118,   123,
      44,   178,   181,   209,   172,   152,   189,   155,   156,    70,
      70,    33,    34,    35,    36,    37,   141,   152,    16,   175,
      77,   111,    71,   135,   186,    75,   186,   185,    75,   143,
      76,   137,    70,   143,   179,   193,   190,   186,   170,   142,
     142,   152,    75,   142,   187,    30,   191,    71,    70,   192,
      39,    40,   163,   164,   165,   176,   186,    17,    19,   166,
     214,    77,    72,   163,   193,   112,   138,   148,   173,    26,
      77,   177,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    78,    80,    81,    82,    79,    83,    83,    84,    84,
      85,    85,    86,    86,    87,    87,    88,    89,    89,    89,
      89,    90,    90,    90,    92,    91,    94,    93,    96,    95,
      97,    97,    98,    98,    99,   100,   100,   101,   101,   102,
     103,   103,   103,   104,   104,   105,   106,   106,   108,   109,
     107,   110,   110,   111,   111,   111,   111,   112,   112,   113,
     113,   114,   114,   115,   116,   117,   117,   118,   118,   119,
     119,   120,   120,   121,   121,   122,   122,   122,   123,   123,
     124,   124,   126,   125,   127,   127,   127,   128,   128,   128,
     130,   129,   129,   132,   131,   133,   134,   134,   135,   135,
     135,   135,   135,   135,   135,   135,   135,   135,   135,   135,
     135,   135,   135,   135,   136,   137,   136,   136,   136,   139,
     138,   140,   141,   141,   141,   141,   141,   142,   143,   143,
     144,   145,   144,   146,   146,   147,   147,   148,   149,   149,
     149,   150,   151,   151,   151,   151,   152,   152,   152,   152,
     152,   152,   152,   152,   152,   152,   152,   152,   152,   152,
     152,   152,   152,   152,   153,   152,   154,   152,   152,   152,
     152,   152,   152,   152,   152,   152,   155,   155,   156,   156,
     156,   156,   157,   157,   158,   159,   160,   161,   161,   162,
     162,   163,   163,   164,   165,   165,   166,   166,   166,   167,
     168,   170,   169,   172,   171,   173,   173,   175,   176,   177,
     174,   178,   179,   178,   180,   180,   180,   181,   181,   182,
     184,   185,   183,   186,   186,   187,   189,   190,   188,   191,
     192,   191,   193,   193,   194,   196,   195,   197,   195,   195,
     195,   199,   198,   201,   200,   202,   202,   203,   203,   205,
     204,   206,   206,   207,   207,   208,   209,   209,   210,   210,
     211,   211,   212,   213,   214,   214,   215,   216,   216,   216,
     216,   216
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     0,     8,     0,     2,     0,     2,
       3,     2,     0,     3,     0,     2,     3,     0,     3,     3,
       4,     1,     1,     1,     0,     6,     0,     6,     0,     3,
       1,     1,     1,     2,     3,     0,     1,     1,     3,     2,
       0,     2,     3,     0,     1,     2,     1,     3,     0,     0,
       5,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     6,     2,     3,     2,     0,     1,     0,
       1,     1,     3,     0,     1,     1,     3,     1,     2,     1,
       0,     2,     0,     5,     3,     1,     1,     0,     1,     3,
       0,     3,     1,     0,     3,     4,     0,     3,     1,     2,
       2,     1,     1,     1,     1,     1,     1,     2,     2,     1,
       2,     1,     1,     2,     2,     0,     5,     5,     1,     0,
       4,     1,     1,     1,     1,     1,     1,     2,     1,     1,
       0,     0,     5,     0,     2,     1,     1,     2,     1,     1,
       1,     4,     2,     2,     2,     2,     1,     2,     3,     1,
       4,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     0,     4,     0,     4,     3,     3,
       3,     3,     3,     3,     3,     2,     3,     2,     1,     1,
       1,     1,     1,     2,     3,     3,     2,     0,     1,     0,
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
#line 429 "Parser.y"
                {
				init_header();
			}
#line 2331 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 432 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2341 "parser.c"
    break;

  case 4: /* $@3: %empty  */
#line 437 "Parser.y"
                                            {
				finalize_header();
			}
#line 2349 "parser.c"
    break;

  case 12: /* namespace: %empty  */
#line 453 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT);
			}
#line 2357 "parser.c"
    break;

  case 13: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 456 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2366 "parser.c"
    break;

  case 16: /* require: T_REQUIRE T_STRING ';'  */
#line 464 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2375 "parser.c"
    break;

  case 24: /* $@4: %empty  */
#line 478 "Parser.y"
                            { parser_startTypeDescriptor(0); }
#line 2381 "parser.c"
    break;

  case 26: /* $@5: %empty  */
#line 480 "Parser.y"
                        { parser_startTypeDescriptor(1); }
#line 2387 "parser.c"
    break;

  case 28: /* $@6: %empty  */
#line 482 "Parser.y"
                                 { parser_startTypeDescriptor(0); }
#line 2393 "parser.c"
    break;

  case 30: /* typedef_identifier: T_IDENT  */
#line 484 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2401 "parser.c"
    break;

  case 31: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 488 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2409 "parser.c"
    break;

  case 34: /* struct_element: type_name variable_identifier ';'  */
#line 495 "Parser.y"
                                                  {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[-2].num);
			}
#line 2417 "parser.c"
    break;

  case 39: /* enum_value: T_IDENT opt_enum_assignment  */
#line 505 "Parser.y"
                                            {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[0].num);
			}
#line 2425 "parser.c"
    break;

  case 40: /* opt_enum_assignment: %empty  */
#line 509 "Parser.y"
                     {
				yyval.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2433 "parser.c"
    break;

  case 41: /* opt_enum_assignment: T_ASSIGN T_NUM  */
#line 512 "Parser.y"
                                         {
				yyval.num = yyvsp[0].num;
			}
#line 2441 "parser.c"
    break;

  case 42: /* opt_enum_assignment: T_ASSIGN '-' T_NUM  */
#line 515 "Parser.y"
                                             {
				yyval.num = -yyvsp[0].num;
			}
#line 2449 "parser.c"
    break;

  case 43: /* scope: %empty  */
#line 519 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2455 "parser.c"
    break;

  case 44: /* scope: T_STATIC  */
#line 520 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2461 "parser.c"
    break;

  case 48: /* $@7: %empty  */
#line 530 "Parser.y"
                { _bDefiningConst = 1; }
#line 2467 "parser.c"
    break;

  case 49: /* $@8: %empty  */
#line 530 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2473 "parser.c"
    break;

  case 50: /* constdef: $@7 variable_identifier T_ASSIGN constant_literal $@8  */
#line 531 "Parser.y"
                        {
				BOOL bString = (yyvsp[-1].v.type == PKS_VT_STRING);
				sym_createSymbol(_currentIdentifierContext, yyvsp[-3].ident.s,
					S_CONSTANT, yyvsp[-1].v.type, yyvsp[-1].v.data, 0);
				freeident(&yyvsp[-3].ident);
				if (bString) {
					freeitem(&yyvsp[-1].v.data.string);
				}
			}
#line 2487 "parser.c"
    break;

  case 51: /* constant_literal: simple_literal  */
#line 542 "Parser.y"
                                       { 
				yyval.v = yyvsp[0].v; 
			}
#line 2495 "parser.c"
    break;

  case 52: /* constant_literal: T_STRING  */
#line 545 "Parser.y"
                                        {
				yyval.v.data.string = yyvsp[0].ident.s;
				yyval.v.type = PKS_VT_STRING;
			}
#line 2504 "parser.c"
    break;

  case 53: /* variable_identifier: T_IDENT  */
#line 551 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.ident.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2514 "parser.c"
    break;

  case 54: /* variable_identifier: T_VARIABLE  */
#line 556 "Parser.y"
                                     {
				yyerror("Illegal redefinition of variable %s.", yyvsp[0].ident.s);
				freeident(&yyvsp[0].ident);
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2525 "parser.c"
    break;

  case 55: /* variable_identifier: T_NUM  */
#line 562 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = NULL;
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2536 "parser.c"
    break;

  case 56: /* variable_identifier: T_STRING  */
#line 568 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2545 "parser.c"
    break;

  case 57: /* variable_reference: T_VARIABLE  */
#line 574 "Parser.y"
                                        {	yyval.ident = yyvsp[0].ident; }
#line 2551 "parser.c"
    break;

  case 58: /* variable_reference: T_IDENT  */
#line 575 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
			}
#line 2562 "parser.c"
    break;

  case 59: /* macro_declaration: T_IDENT  */
#line 584 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2570 "parser.c"
    break;

  case 60: /* macro_declaration: T_FUNC  */
#line 587 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2580 "parser.c"
    break;

  case 61: /* macro_type: scope T_VOID  */
#line 593 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2593 "parser.c"
    break;

  case 62: /* macro_type: scope type_name  */
#line 602 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2606 "parser.c"
    break;

  case 63: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 612 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2616 "parser.c"
    break;

  case 65: /* var_decl: type_name variable_identifier assignment_expression  */
#line 620 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
			}
#line 2627 "parser.c"
    break;

  case 66: /* var_decl: type_name variable_identifier  */
#line 625 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
			}
#line 2636 "parser.c"
    break;

  case 68: /* optional_description: T_STRING  */
#line 632 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2645 "parser.c"
    break;

  case 77: /* non_empty_parameters: error  */
#line 650 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2653 "parser.c"
    break;

  case 78: /* argument_declaration: type_name variable_identifier  */
#line 654 "Parser.y"
                                                    {
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[-1].ident.type, yyvsp[0].ident.s);
				} else {
					sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {_nparam}, _localVariableIndex);
					bytecode_defineVariable(_currentBytecodeBuffer, yyvsp[0].ident.s,C_DEFINE_PARAMETER, yyvsp[-1].ident.type,_nparam, _localVariableIndex++);
				}
				freeident(&yyvsp[0].ident);
				_nparam++;
			}
#line 2668 "parser.c"
    break;

  case 79: /* argument_declaration: T_ELLIPSIS  */
#line 663 "Parser.y"
                                       {
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...");
				}
			}
#line 2678 "parser.c"
    break;

  case 82: /* $@9: %empty  */
#line 672 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2687 "parser.c"
    break;

  case 84: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 677 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2695 "parser.c"
    break;

  case 85: /* annotation_value: T_IDENT  */
#line 679 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2703 "parser.c"
    break;

  case 86: /* annotation_value: T_STRING  */
#line 681 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2711 "parser.c"
    break;

  case 90: /* $@10: %empty  */
#line 690 "Parser.y"
                                         {
					init_native();
				}
#line 2719 "parser.c"
    break;

  case 91: /* native_function_definition: T_NATIVE $@10 macrostart  */
#line 692 "Parser.y"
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
#line 2752 "parser.c"
    break;

  case 92: /* native_function_definition: error  */
#line 719 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 2761 "parser.c"
    break;

  case 93: /* $@11: %empty  */
#line 724 "Parser.y"
                  { init_macroDefinition(); }
#line 2767 "parser.c"
    break;

  case 94: /* macro_definition: $@11 macrostart block  */
#line 725 "Parser.y"
                                                 {
				parser_finalizeMacroDefinition(&yyvsp[-1]);
			}
#line 2775 "parser.c"
    break;

  case 99: /* statement: call_expression ';'  */
#line 735 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2781 "parser.c"
    break;

  case 100: /* statement: assignment ';'  */
#line 736 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2787 "parser.c"
    break;

  case 101: /* statement: if_expression  */
#line 737 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2793 "parser.c"
    break;

  case 102: /* statement: while  */
#line 738 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2799 "parser.c"
    break;

  case 103: /* statement: for_loop_expression  */
#line 739 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2805 "parser.c"
    break;

  case 104: /* statement: switch_expression  */
#line 740 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2811 "parser.c"
    break;

  case 109: /* statement: block  */
#line 745 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2817 "parser.c"
    break;

  case 110: /* statement: increment_expression ';'  */
#line 746 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2823 "parser.c"
    break;

  case 112: /* statement: var_decl  */
#line 748 "Parser.y"
                                   {
				yyerror("Variable declarations outside method variable declaration section not yet supported.");
			}
#line 2831 "parser.c"
    break;

  case 113: /* statement: error ';'  */
#line 751 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 2840 "parser.c"
    break;

  case 114: /* assignment: variable_reference assignment_expression  */
#line 756 "Parser.y"
                                                     {
				parser_emitAssignment(&yyvsp[-1].ident);
			}
#line 2848 "parser.c"
    break;

  case 115: /* $@12: %empty  */
#line 760 "Parser.y"
                                                      {
				parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 2856 "parser.c"
    break;

  case 116: /* assignment: assignment_target '.' T_IDENT $@12 assignment_expression  */
#line 762 "Parser.y"
                                                {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 2864 "parser.c"
    break;

  case 117: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 766 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 2872 "parser.c"
    break;

  case 119: /* $@13: %empty  */
#line 772 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident);
			}
#line 2880 "parser.c"
    break;

  case 120: /* shorthand_assignment: variable_reference $@13 shorthand_assignment_operator expression  */
#line 774 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].binop});
				parser_emitAssignment(&yyvsp[-3].ident);
			}
#line 2889 "parser.c"
    break;

  case 121: /* assignment_target: variable_reference  */
#line 779 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident);
			}
#line 2897 "parser.c"
    break;

  case 122: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 784 "Parser.y"
                                         { yyval.binop = BIN_MUL; }
#line 2903 "parser.c"
    break;

  case 123: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 785 "Parser.y"
                                          { yyval.binop = BIN_DIV; }
#line 2909 "parser.c"
    break;

  case 124: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 786 "Parser.y"
                                          { yyval.binop = BIN_MOD; }
#line 2915 "parser.c"
    break;

  case 125: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 787 "Parser.y"
                                           { yyval.binop = BIN_ADD; }
#line 2921 "parser.c"
    break;

  case 126: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 788 "Parser.y"
                                            { yyval.binop = BIN_SUB; }
#line 2927 "parser.c"
    break;

  case 127: /* assignment_expression: T_ASSIGN expression  */
#line 790 "Parser.y"
                                                { yyval.v = yyvsp[0].v;	}
#line 2933 "parser.c"
    break;

  case 128: /* expression: binary_expression  */
#line 792 "Parser.y"
                              { yyval.v = yyvsp[0].v; }
#line 2939 "parser.c"
    break;

  case 131: /* $@14: %empty  */
#line 796 "Parser.y"
                                                                       { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 2945 "parser.c"
    break;

  case 134: /* range_increment: T_DOTDOT binary_expression  */
#line 799 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 2951 "parser.c"
    break;

  case 135: /* minusminus_plusplus: T_MINUSMINUS  */
#line 802 "Parser.y"
                                     { yyval.num = -1; }
#line 2957 "parser.c"
    break;

  case 136: /* minusminus_plusplus: T_PLUSPLUS  */
#line 803 "Parser.y"
                                     { yyval.num = 1; }
#line 2963 "parser.c"
    break;

  case 137: /* increment_expression: variable_reference minusminus_plusplus  */
#line 806 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].ident.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].num);
			}
#line 2971 "parser.c"
    break;

  case 138: /* simple_term: value  */
#line 810 "Parser.y"
                      { yyval.v = yyvsp[0].v; }
#line 2977 "parser.c"
    break;

  case 141: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 814 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
			}
#line 2985 "parser.c"
    break;

  case 142: /* unary_expression: '!' binary_expression  */
#line 818 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT}); }
#line 2991 "parser.c"
    break;

  case 143: /* unary_expression: '~' binary_expression  */
#line 819 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); }
#line 2997 "parser.c"
    break;

  case 144: /* unary_expression: '+' binary_expression  */
#line 820 "Parser.y"
                                                { yyval.v = yyvsp[0].v; }
#line 3003 "parser.c"
    break;

  case 145: /* unary_expression: '-' variable_reference  */
#line 821 "Parser.y"
                                                 { _currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].v, -1); }
#line 3009 "parser.c"
    break;

  case 146: /* binary_expression: simple_term  */
#line 824 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3015 "parser.c"
    break;

  case 147: /* binary_expression: type_cast simple_term  */
#line 825 "Parser.y"
                                                {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyval.binop);
			}
#line 3024 "parser.c"
    break;

  case 148: /* binary_expression: binary_expression '.' T_IDENT  */
#line 830 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3033 "parser.c"
    break;

  case 150: /* binary_expression: binary_expression '[' expression ']'  */
#line 835 "Parser.y"
                                                               { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); }
#line 3039 "parser.c"
    break;

  case 151: /* binary_expression: binary_expression '~' binary_expression  */
#line 836 "Parser.y"
                                                                    { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); }
#line 3045 "parser.c"
    break;

  case 152: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 837 "Parser.y"
                                                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); }
#line 3051 "parser.c"
    break;

  case 153: /* binary_expression: binary_expression '&' binary_expression  */
#line 838 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); }
#line 3057 "parser.c"
    break;

  case 154: /* binary_expression: binary_expression '|' binary_expression  */
#line 839 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); }
#line 3063 "parser.c"
    break;

  case 155: /* binary_expression: binary_expression '+' binary_expression  */
#line 840 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3069 "parser.c"
    break;

  case 156: /* binary_expression: binary_expression '^' binary_expression  */
#line 841 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); }
#line 3075 "parser.c"
    break;

  case 157: /* binary_expression: binary_expression '-' binary_expression  */
#line 842 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); }
#line 3081 "parser.c"
    break;

  case 158: /* binary_expression: binary_expression '*' binary_expression  */
#line 843 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); }
#line 3087 "parser.c"
    break;

  case 159: /* binary_expression: binary_expression '/' binary_expression  */
#line 844 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3093 "parser.c"
    break;

  case 160: /* binary_expression: binary_expression '%' binary_expression  */
#line 845 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3099 "parser.c"
    break;

  case 161: /* binary_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 846 "Parser.y"
                                                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3105 "parser.c"
    break;

  case 162: /* binary_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 847 "Parser.y"
                                                                            { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3111 "parser.c"
    break;

  case 163: /* binary_expression: binary_expression T_POWER_TO binary_expression  */
#line 848 "Parser.y"
                                                                         { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3117 "parser.c"
    break;

  case 164: /* @15: %empty  */
#line 849 "Parser.y"
                                                  {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.num = _shortcutJumpLevel++;
			}
#line 3126 "parser.c"
    break;

  case 165: /* binary_expression: binary_expression T_AND @15 binary_expression  */
#line 852 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].num);
			}
#line 3135 "parser.c"
    break;

  case 166: /* @16: %empty  */
#line 856 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.num = _shortcutJumpLevel++;
			}
#line 3144 "parser.c"
    break;

  case 167: /* binary_expression: binary_expression T_OR @16 binary_expression  */
#line 859 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].num);
			}
#line 3153 "parser.c"
    break;

  case 168: /* binary_expression: binary_expression '<' binary_expression  */
#line 863 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3159 "parser.c"
    break;

  case 169: /* binary_expression: binary_expression '>' binary_expression  */
#line 864 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3165 "parser.c"
    break;

  case 170: /* binary_expression: binary_expression T_LE binary_expression  */
#line 865 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3171 "parser.c"
    break;

  case 171: /* binary_expression: binary_expression T_GE binary_expression  */
#line 866 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3177 "parser.c"
    break;

  case 172: /* binary_expression: binary_expression T_EQ binary_expression  */
#line 867 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3183 "parser.c"
    break;

  case 173: /* binary_expression: binary_expression T_NE binary_expression  */
#line 868 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3189 "parser.c"
    break;

  case 174: /* binary_expression: '(' binary_expression ')'  */
#line 869 "Parser.y"
                                                        { yyval.v = yyvsp[-1].v; }
#line 3195 "parser.c"
    break;

  case 175: /* binary_expression: variable_reference assignment_expression  */
#line 870 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident);
			}
#line 3203 "parser.c"
    break;

  case 177: /* condition: '(' binary_expression  */
#line 877 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3211 "parser.c"
    break;

  case 178: /* value: T_VARIABLE  */
#line 881 "Parser.y"
                           {
				parser_emitPushVariable(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3220 "parser.c"
    break;

  case 179: /* value: string  */
#line 885 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[0].ident);
			}
#line 3230 "parser.c"
    break;

  case 180: /* value: simple_literal  */
#line 890 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3236 "parser.c"
    break;

  case 181: /* value: T_IDENT  */
#line 891 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident);
				freeident(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3247 "parser.c"
    break;

  case 182: /* string: T_STRING  */
#line 898 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3253 "parser.c"
    break;

  case 183: /* string: string T_STRING  */
#line 899 "Parser.y"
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
#line 3268 "parser.c"
    break;

  case 184: /* break: T_BREAK opt_num ';'  */
#line 911 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].num,BRA_ALWAYS); }
#line 3274 "parser.c"
    break;

  case 185: /* continue: T_CONTINUE opt_num ';'  */
#line 913 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].num,BRA_ALWAYS); 
			}
#line 3284 "parser.c"
    break;

  case 186: /* return_expression: T_RETURN optional_bterm  */
#line 920 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3292 "parser.c"
    break;

  case 189: /* opt_num: %empty  */
#line 927 "Parser.y"
                {	yyval.num = 1;	}
#line 3298 "parser.c"
    break;

  case 190: /* opt_num: T_NUM  */
#line 928 "Parser.y"
                                {	yyval.num = yyvsp[0].num; }
#line 3304 "parser.c"
    break;

  case 195: /* case_selector: T_DEFAULT ':'  */
#line 937 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3312 "parser.c"
    break;

  case 196: /* case_condition: integer_literal  */
#line 942 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].v.data.longValue});
			}
#line 3320 "parser.c"
    break;

  case 197: /* case_condition: T_STRING  */
#line 945 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3328 "parser.c"
    break;

  case 198: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 948 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].num, .range.r_end=yyvsp[0].num});
			}
#line 3336 "parser.c"
    break;

  case 199: /* label: T_IDENT ':'  */
#line 952 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3345 "parser.c"
    break;

  case 200: /* goto_expression: T_GOTO T_IDENT  */
#line 958 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3354 "parser.c"
    break;

  case 201: /* $@17: %empty  */
#line 965 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3364 "parser.c"
    break;

  case 202: /* switch_expression: T_SWITCH '(' value ')' $@17 '{' case_clauses '}'  */
#line 971 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3377 "parser.c"
    break;

  case 203: /* $@18: %empty  */
#line 981 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3386 "parser.c"
    break;

  case 204: /* for_loop_expression: T_FOR for_clause $@18 local_block  */
#line 984 "Parser.y"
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
#line 3403 "parser.c"
    break;

  case 207: /* $@19: %empty  */
#line 1000 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3411 "parser.c"
    break;

  case 208: /* $@20: %empty  */
#line 1002 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3419 "parser.c"
    break;

  case 209: /* $@21: %empty  */
#line 1004 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3428 "parser.c"
    break;

  case 210: /* for_to_clause: '(' opt_for_initializer $@19 ';' binary_expression ';' $@20 for_increment $@21 ')'  */
#line 1007 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3436 "parser.c"
    break;

  case 212: /* $@22: %empty  */
#line 1012 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3444 "parser.c"
    break;

  case 213: /* opt_for_initializer: type_name variable_identifier $@22 assignment_expression  */
#line 1014 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3452 "parser.c"
    break;

  case 214: /* for_clause: for_to_clause  */
#line 1018 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3460 "parser.c"
    break;

  case 215: /* for_clause: in_clause  */
#line 1021 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3468 "parser.c"
    break;

  case 216: /* for_clause: error  */
#line 1024 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3479 "parser.c"
    break;

  case 217: /* in_clause_begin: type_name variable_identifier  */
#line 1031 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3492 "parser.c"
    break;

  case 218: /* in_clause_begin: T_VARIABLE  */
#line 1040 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3506 "parser.c"
    break;

  case 219: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1050 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3519 "parser.c"
    break;

  case 220: /* $@23: %empty  */
#line 1059 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3527 "parser.c"
    break;

  case 221: /* $@24: %empty  */
#line 1061 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3536 "parser.c"
    break;

  case 222: /* while: T_WHILE $@23 condition $@24 local_block  */
#line 1064 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3548 "parser.c"
    break;

  case 226: /* $@25: %empty  */
#line 1080 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 3557 "parser.c"
    break;

  case 227: /* $@26: %empty  */
#line 1083 "Parser.y"
                                      {
				_iflevel--;
			}
#line 3565 "parser.c"
    break;

  case 228: /* if_expression: T_IF condition $@25 local_block $@26 else_clause  */
#line 1085 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3574 "parser.c"
    break;

  case 229: /* else_clause: %empty  */
#line 1090 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3583 "parser.c"
    break;

  case 230: /* $@27: %empty  */
#line 1094 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3593 "parser.c"
    break;

  case 235: /* @28: %empty  */
#line 1106 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.funcp = yyvsp[-1].funcp;
			}
#line 3605 "parser.c"
    break;

  case 236: /* call_expression: T_FUNC '(' @28 parameter_list closing_paren  */
#line 1112 "Parser.y"
                                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,(GENERIC_DATA){function_getIndexOfFunction(yyvsp[-4].funcp)}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
				_currentNativeMethodCalled = 0;
			}
#line 3615 "parser.c"
    break;

  case 237: /* @29: %empty  */
#line 1117 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.funcp = 0;
			}
#line 3626 "parser.c"
    break;

  case 238: /* call_expression: function_id_or_pointer '(' @29 parameter_list closing_paren  */
#line 1122 "Parser.y"
                                                       {
				if (yyvsp[-4].ident.operation == C_MACRO_REF_LOCAL) {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, yyvsp[-4].ident.operation,(GENERIC_DATA){.intValue = yyvsp[-4].ident.heapIndex}, *_currentFunctionCallParamIndexP);
				} else {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, yyvsp[-4].ident.operation,(GENERIC_DATA){.string = yyvsp[-4].ident.s}, *_currentFunctionCallParamIndexP);
					freeident(&yyvsp[-4].ident);
				}
				_currentFunctionCallParamIndexP--;
			}
#line 3640 "parser.c"
    break;

  case 241: /* @30: %empty  */
#line 1134 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 3650 "parser.c"
    break;

  case 242: /* array_constructor: '[' @30 parameter_list ']'  */
#line 1138 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 3660 "parser.c"
    break;

  case 243: /* @31: %empty  */
#line 1144 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 3670 "parser.c"
    break;

  case 244: /* map_constructor: '{' @31 optional_map_associates '}'  */
#line 1148 "Parser.y"
                                      {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 3680 "parser.c"
    break;

  case 249: /* @32: %empty  */
#line 1164 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 3691 "parser.c"
    break;

  case 251: /* function_id_or_pointer: '*' variable_reference  */
#line 1172 "Parser.y"
                                               {
				yyval.ident.operation =  yyvsp[0].ident.isLocalVar ? C_MACRO_REF_LOCAL : C_MACRO_REF;
				if (yyvsp[0].ident.isLocalVar) {
					yyval.ident.heapIndex = yyvsp[0].ident.heapIndex;
				} else {
					yyval.ident = yyvsp[0].ident;
				}
			}
#line 3704 "parser.c"
    break;

  case 252: /* function_id_or_pointer: T_IDENT  */
#line 1181 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
			}
#line 3713 "parser.c"
    break;

  case 253: /* parameter: expression  */
#line 1186 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 3719 "parser.c"
    break;

  case 254: /* parameter: T_ELLIPSIS expression  */
#line 1187 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 3728 "parser.c"
    break;

  case 255: /* type_cast: '(' type_name ')'  */
#line 1192 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3737 "parser.c"
    break;

  case 256: /* type_name: T_TYPE_IDENTIFIER  */
#line 1197 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 3746 "parser.c"
    break;

  case 257: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1201 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 3755 "parser.c"
    break;

  case 259: /* array_size: '[' T_NUM ']'  */
#line 1207 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].num;
			}
#line 3763 "parser.c"
    break;

  case 260: /* boolean_literal: T_TRUE  */
#line 1211 "Parser.y"
                        {
			yyval.v.type = C_PUSH_BOOLEAN_LITERAL; 
			yyval.v.data.booleanValue = 1;
		}
#line 3772 "parser.c"
    break;

  case 261: /* boolean_literal: T_FALSE  */
#line 1214 "Parser.y"
                            {
			yyval.v.type = C_PUSH_BOOLEAN_LITERAL; 
			yyval.v.data.booleanValue = 0;
		}
#line 3781 "parser.c"
    break;

  case 262: /* null_literal: T_NULL  */
#line 1219 "Parser.y"
                     {
			yyval.v.type = C_PUSH_NULL_LITERAL; 
			yyval.v.data.booleanValue = 0;
		}
#line 3790 "parser.c"
    break;

  case 263: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1224 "Parser.y"
                                       {
				yyval.v.type = C_PUSH_FLOAT_LITERAL; 
				yyval.v.data.doubleValue = yyvsp[0].v.data.doubleValue;
			}
#line 3799 "parser.c"
    break;

  case 264: /* integer_literal: T_NUM  */
#line 1229 "Parser.y"
                       {
				yyval.v.type = C_PUSH_LONG_LITERAL; 
				yyval.v.data.longValue  = yyvsp[0].num;
			}
#line 3808 "parser.c"
    break;

  case 265: /* integer_literal: '-' T_NUM  */
#line 1233 "Parser.y"
                                    {
				yyval.ident.type = PKS_VT_NUMBER;
				yyval.v.type = C_PUSH_LONG_LITERAL; 
				yyval.v.data.longValue  = -yyvsp[0].num;
			}
#line 3818 "parser.c"
    break;

  case 266: /* character_literal: T_CHARACTER  */
#line 1240 "Parser.y"
                               {
				yyval.v.type = C_PUSH_CHARACTER_LITERAL; 
				yyval.v.data.uchar = (char)yyvsp[0].num;
			}
#line 3827 "parser.c"
    break;

  case 267: /* simple_literal: integer_literal  */
#line 1245 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].v.data.longValue);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 3840 "parser.c"
    break;

  case 268: /* simple_literal: float_literal  */
#line 1253 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 3853 "parser.c"
    break;

  case 269: /* simple_literal: character_literal  */
#line 1261 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 3866 "parser.c"
    break;

  case 270: /* simple_literal: null_literal  */
#line 1269 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 3879 "parser.c"
    break;

  case 271: /* simple_literal: boolean_literal  */
#line 1277 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 3892 "parser.c"
    break;


#line 3896 "parser.c"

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

#line 1285 "Parser.y"


/**
 * bytecode_emitPushParameterInstruction()
 * Special processing when pushing integer literals: if the integer literal is pushed as 
 * parameter of a native function and this is form-related native function push a special
 * byte code as a marker.
 */
static void bytecode_emitPushParameterInstruction(long long lValue)
{
	int opCode = lValue > 32767 ? C_PUSH_LONG_LITERAL : C_PUSH_INTEGER_LITERAL;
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

