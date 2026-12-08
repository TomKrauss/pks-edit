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


#line 439 "parser.c"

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
  YYSYMBOL_header_delimiter = 82,          /* header_delimiter  */
  YYSYMBOL_macro_definitions = 83,         /* macro_definitions  */
  YYSYMBOL_element_with_annotations = 84,  /* element_with_annotations  */
  YYSYMBOL_macro_or_native_function = 85,  /* macro_or_native_function  */
  YYSYMBOL_namespace = 86,                 /* namespace  */
  YYSYMBOL_prerequisites = 87,             /* prerequisites  */
  YYSYMBOL_require = 88,                   /* require  */
  YYSYMBOL_global_declarations = 89,       /* global_declarations  */
  YYSYMBOL_typedef = 90,                   /* typedef  */
  YYSYMBOL_struct_definition = 91,         /* struct_definition  */
  YYSYMBOL_92_3 = 92,                      /* $@3  */
  YYSYMBOL_enum_definition = 93,           /* enum_definition  */
  YYSYMBOL_94_4 = 94,                      /* $@4  */
  YYSYMBOL_native_type_definition = 95,    /* native_type_definition  */
  YYSYMBOL_96_5 = 96,                      /* $@5  */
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
  YYSYMBOL_108_6 = 108,                    /* $@6  */
  YYSYMBOL_109_7 = 109,                    /* $@7  */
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
  YYSYMBOL_126_8 = 126,                    /* $@8  */
  YYSYMBOL_annotation_value = 127,         /* annotation_value  */
  YYSYMBOL_annotation_values = 128,        /* annotation_values  */
  YYSYMBOL_native_function_definition = 129, /* native_function_definition  */
  YYSYMBOL_130_9 = 130,                    /* $@9  */
  YYSYMBOL_macro_definition = 131,         /* macro_definition  */
  YYSYMBOL_132_10 = 132,                   /* $@10  */
  YYSYMBOL_block = 133,                    /* block  */
  YYSYMBOL_var_decls = 134,                /* var_decls  */
  YYSYMBOL_statement = 135,                /* statement  */
  YYSYMBOL_assignment = 136,               /* assignment  */
  YYSYMBOL_137_11 = 137,                   /* $@11  */
  YYSYMBOL_shorthand_assignment = 138,     /* shorthand_assignment  */
  YYSYMBOL_139_12 = 139,                   /* $@12  */
  YYSYMBOL_assignment_target = 140,        /* assignment_target  */
  YYSYMBOL_shorthand_assignment_operator = 141, /* shorthand_assignment_operator  */
  YYSYMBOL_assignment_expression = 142,    /* assignment_expression  */
  YYSYMBOL_expression = 143,               /* expression  */
  YYSYMBOL_range_expression = 144,         /* range_expression  */
  YYSYMBOL_145_13 = 145,                   /* $@13  */
  YYSYMBOL_range_increment = 146,          /* range_increment  */
  YYSYMBOL_minusminus_plusplus = 147,      /* minusminus_plusplus  */
  YYSYMBOL_increment_expression = 148,     /* increment_expression  */
  YYSYMBOL_simple_term = 149,              /* simple_term  */
  YYSYMBOL_constructor_expression = 150,   /* constructor_expression  */
  YYSYMBOL_unary_expression = 151,         /* unary_expression  */
  YYSYMBOL_binary_expression = 152,        /* binary_expression  */
  YYSYMBOL_153_14 = 153,                   /* @14  */
  YYSYMBOL_154_15 = 154,                   /* @15  */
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
  YYSYMBOL_170_16 = 170,                   /* $@16  */
  YYSYMBOL_for_loop_expression = 171,      /* for_loop_expression  */
  YYSYMBOL_172_17 = 172,                   /* $@17  */
  YYSYMBOL_for_increment = 173,            /* for_increment  */
  YYSYMBOL_for_to_clause = 174,            /* for_to_clause  */
  YYSYMBOL_175_18 = 175,                   /* $@18  */
  YYSYMBOL_176_19 = 176,                   /* $@19  */
  YYSYMBOL_177_20 = 177,                   /* $@20  */
  YYSYMBOL_opt_for_initializer = 178,      /* opt_for_initializer  */
  YYSYMBOL_179_21 = 179,                   /* $@21  */
  YYSYMBOL_for_clause = 180,               /* for_clause  */
  YYSYMBOL_in_clause_begin = 181,          /* in_clause_begin  */
  YYSYMBOL_in_clause = 182,                /* in_clause  */
  YYSYMBOL_while = 183,                    /* while  */
  YYSYMBOL_184_22 = 184,                   /* $@22  */
  YYSYMBOL_185_23 = 185,                   /* $@23  */
  YYSYMBOL_local_block = 186,              /* local_block  */
  YYSYMBOL_closing_brace = 187,            /* closing_brace  */
  YYSYMBOL_if_expression = 188,            /* if_expression  */
  YYSYMBOL_189_24 = 189,                   /* $@24  */
  YYSYMBOL_190_25 = 190,                   /* $@25  */
  YYSYMBOL_else_clause = 191,              /* else_clause  */
  YYSYMBOL_192_26 = 192,                   /* $@26  */
  YYSYMBOL_stmntlist = 193,                /* stmntlist  */
  YYSYMBOL_closing_paren = 194,            /* closing_paren  */
  YYSYMBOL_call_expression = 195,          /* call_expression  */
  YYSYMBOL_196_27 = 196,                   /* @27  */
  YYSYMBOL_197_28 = 197,                   /* @28  */
  YYSYMBOL_array_constructor = 198,        /* array_constructor  */
  YYSYMBOL_199_29 = 199,                   /* @29  */
  YYSYMBOL_map_constructor = 200,          /* map_constructor  */
  YYSYMBOL_201_30 = 201,                   /* @30  */
  YYSYMBOL_optional_map_associates = 202,  /* optional_map_associates  */
  YYSYMBOL_map_associates = 203,           /* map_associates  */
  YYSYMBOL_map_associate = 204,            /* map_associate  */
  YYSYMBOL_205_31 = 205,                   /* @31  */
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
#define YYLAST   853

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  78
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  139
/* YYNRULES -- Number of rules.  */
#define YYNRULES  270
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  423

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
       0,   396,   396,   399,   396,   410,   411,   413,   414,   417,
     420,   421,   423,   426,   431,   432,   434,   439,   440,   441,
     442,   444,   445,   446,   448,   448,   450,   450,   452,   452,
     454,   458,   462,   463,   465,   469,   470,   472,   473,   475,
     479,   482,   485,   489,   490,   494,   497,   498,   500,   500,
     500,   512,   515,   521,   526,   532,   538,   539,   549,   552,
     558,   567,   576,   583,   585,   590,   595,   597,   602,   603,
     606,   608,   610,   611,   613,   614,   615,   619,   628,   634,
     635,   637,   637,   642,   644,   646,   650,   651,   652,   655,
     655,   684,   689,   689,   719,   721,   722,   724,   725,   726,
     727,   728,   729,   730,   731,   732,   733,   734,   735,   736,
     737,   738,   741,   746,   750,   750,   756,   759,   762,   762,
     769,   774,   775,   776,   777,   778,   780,   782,   783,   785,
     786,   786,   788,   789,   792,   793,   796,   800,   801,   802,
     804,   808,   809,   810,   811,   814,   815,   820,   824,   825,
     826,   827,   828,   829,   830,   831,   832,   833,   834,   835,
     836,   837,   838,   839,   839,   846,   846,   853,   854,   855,
     856,   857,   858,   859,   860,   866,   867,   871,   875,   880,
     881,   887,   888,   899,   902,   909,   913,   914,   916,   917,
     919,   920,   922,   924,   926,   931,   934,   937,   941,   947,
     954,   953,   970,   970,   986,   987,   989,   991,   993,   989,
    1000,  1001,  1001,  1007,  1010,  1013,  1020,  1029,  1039,  1048,
    1050,  1048,  1062,  1064,  1066,  1069,  1072,  1069,  1079,  1083,
    1083,  1090,  1091,  1093,  1095,  1095,  1106,  1106,  1120,  1121,
    1123,  1123,  1133,  1133,  1143,  1145,  1148,  1150,  1153,  1153,
    1161,  1170,  1175,  1176,  1181,  1186,  1190,  1195,  1196,  1200,
    1203,  1208,  1213,  1218,  1222,  1229,  1234,  1242,  1250,  1258,
    1266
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
  "file_structure", "$@1", "$@2", "header_delimiter", "macro_definitions",
  "element_with_annotations", "macro_or_native_function", "namespace",
  "prerequisites", "require", "global_declarations", "typedef",
  "struct_definition", "$@3", "enum_definition", "$@4",
  "native_type_definition", "$@5", "typedef_identifier",
  "struct_element_definitions", "struct_element", "enum_value_definitions",
  "enum_values", "enum_value", "opt_enum_assignment", "scope", "constants",
  "constant_list", "constdef", "$@6", "$@7", "constant_literal",
  "variable_identifier", "variable_reference", "macro_declaration",
  "macro_type", "macrostart", "global_var", "var_decl",
  "optional_description", "argument_list", "non_empty_arguments",
  "parameter_list", "non_empty_parameters", "argument_declaration",
  "annotations", "annotation", "$@8", "annotation_value",
  "annotation_values", "native_function_definition", "$@9",
  "macro_definition", "$@10", "block", "var_decls", "statement",
  "assignment", "$@11", "shorthand_assignment", "$@12",
  "assignment_target", "shorthand_assignment_operator",
  "assignment_expression", "expression", "range_expression", "$@13",
  "range_increment", "minusminus_plusplus", "increment_expression",
  "simple_term", "constructor_expression", "unary_expression",
  "binary_expression", "@14", "@15", "condition", "value", "string",
  "break", "continue", "return_expression", "optional_bterm", "opt_num",
  "case_clauses", "case_clause", "case_selector", "case_condition",
  "label", "goto_expression", "switch_expression", "$@16",
  "for_loop_expression", "$@17", "for_increment", "for_to_clause", "$@18",
  "$@19", "$@20", "opt_for_initializer", "$@21", "for_clause",
  "in_clause_begin", "in_clause", "while", "$@22", "$@23", "local_block",
  "closing_brace", "if_expression", "$@24", "$@25", "else_clause", "$@26",
  "stmntlist", "closing_paren", "call_expression", "@27", "@28",
  "array_constructor", "@29", "map_constructor", "@30",
  "optional_map_associates", "map_associates", "map_associate", "@31",
  "function_id_or_pointer", "parameter", "type_cast", "type_name",
  "array_size", "boolean_literal", "null_literal", "float_literal",
  "integer_literal", "character_literal", "simple_literal", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-285)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-252)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -285,    42,    51,  -285,    86,  -285,    47,   117,  -285,   119,
    -285,  -285,    74,    25,  -285,    34,  -285,  -285,  -285,    27,
     137,    99,   102,  -285,  -285,  -285,   105,  -285,  -285,  -285,
     120,  -285,    81,  -285,  -285,    27,   142,   181,   123,  -285,
      81,  -285,  -285,   129,   135,    87,  -285,  -285,  -285,  -285,
    -285,   164,   138,  -285,  -285,  -285,  -285,   141,  -285,   201,
    -285,     2,  -285,   169,   200,   137,  -285,  -285,  -285,  -285,
     163,     9,   201,  -285,    97,    37,   146,   145,  -285,   498,
    -285,   172,   151,  -285,   152,   154,   137,    81,  -285,  -285,
    -285,  -285,  -285,  -285,  -285,   211,  -285,  -285,  -285,  -285,
    -285,  -285,  -285,   184,  -285,   158,   157,  -285,  -285,  -285,
    -285,  -285,   159,  -285,  -285,  -285,   220,   -23,  -285,   161,
     193,   498,   498,   498,     5,     8,  -285,  -285,   469,   169,
    -285,  -285,  -285,  -285,  -285,   555,  -285,   221,  -285,  -285,
    -285,   167,   530,  -285,    28,  -285,    87,   200,    87,  -285,
     173,  -285,  -285,   225,     9,  -285,   118,   391,   176,  -285,
     744,   769,   -35,  -285,  -285,  -285,  -285,   103,   226,   610,
     179,  -285,   498,   498,   498,   498,   498,   498,  -285,  -285,
     498,   498,   498,   498,   498,   498,   498,   498,   498,   498,
     498,   498,   498,   498,   498,   239,  -285,  -285,   186,  -285,
    -285,  -285,   241,  -285,  -285,  -285,  -285,  -285,  -285,  -285,
     188,   198,  -285,    81,   189,    11,    35,   204,  -285,   263,
     206,   266,   266,   498,  -285,   265,   168,   215,  -285,   303,
     216,  -285,    72,   217,  -285,  -285,   218,  -285,   222,  -285,
    -285,  -285,  -285,   219,   223,   224,   250,  -285,   498,   214,
     227,  -285,  -285,   228,   230,   233,  -285,  -285,  -285,   694,
     769,   769,   769,   784,   784,   498,   498,   521,   521,    96,
     744,   744,   744,   769,   521,   521,   -35,   -35,    96,    96,
      96,   231,  -285,   250,  -285,   276,   118,  -285,  -285,  -285,
       4,  -285,  -285,  -285,  -285,   498,  -285,   204,  -285,   185,
    -285,   238,   242,   694,  -285,  -285,  -285,   124,  -285,  -285,
    -285,  -285,  -285,  -285,   498,   280,  -285,  -285,  -285,  -285,
    -285,  -285,  -285,   245,  -285,  -285,    71,  -285,  -285,   226,
     271,   719,   719,  -285,   245,  -285,  -285,  -285,  -285,  -285,
     249,    81,   435,   639,   435,  -285,  -285,   247,  -285,  -285,
    -285,  -285,  -285,  -285,  -285,   498,   580,  -285,  -285,  -285,
    -285,   185,  -285,   498,  -285,  -285,   246,   498,   252,   347,
    -285,  -285,  -285,  -285,   435,  -285,  -285,   169,   169,  -285,
    -285,   498,   255,   169,   219,   268,  -285,   232,  -285,  -285,
     668,  -285,  -285,  -285,  -285,  -285,   149,  -285,   435,    -3,
     254,   261,   149,   303,     8,  -285,   301,  -285,   259,  -285,
    -285,  -285,  -285,  -285,   171,  -285,  -285,  -285,   320,  -285,
     264,  -285,  -285
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       2,     0,    12,     1,     0,    14,     0,     3,    13,     0,
      17,    15,     0,     5,    16,     0,    44,    48,     6,    79,
       0,     0,     0,    26,    24,    28,     0,    22,    21,    23,
      45,    46,     0,    81,     4,    79,     0,    79,   255,    63,
       0,    18,    19,     0,     0,     0,    20,    48,    53,    54,
      55,     0,     0,     8,    91,    89,     9,     0,    11,    43,
      80,     0,   256,    65,    35,     0,    31,    30,    29,    47,
       0,    86,    43,    10,     0,     0,     0,     0,   257,   129,
      64,    40,     0,    36,    37,     0,    32,     0,   263,   262,
      52,   265,   259,   260,   261,     0,    49,   270,   269,   267,
     266,   268,    51,    84,    85,    87,     0,    90,    60,    61,
      58,    59,     0,    95,    93,   258,     0,   180,   181,     0,
     177,     0,     0,     0,     0,     0,   240,   242,     0,     0,
     126,   128,   145,   139,   148,   127,   137,   178,   138,   238,
     239,     0,     0,   179,     0,    39,     0,     0,     0,    33,
       0,   264,    50,     0,    86,    82,    68,     0,     0,   234,
     141,   142,   143,    57,    56,   144,   250,     0,   244,     0,
       0,   174,     0,     0,     0,     0,     0,     0,   165,   163,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   129,     0,   182,   236,   180,   177,
     146,    41,     0,    27,    38,    25,    34,    83,    88,    78,
       0,    69,    70,     0,     0,     0,    57,     0,   219,     0,
       0,   188,   188,   186,    97,    95,   118,   111,   108,     0,
       0,   117,     0,     0,   104,   105,     0,   110,     0,   103,
     102,   101,   100,     0,     0,     0,     0,    76,   129,     0,
      73,   252,    74,     0,     0,   245,   246,   173,   254,   130,
     151,   172,   171,   160,   161,     0,     0,   169,   170,   162,
     152,   153,   155,   150,   167,   168,   154,   156,   157,   158,
     159,     0,   147,     0,    42,    66,     0,    77,   112,   215,
     210,   213,   202,   214,   198,     0,   225,     0,   199,     0,
     189,     0,     0,   187,   185,   135,   134,     0,   113,   136,
      96,   111,   232,    99,     0,     0,   109,   106,   107,   224,
      94,    98,   140,     0,   253,   241,   129,   248,   243,     0,
     132,   166,   164,   149,     0,    67,    62,    71,   217,   206,
       0,     0,     0,   176,     0,   220,   180,     0,   183,   184,
     124,   125,   121,   122,   123,   129,     0,   114,   233,   235,
      75,     0,   247,     0,   131,   237,     0,   129,   211,     0,
     222,   203,   175,   226,     0,   200,   119,     0,     0,   249,
     133,     0,     0,     0,     0,   228,   221,     0,   116,   115,
       0,   218,   212,   223,   229,   227,   190,   207,     0,     0,
       0,     0,   190,     0,     0,   230,   263,   196,     0,   195,
     194,   201,   191,   192,   118,   205,   204,   208,     0,   193,
       0,   197,   209
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -285,  -285,  -285,  -285,  -285,   305,  -285,  -285,  -285,  -285,
    -285,  -285,  -285,  -285,  -285,  -285,  -285,  -285,  -285,  -105,
     267,  -285,  -285,   191,  -285,  -285,   336,  -285,  -285,   304,
    -285,  -285,  -285,   -40,  -122,  -285,  -285,   278,  -285,   -11,
    -285,  -285,  -285,  -233,  -285,    66,   317,  -285,  -285,  -285,
     202,  -285,  -285,  -285,  -285,   281,  -285,  -261,  -285,  -285,
     -46,  -285,  -285,  -285,  -121,   -78,  -285,  -285,  -285,  -285,
     -45,   235,  -285,  -285,  -117,  -285,  -285,    63,  -284,  -285,
    -285,  -285,  -285,  -285,   140,   -38,  -285,  -285,  -285,  -285,
    -285,  -285,  -285,  -285,  -285,  -285,  -285,  -285,  -285,  -285,
    -285,  -285,  -285,  -285,  -285,  -285,  -285,  -285,  -245,   -19,
    -285,  -285,  -285,  -285,  -285,  -219,    33,  -150,  -285,  -285,
    -285,  -285,  -285,  -285,  -285,  -285,    40,  -285,  -285,    44,
    -285,   -48,  -285,  -285,  -285,  -285,   -18,  -285,   310
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    19,    34,    35,    56,     5,     7,
      11,    13,    26,    27,    44,    28,    43,    29,    45,    68,
      85,    86,    82,    83,    84,   145,    74,    21,    30,    31,
      32,   152,    96,    51,   129,   112,    75,    76,    22,   311,
     336,   210,   211,   249,   250,   212,    36,    37,    52,   105,
     106,    57,    72,    58,    59,   228,   157,   229,   230,   378,
     231,   307,   232,   355,    80,   251,   131,   330,   364,   309,
     233,   132,   133,   134,   135,   266,   265,   296,   136,   137,
     234,   235,   236,   304,   301,   401,   402,   403,   408,   237,
     238,   239,   387,   240,   342,   417,   291,   366,   404,   420,
     339,   383,   292,   340,   293,   241,   297,   374,   371,   320,
     242,   344,   385,   395,   398,   243,   359,   138,   246,   283,
     139,   167,   140,   168,   254,   255,   256,   361,   141,   252,
     142,    40,    62,    97,    98,    99,   100,   101,   143
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      63,   130,   165,   166,   160,   161,   162,   244,   171,    39,
     312,   169,   289,   323,   406,   347,   407,    87,    38,    77,
     182,   163,   151,   -57,   163,   103,   109,    -7,   104,    15,
     191,   192,   193,   194,   195,   226,    33,    16,    87,    23,
      24,   203,     3,   205,    25,   201,    17,   150,   338,   164,
     334,  -251,   164,   110,     4,   259,   260,   261,   262,   263,
     264,    95,   111,   267,   268,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   379,    78,   244,
     170,   370,   116,   370,    18,   290,   248,   117,    88,    89,
     118,    91,   202,    92,    93,    94,   119,    48,    49,   373,
      50,    66,     6,    67,   247,   308,   303,   226,   213,  -251,
     108,    38,   294,   370,   116,   120,   281,     8,   248,   117,
      88,    89,   118,    91,     9,    92,    93,    94,   119,   386,
     121,   122,    38,   209,   123,   124,   125,   370,    12,   126,
     314,   315,   127,    54,    14,   128,   227,   120,   331,   332,
     384,    38,    55,   405,   -92,   -92,   -92,   350,   351,   352,
     353,   354,   121,   122,   194,   195,   123,   124,   125,    41,
     324,   126,    42,   287,   127,    46,  -129,   128,   343,   -72,
      88,    89,    90,    91,   413,    92,    93,    94,   399,   400,
      33,    61,   244,    47,   244,   305,   306,   356,   305,   306,
      64,   346,    88,    89,   118,    91,    65,    92,    93,    94,
      70,    73,    71,    16,    79,    79,    81,   113,   144,   244,
     226,   115,   226,   146,   244,   147,   148,    95,   151,   199,
     153,   154,   155,   156,   158,   159,  -120,  -120,   213,   -56,
     196,   197,   341,   206,   207,   253,   380,   226,   244,    95,
     245,   247,   226,   244,   258,   282,   388,   389,   284,   288,
    -251,   116,   392,   285,   390,   248,   117,    88,    89,   118,
      91,   286,    92,    93,    94,   119,   226,   376,   295,   298,
     299,   226,   414,   300,  -242,   310,   313,   316,   317,   382,
     325,   319,   318,   321,   120,   335,   357,   363,   394,   322,
     326,   368,   328,   396,   214,   327,   329,   333,   348,   121,
     122,   215,   349,   123,   124,   125,   381,    38,   126,   216,
     358,   127,   375,  -129,   128,   -72,   367,   418,   119,  -216,
     391,   410,   217,   411,   218,   219,   419,   421,   204,   422,
      53,   220,  -231,  -231,   221,   222,   223,   164,   214,    20,
     107,    69,   337,   149,    60,   215,   208,   114,   415,   416,
     345,    38,   302,   216,   412,   393,  -242,   365,   125,   362,
     360,   126,   119,   224,   225,  -231,   217,   200,   218,   219,
     102,   409,     0,     0,     0,   220,     0,     0,   221,   222,
     223,   164,   214,     0,     0,     0,     0,     0,     0,   215,
       0,     0,     0,     0,     0,    38,     0,   216,     0,     0,
       0,     0,   125,     0,     0,   126,   119,   224,   225,   -95,
     217,     0,   218,   219,     0,     0,     0,     0,     0,   220,
       0,     0,   221,   222,   223,   164,   214,     0,     0,     0,
       0,     0,     0,   215,     0,     0,     0,     0,     0,    38,
       0,   216,     0,     0,     0,     0,   125,     0,     0,   126,
     119,   224,   225,  -231,   217,     0,   218,   219,     0,     0,
       0,     0,     0,   220,     0,     0,   221,   222,   223,   164,
     116,     0,     0,    38,     0,   117,    88,    89,   118,    91,
       0,    92,    93,    94,   119,     0,     0,     0,     0,     0,
     125,     0,     0,   126,     0,   224,   369,     0,     0,   116,
       0,     0,     0,   120,   117,    88,    89,   118,    91,     0,
      92,    93,    94,   119,     0,     0,     0,     0,   121,   122,
       0,     0,   123,   124,   125,     0,     0,   126,     0,     0,
     127,   116,   120,   128,     0,     0,   198,    88,    89,   118,
      91,     0,    92,    93,    94,   119,     0,   121,   122,     0,
       0,   123,   124,   125,     0,     0,   126,     0,     0,   127,
     176,   177,   128,     0,   199,     0,   182,     0,     0,     0,
       0,   172,     0,     0,   189,   190,   191,   192,   193,   194,
     195,     0,     0,     0,    95,   125,     0,     0,   126,     0,
     173,   127,   174,   175,   176,   177,   178,   179,   180,   181,
     182,   183,   184,   185,     0,   186,   187,   188,   189,   190,
     191,   192,   193,   194,   195,   173,     0,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,     0,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
       0,     0,     0,     0,     0,   173,   377,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,     0,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
       0,     0,     0,     0,   173,   257,   174,   175,   176,   177,
     178,   179,   180,   181,   182,   183,   184,   185,     0,   186,
     187,   188,   189,   190,   191,   192,   193,   194,   195,     0,
       0,     0,     0,   173,   372,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   183,   184,   185,     0,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   397,   173,
       0,   174,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   185,     0,   186,   187,   188,   189,   190,   191,
     192,   193,   194,   195,   173,     0,   174,   175,   176,   177,
       0,     0,   180,   181,   182,   183,   184,   185,     0,   186,
     187,   188,   189,   190,   191,   192,   193,   194,   195,   173,
       0,   174,   175,   176,   177,     0,     0,   180,   181,   182,
       0,     0,     0,     0,   186,   187,   188,   189,   190,   191,
     192,   193,   194,   195,  -252,     0,  -252,  -252,   176,   177,
       0,     0,   180,   181,   182,     0,     0,     0,     0,  -252,
     187,   188,   189,   190,   191,   192,   193,   194,   195,   182,
       0,     0,     0,     0,     0,     0,     0,   189,   190,   191,
     192,   193,   194,   195
};

static const yytype_int16 yycheck[] =
{
      40,    79,   124,   125,   121,   122,   123,   157,   129,    20,
     229,   128,     1,   246,    17,   299,    19,    65,    14,    17,
      55,    16,    17,    46,    16,    16,    74,     0,    19,     4,
      65,    66,    67,    68,    69,   157,     9,    12,    86,     5,
       6,   146,     0,   148,    10,    17,    21,    87,    44,    44,
     283,    74,    44,    16,     3,   172,   173,   174,   175,   176,
     177,    64,    25,   180,   181,   182,   183,   184,   185,   186,
     187,   188,   189,   190,   191,   192,   193,   361,    76,   229,
     128,   342,    11,   344,    59,    74,    15,    16,    17,    18,
      19,    20,    64,    22,    23,    24,    25,    16,    17,   344,
      19,    14,    16,    16,     1,   226,   223,   229,   156,    74,
      13,    14,    77,   374,    11,    44,   194,    70,    15,    16,
      17,    18,    19,    20,     7,    22,    23,    24,    25,   374,
      59,    60,    14,    15,    63,    64,    65,   398,    19,    68,
      68,    69,    71,     1,    70,    74,   157,    44,   265,   266,
     369,    14,    10,   398,    12,    13,    14,    33,    34,    35,
      36,    37,    59,    60,    68,    69,    63,    64,    65,    70,
     248,    68,    70,   213,    71,    70,    73,    74,   295,    76,
      17,    18,    19,    20,   403,    22,    23,    24,    39,    40,
       9,    68,   342,    73,   344,    27,    28,   314,    27,    28,
      71,    16,    17,    18,    19,    20,    71,    22,    23,    24,
      46,    70,    74,    12,    46,    46,    16,    71,    46,   369,
     342,    76,   344,    72,   374,    73,    72,    64,    17,    44,
      46,    73,    75,    74,    14,    74,    68,    69,   286,    46,
      19,    74,   290,    70,    19,    19,   363,   369,   398,    64,
      74,     1,   374,   403,    75,    16,   377,   378,    17,    70,
      74,    11,   383,    75,   381,    15,    16,    17,    18,    19,
      20,    73,    22,    23,    24,    25,   398,   355,    74,    16,
      74,   403,   404,    17,    19,    70,    70,    70,    70,   367,
      76,    72,    70,    70,    44,    19,    16,    26,    30,    75,
      73,   341,    72,    71,     1,    77,    73,    76,    70,    59,
      60,     8,    70,    63,    64,    65,    70,    14,    68,    16,
      75,    71,    75,    73,    74,    75,    77,    26,    25,    77,
      75,    77,    29,    72,    31,    32,    77,    17,   147,    75,
      35,    38,    39,    40,    41,    42,    43,    44,     1,    13,
      72,    47,   286,    86,    37,     8,   154,    76,   404,   404,
     297,    14,   222,    16,   402,   384,    19,   334,    65,   329,
     326,    68,    25,    70,    71,    72,    29,   142,    31,    32,
      70,   399,    -1,    -1,    -1,    38,    -1,    -1,    41,    42,
      43,    44,     1,    -1,    -1,    -1,    -1,    -1,    -1,     8,
      -1,    -1,    -1,    -1,    -1,    14,    -1,    16,    -1,    -1,
      -1,    -1,    65,    -1,    -1,    68,    25,    70,    71,    72,
      29,    -1,    31,    32,    -1,    -1,    -1,    -1,    -1,    38,
      -1,    -1,    41,    42,    43,    44,     1,    -1,    -1,    -1,
      -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,    -1,    14,
      -1,    16,    -1,    -1,    -1,    -1,    65,    -1,    -1,    68,
      25,    70,    71,    72,    29,    -1,    31,    32,    -1,    -1,
      -1,    -1,    -1,    38,    -1,    -1,    41,    42,    43,    44,
      11,    -1,    -1,    14,    -1,    16,    17,    18,    19,    20,
      -1,    22,    23,    24,    25,    -1,    -1,    -1,    -1,    -1,
      65,    -1,    -1,    68,    -1,    70,    71,    -1,    -1,    11,
      -1,    -1,    -1,    44,    16,    17,    18,    19,    20,    -1,
      22,    23,    24,    25,    -1,    -1,    -1,    -1,    59,    60,
      -1,    -1,    63,    64,    65,    -1,    -1,    68,    -1,    -1,
      71,    11,    44,    74,    -1,    -1,    16,    17,    18,    19,
      20,    -1,    22,    23,    24,    25,    -1,    59,    60,    -1,
      -1,    63,    64,    65,    -1,    -1,    68,    -1,    -1,    71,
      49,    50,    74,    -1,    44,    -1,    55,    -1,    -1,    -1,
      -1,    26,    -1,    -1,    63,    64,    65,    66,    67,    68,
      69,    -1,    -1,    -1,    64,    65,    -1,    -1,    68,    -1,
      45,    71,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    45,    -1,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      -1,    -1,    -1,    -1,    -1,    45,    76,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      -1,    -1,    -1,    -1,    45,    75,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    -1,
      -1,    -1,    -1,    45,    75,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    45,
      -1,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    45,    -1,    47,    48,    49,    50,
      -1,    -1,    53,    54,    55,    56,    57,    58,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    45,
      -1,    47,    48,    49,    50,    -1,    -1,    53,    54,    55,
      -1,    -1,    -1,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    45,    -1,    47,    48,    49,    50,
      -1,    -1,    53,    54,    55,    -1,    -1,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    55,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    63,    64,    65,
      66,    67,    68,    69
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    79,    80,     0,     3,    86,    16,    87,    70,     7,
      81,    88,    19,    89,    70,     4,    12,    21,    59,    82,
     104,   105,   116,     5,     6,    10,    90,    91,    93,    95,
     106,   107,   108,     9,    83,    84,   124,   125,    14,   117,
     209,    70,    70,    94,    92,    96,    70,    73,    16,    17,
      19,   111,   126,    83,     1,    10,    85,   129,   131,   132,
     124,    68,   210,   111,    71,    71,    14,    16,    97,   107,
      46,    74,   130,    70,   104,   114,   115,    17,    76,    46,
     142,    16,   100,   101,   102,    98,    99,   209,    17,    18,
      19,    20,    22,    23,    24,    64,   110,   211,   212,   213,
     214,   215,   216,    16,    19,   127,   128,   115,    13,   209,
      16,    25,   113,    71,   133,    76,    11,    16,    19,    25,
      44,    59,    60,    63,    64,    65,    68,    71,    74,   112,
     143,   144,   149,   150,   151,   152,   156,   157,   195,   198,
     200,   206,   208,   216,    46,   103,    72,    73,    72,    98,
     111,    17,   109,    46,    73,    75,    74,   134,    14,    74,
     152,   152,   152,    16,    44,   112,   112,   199,   201,   152,
     209,   142,    26,    45,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    19,    74,    16,    44,
     149,    17,    64,    97,   101,    97,    70,    19,   128,    15,
     119,   120,   123,   209,     1,     8,    16,    29,    31,    32,
      38,    41,    42,    43,    70,    71,   112,   117,   133,   135,
     136,   138,   140,   148,   158,   159,   160,   167,   168,   169,
     171,   183,   188,   193,   195,    74,   196,     1,    15,   121,
     122,   143,   207,    19,   202,   203,   204,    75,    75,   152,
     152,   152,   152,   152,   152,   154,   153,   152,   152,   152,
     152,   152,   152,   152,   152,   152,   152,   152,   152,   152,
     152,   143,    16,   197,    17,    75,    73,   111,    70,     1,
      74,   174,   180,   182,    77,    74,   155,   184,    16,    74,
      17,   162,   162,   152,   161,    27,    28,   139,   142,   147,
      70,   117,   193,    70,    68,    69,    70,    70,    70,    72,
     187,    70,    75,   121,   143,    76,    73,    77,    72,    73,
     145,   152,   152,    76,   121,    19,   118,   123,    44,   178,
     181,   209,   172,   152,   189,   155,    16,   156,    70,    70,
      33,    34,    35,    36,    37,   141,   152,    16,    75,   194,
     207,   205,   204,    26,   146,   194,   175,    77,   111,    71,
     135,   186,    75,   186,   185,    75,   143,    76,   137,   156,
     152,    70,   143,   179,   193,   190,   186,   170,   142,   142,
     152,    75,   142,   187,    30,   191,    71,    70,   192,    39,
      40,   163,   164,   165,   176,   186,    17,    19,   166,   214,
      77,    72,   163,   193,   112,   138,   148,   173,    26,    77,
     177,    17,    75
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    78,    80,    81,    79,    82,    82,    83,    83,    84,
      85,    85,    86,    86,    87,    87,    88,    89,    89,    89,
      89,    90,    90,    90,    92,    91,    94,    93,    96,    95,
      97,    97,    98,    98,    99,   100,   100,   101,   101,   102,
     103,   103,   103,   104,   104,   105,   106,   106,   108,   109,
     107,   110,   110,   111,   111,   111,   112,   112,   113,   113,
     114,   114,   115,   116,   117,   117,   118,   118,   119,   119,
     120,   120,   121,   121,   122,   122,   122,   123,   123,   124,
     124,   126,   125,   127,   127,   127,   128,   128,   128,   130,
     129,   129,   132,   131,   133,   134,   134,   135,   135,   135,
     135,   135,   135,   135,   135,   135,   135,   135,   135,   135,
     135,   135,   135,   136,   137,   136,   136,   136,   139,   138,
     140,   141,   141,   141,   141,   141,   142,   143,   143,   144,
     145,   144,   146,   146,   147,   147,   148,   149,   149,   149,
     150,   151,   151,   151,   151,   152,   152,   152,   152,   152,
     152,   152,   152,   152,   152,   152,   152,   152,   152,   152,
     152,   152,   152,   153,   152,   154,   152,   152,   152,   152,
     152,   152,   152,   152,   152,   155,   155,   156,   156,   156,
     156,   157,   157,   158,   159,   160,   161,   161,   162,   162,
     163,   163,   164,   165,   165,   166,   166,   166,   167,   168,
     170,   169,   172,   171,   173,   173,   175,   176,   177,   174,
     178,   179,   178,   180,   180,   180,   181,   181,   182,   184,
     185,   183,   186,   186,   187,   189,   190,   188,   191,   192,
     191,   193,   193,   194,   196,   195,   197,   195,   195,   195,
     199,   198,   201,   200,   202,   202,   203,   203,   205,   204,
     206,   206,   207,   207,   208,   209,   209,   210,   210,   211,
     211,   212,   213,   214,   214,   215,   216,   216,   216,   216,
     216
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     0,     7,     0,     1,     0,     2,     2,
       2,     1,     0,     3,     0,     2,     3,     0,     3,     3,
       4,     1,     1,     1,     0,     6,     0,     6,     0,     3,
       1,     1,     1,     2,     3,     0,     1,     1,     3,     2,
       0,     2,     3,     0,     1,     2,     1,     3,     0,     0,
       5,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     2,     6,     2,     3,     2,     0,     1,     0,     1,
       1,     3,     0,     1,     1,     3,     1,     2,     1,     0,
       2,     0,     5,     3,     1,     1,     0,     1,     3,     0,
       3,     1,     0,     3,     4,     0,     3,     1,     2,     2,
       1,     1,     1,     1,     1,     1,     2,     2,     1,     2,
       1,     1,     2,     2,     0,     5,     5,     1,     0,     4,
       1,     1,     1,     1,     1,     1,     2,     1,     1,     0,
       0,     5,     0,     2,     1,     1,     2,     1,     1,     1,
       4,     2,     2,     2,     2,     1,     2,     3,     1,     4,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     0,     4,     0,     4,     3,     3,     3,
       3,     3,     3,     3,     2,     3,     2,     1,     1,     1,
       1,     1,     2,     3,     3,     2,     0,     1,     0,     1,
       0,     2,     2,     3,     2,     1,     1,     3,     2,     2,
       0,     8,     0,     4,     1,     1,     0,     0,     0,    10,
       0,     0,     4,     1,     1,     1,     2,     1,     5,     0,
       0,     5,     1,     3,     1,     0,     0,     6,     0,     0,
       3,     0,     2,     1,     0,     5,     0,     5,     1,     1,
       0,     4,     0,     4,     0,     1,     1,     3,     0,     4,
       2,     1,     1,     2,     3,     1,     2,     2,     3,     1,
       1,     1,     1,     1,     2,     1,     1,     1,     1,     1,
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
#line 396 "Parser.y"
                {
				init_header();
			}
#line 2302 "parser.c"
    break;

  case 3: /* $@2: %empty  */
#line 399 "Parser.y"
                                                {
				if (parser_resetIfDependencies()) {
					YYACCEPT;
				}
			}
#line 2312 "parser.c"
    break;

  case 4: /* file_structure: $@1 namespace prerequisites $@2 global_declarations header_delimiter macro_definitions  */
#line 406 "Parser.y"
                                          {
				finalize_header();
			}
#line 2320 "parser.c"
    break;

  case 12: /* namespace: %empty  */
#line 423 "Parser.y"
            {
				_currentNamespaceIndex = macro_lookupNamespace(MACRO_NAMESPACE_DEFAULT);
			}
#line 2328 "parser.c"
    break;

  case 13: /* namespace: T_NAMESPACE T_IDENT ';'  */
#line 426 "Parser.y"
                                                  {
				_currentNamespaceIndex = macro_lookupNamespace(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2337 "parser.c"
    break;

  case 16: /* require: T_REQUIRE T_STRING ';'  */
#line 434 "Parser.y"
                                       {
				yyrequire(yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 2346 "parser.c"
    break;

  case 24: /* $@3: %empty  */
#line 448 "Parser.y"
                            { parser_startTypeDescriptor(0); }
#line 2352 "parser.c"
    break;

  case 26: /* $@4: %empty  */
#line 450 "Parser.y"
                        { parser_startTypeDescriptor(1); }
#line 2358 "parser.c"
    break;

  case 28: /* $@5: %empty  */
#line 452 "Parser.y"
                                 { parser_startTypeDescriptor(0); }
#line 2364 "parser.c"
    break;

  case 30: /* typedef_identifier: T_IDENT  */
#line 454 "Parser.y"
                            {
				parser_finalizeTypeDescriptor(yyvsp[0].ident.s);
			}
#line 2372 "parser.c"
    break;

  case 31: /* typedef_identifier: T_TYPE_IDENTIFIER  */
#line 458 "Parser.y"
                                          {
				parser_finalizeTypeDescriptor(_strdup(types_nameFor(yyvsp[0].ident.type)));
			}
#line 2380 "parser.c"
    break;

  case 34: /* struct_element: type_name variable_identifier ';'  */
#line 465 "Parser.y"
                                                  {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[-2].num);
			}
#line 2388 "parser.c"
    break;

  case 39: /* enum_value: T_IDENT opt_enum_assignment  */
#line 475 "Parser.y"
                                            {
				parser_addTypeProperty(yyvsp[-1].ident.s, (long)yyvsp[0].num);
			}
#line 2396 "parser.c"
    break;

  case 40: /* opt_enum_assignment: %empty  */
#line 479 "Parser.y"
                     {
				yyval.num = _currentTypeDescriptor->ptd_numberOfProperties;
			}
#line 2404 "parser.c"
    break;

  case 41: /* opt_enum_assignment: T_ASSIGN T_NUM  */
#line 482 "Parser.y"
                                         {
				yyval.num = yyvsp[0].num;
			}
#line 2412 "parser.c"
    break;

  case 42: /* opt_enum_assignment: T_ASSIGN '-' T_NUM  */
#line 485 "Parser.y"
                                             {
				yyval.num = -yyvsp[0].num;
			}
#line 2420 "parser.c"
    break;

  case 43: /* scope: %empty  */
#line 489 "Parser.y"
                { yyval.ident.scope = MS_GLOBAL; }
#line 2426 "parser.c"
    break;

  case 44: /* scope: T_STATIC  */
#line 490 "Parser.y"
                                   { yyval.ident.scope = MS_LOCAL; }
#line 2432 "parser.c"
    break;

  case 48: /* $@6: %empty  */
#line 500 "Parser.y"
                { _bDefiningConst = 1; }
#line 2438 "parser.c"
    break;

  case 49: /* $@7: %empty  */
#line 500 "Parser.y"
                                                                                       { _bDefiningConst = 0; }
#line 2444 "parser.c"
    break;

  case 50: /* constdef: $@6 variable_identifier T_ASSIGN constant_literal $@7  */
#line 501 "Parser.y"
                        {
				BOOL bString = (yyvsp[-1].v.type == PKS_VT_STRING);
				sym_createSymbol(_currentIdentifierContext, yyvsp[-3].ident.s,
					S_CONSTANT, yyvsp[-1].v.type, yyvsp[-1].v.data, 0);
				freeident(&yyvsp[-3].ident);
				if (bString) {
					freeitem(&yyvsp[-1].v.data.string);
				}
			}
#line 2458 "parser.c"
    break;

  case 51: /* constant_literal: simple_literal  */
#line 512 "Parser.y"
                                       { 
				yyval.v = yyvsp[0].v; 
			}
#line 2466 "parser.c"
    break;

  case 52: /* constant_literal: T_STRING  */
#line 515 "Parser.y"
                                        {
				yyval.v.data.string = yyvsp[0].ident.s;
				yyval.v.type = PKS_VT_STRING;
			}
#line 2475 "parser.c"
    break;

  case 53: /* variable_identifier: T_IDENT  */
#line 521 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident; 
				yyval.ident.heapIndex = _localVariableIndex;
				yyval.ident.isLocalVar = !_bInHeader;
			}
#line 2485 "parser.c"
    break;

  case 54: /* variable_identifier: T_NUM  */
#line 526 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.s = "#dummy";
				yyval.ident.stringIsAlloced = 0;
				yyerror("Cannot redefine constant / cannot use number as variable identifier.");
			}
#line 2496 "parser.c"
    break;

  case 55: /* variable_identifier: T_STRING  */
#line 532 "Parser.y"
                                   {
				yyval.ident = yyvsp[0].ident; 
				yyerror("Identifier cannot be used to define variable (redefinition of constant?).");
			}
#line 2505 "parser.c"
    break;

  case 56: /* variable_reference: T_VARIABLE  */
#line 538 "Parser.y"
                                        {	yyval.ident = yyvsp[0].ident; }
#line 2511 "parser.c"
    break;

  case 57: /* variable_reference: T_IDENT  */
#line 539 "Parser.y"
                                        {   
				yyerror("Using undeclared variable %s", yyvsp[0].ident.s);
				// auto-correct by introducing variable
				sym_createSymbol(_currentIdentifierContext, yyvsp[0].ident.s, _bInHeader ? S_VARIABLE : S_LOCAL_VARIABLE, PKS_VT_NUMBER, (GENERIC_DATA) {0}, 0);
				freeident(&yyvsp[0].ident);
				yyval.ident = yyvsp[0].ident;
			}
#line 2523 "parser.c"
    break;

  case 58: /* macro_declaration: T_IDENT  */
#line 549 "Parser.y"
                           {
				yyval.ident = yyvsp[0].ident;
			}
#line 2531 "parser.c"
    break;

  case 59: /* macro_declaration: T_FUNC  */
#line 552 "Parser.y"
                                 {
				yyerror("Illegal attempt to redefine native method");
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = 0;
			}
#line 2541 "parser.c"
    break;

  case 60: /* macro_type: scope T_VOID  */
#line 558 "Parser.y"
                             {
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = 0;
				yyval.ident.type = PKS_VT_NIL;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(PKS_VT_NIL);
				}
			}
#line 2554 "parser.c"
    break;

  case 61: /* macro_type: scope type_name  */
#line 567 "Parser.y"
                                        {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.scope = yyvsp[-1].ident.scope;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
				if (_bInNativeDefinition) {
					parser_startNativeMethod(yyvsp[0].ident.type);
				}
			}
#line 2567 "parser.c"
    break;

  case 62: /* macrostart: macro_type macro_declaration '(' argument_list ')' optional_description  */
#line 577 "Parser.y"
                        {	yyval.ident = yyvsp[-4].ident;
				yyval.ident.scope = yyvsp[-5].ident.scope;
				yyval.ident.type = yyvsp[-5].ident.type;
				YY_EMIT(C_SET_STACKFRAME,(GENERIC_DATA){0});
			}
#line 2577 "parser.c"
    break;

  case 64: /* var_decl: type_name variable_identifier assignment_expression  */
#line 585 "Parser.y"
                                                                    {
				parser_defineVariable(yyvsp[-1].ident.s, yyvsp[-2].ident.type, 0, yyvsp[-2].ident.arraySize);
				parser_emitAssignment(&yyvsp[-1].ident);
				freeident(&yyvsp[-1].ident);
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});
			}
#line 2588 "parser.c"
    break;

  case 65: /* var_decl: type_name variable_identifier  */
#line 590 "Parser.y"
                                                          {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, 0, yyvsp[-1].ident.arraySize);
				freeident(&yyvsp[0].ident);
			}
#line 2597 "parser.c"
    break;

  case 67: /* optional_description: T_STRING  */
#line 597 "Parser.y"
                                 {
				yywarning("Old Style macro descriptions not supported any more. Use C-Syntax style comments to describe macros.");
				freeident(&yyvsp[0].ident);
			}
#line 2606 "parser.c"
    break;

  case 76: /* non_empty_parameters: error  */
#line 615 "Parser.y"
                                {
				yyerror("illegal parameters for method call");
			}
#line 2614 "parser.c"
    break;

  case 77: /* argument_declaration: type_name variable_identifier  */
#line 619 "Parser.y"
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
#line 2629 "parser.c"
    break;

  case 78: /* argument_declaration: T_ELLIPSIS  */
#line 628 "Parser.y"
                                       {
				if (_bInNativeDefinition) {
					parser_nativeMethodAddParam(yyvsp[0].ident.type, "...");
				}
			}
#line 2639 "parser.c"
    break;

  case 81: /* $@8: %empty  */
#line 637 "Parser.y"
                         {
				start_annotation(_strdup(yyvsp[0].ident.s));
				freeident(&yyvsp[0].ident);
			}
#line 2648 "parser.c"
    break;

  case 83: /* annotation_value: T_IDENT T_ASSIGN T_STRING  */
#line 642 "Parser.y"
                                            {
				parser_defineAnnotationValue(yyvsp[-2].ident.s, yyvsp[0].ident.s);
			}
#line 2656 "parser.c"
    break;

  case 84: /* annotation_value: T_IDENT  */
#line 644 "Parser.y"
                                    {
				parser_defineAnnotationValue(yyvsp[0].ident.s, _strdup("true"));
			}
#line 2664 "parser.c"
    break;

  case 85: /* annotation_value: T_STRING  */
#line 646 "Parser.y"
                                     {
				parser_defineAnnotationValue(_strdup("value"), yyvsp[0].ident.s);
			}
#line 2672 "parser.c"
    break;

  case 89: /* $@9: %empty  */
#line 655 "Parser.y"
                                         {
					init_native();
				}
#line 2680 "parser.c"
    break;

  case 90: /* native_function_definition: T_NATIVE $@9 macrostart  */
#line 657 "Parser.y"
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
#line 2713 "parser.c"
    break;

  case 91: /* native_function_definition: error  */
#line 684 "Parser.y"
                                          {
					finalize_native();
					destroy_bytecodeBuffer(0);
				}
#line 2722 "parser.c"
    break;

  case 92: /* $@10: %empty  */
#line 689 "Parser.y"
                  { init_macroDefinition(); }
#line 2728 "parser.c"
    break;

  case 93: /* macro_definition: $@10 macrostart block  */
#line 690 "Parser.y"
                                                 {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lreturnid,0);
				bytecode_destroyAutoLabelNamePrefix(lreturnid,0);
				macro_validateMacroName(yyvsp[-1].ident.s, -1, 1);
				parser_processMethodAnnotations(yyvsp[-1].ident.s);
				YY_EMIT(C_STOP, (GENERIC_DATA){1});
				_compilerConfiguration->cb_showStatus("Defining macro %.200s",yyvsp[-1].ident.s);
				bytecode_optimizeInstructions(_currentBytecodeBuffer);
				macro_processAnnotations(&_macroParam, _currentMethodAnnotations);
				_macroParam.mp_name = yyvsp[-1].ident.s;
				if (_yyCurrentComment == NULL) {
					_yyCurrentComment = stringbuf_create(512);
				}
				_macroParam.mp_comment = stringbuf_getString(_yyCurrentComment);
				_macroParam.mp_returnType = yyvsp[-1].ident.type;
				_macroParam.mp_numberOfLocalVariables = _localVariableIndex;
				_macroParam.mp_bytecodeLength = _currentBytecodeBuffer->bb_current - _currentBytecodeBuffer->bb_start;
				_macroParam.mp_buffer = _currentBytecodeBuffer->bb_start;
				_macroParam.mp_scope = yyvsp[-1].ident.scope;
				_macroParam.mp_sourceFile = yy_getCurrentInputFilename();
				_macroParam.mp_namespaceIdx = _currentNamespaceIndex;
				_compilerConfiguration->cb_insertNewMacro(&_macroParam);
				memset(&_macroParam, 0, sizeof _macroParam);
				freeident(&yyvsp[-1].ident);
				stringbuf_reset(_yyCurrentComment);
				bytecode_closeOpenLabels();
				finalize_macroDefinition();
			}
#line 2761 "parser.c"
    break;

  case 98: /* statement: call_expression ';'  */
#line 725 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2767 "parser.c"
    break;

  case 99: /* statement: assignment ';'  */
#line 726 "Parser.y"
                                         { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2773 "parser.c"
    break;

  case 100: /* statement: if_expression  */
#line 727 "Parser.y"
                                        { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2779 "parser.c"
    break;

  case 101: /* statement: while  */
#line 728 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2785 "parser.c"
    break;

  case 102: /* statement: for_loop_expression  */
#line 729 "Parser.y"
                                              { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); }
#line 2791 "parser.c"
    break;

  case 103: /* statement: switch_expression  */
#line 730 "Parser.y"
                                            { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2797 "parser.c"
    break;

  case 108: /* statement: block  */
#line 735 "Parser.y"
                                { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2803 "parser.c"
    break;

  case 109: /* statement: increment_expression ';'  */
#line 736 "Parser.y"
                                                   { YY_EMIT(C_POP_STACK,(GENERIC_DATA){0});  }
#line 2809 "parser.c"
    break;

  case 111: /* statement: var_decl  */
#line 738 "Parser.y"
                                   {
				yyerror("Variable declarations outside method variable declaration section not yet supported.");
			}
#line 2817 "parser.c"
    break;

  case 112: /* statement: error ';'  */
#line 741 "Parser.y"
                                    {
				yyerror("Invalid statement. Expecting one of function call, assignment, if, while, case, break, continue, return, goto, increment_expression, block or label.");
				yyerrok;
			}
#line 2826 "parser.c"
    break;

  case 113: /* assignment: variable_reference assignment_expression  */
#line 746 "Parser.y"
                                                     {
				parser_emitAssignment(&yyvsp[-1].ident);
			}
#line 2834 "parser.c"
    break;

  case 114: /* $@11: %empty  */
#line 750 "Parser.y"
                                                      {
				parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
			}
#line 2842 "parser.c"
    break;

  case 115: /* assignment: assignment_target '.' T_IDENT $@11 assignment_expression  */
#line 752 "Parser.y"
                                                {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 2850 "parser.c"
    break;

  case 116: /* assignment: assignment_target '[' binary_expression ']' assignment_expression  */
#line 756 "Parser.y"
                                                                                          {
				_currentBytecodeBuffer->bb_current = bytecode_emitInstruction(_currentBytecodeBuffer, C_ASSIGN_SLOT, (GENERIC_DATA) { 0 });
			}
#line 2858 "parser.c"
    break;

  case 118: /* $@12: %empty  */
#line 762 "Parser.y"
                                           {
				parser_emitPushVariable(&yyvsp[0].ident);
			}
#line 2866 "parser.c"
    break;

  case 119: /* shorthand_assignment: variable_reference $@12 shorthand_assignment_operator expression  */
#line 764 "Parser.y"
                                                                   {
				YY_EMIT(C_BINOP, (GENERIC_DATA){yyvsp[-1].binop});
				parser_emitAssignment(&yyvsp[-3].ident);
			}
#line 2875 "parser.c"
    break;

  case 120: /* assignment_target: variable_reference  */
#line 769 "Parser.y"
                                      {
				parser_emitPushVariable(&yyvsp[0].ident);
			}
#line 2883 "parser.c"
    break;

  case 121: /* shorthand_assignment_operator: T_SH_ASSIGN_MULT  */
#line 774 "Parser.y"
                                         { yyval.binop = BIN_MUL; }
#line 2889 "parser.c"
    break;

  case 122: /* shorthand_assignment_operator: T_SH_ASSIGN_DIV  */
#line 775 "Parser.y"
                                          { yyval.binop = BIN_DIV; }
#line 2895 "parser.c"
    break;

  case 123: /* shorthand_assignment_operator: T_SH_ASSIGN_MOD  */
#line 776 "Parser.y"
                                          { yyval.binop = BIN_MOD; }
#line 2901 "parser.c"
    break;

  case 124: /* shorthand_assignment_operator: T_SH_ASSIGN_PLUS  */
#line 777 "Parser.y"
                                           { yyval.binop = BIN_ADD; }
#line 2907 "parser.c"
    break;

  case 125: /* shorthand_assignment_operator: T_SH_ASSIGN_MINUS  */
#line 778 "Parser.y"
                                            { yyval.binop = BIN_SUB; }
#line 2913 "parser.c"
    break;

  case 126: /* assignment_expression: T_ASSIGN expression  */
#line 780 "Parser.y"
                                                { yyval.v = yyvsp[0].v;	}
#line 2919 "parser.c"
    break;

  case 127: /* expression: binary_expression  */
#line 782 "Parser.y"
                              { yyval.v = yyvsp[0].v; }
#line 2925 "parser.c"
    break;

  case 130: /* $@13: %empty  */
#line 786 "Parser.y"
                                                                       { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 2931 "parser.c"
    break;

  case 133: /* range_increment: T_DOTDOT binary_expression  */
#line 789 "Parser.y"
                                                     { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_RANGE}); }
#line 2937 "parser.c"
    break;

  case 134: /* minusminus_plusplus: T_MINUSMINUS  */
#line 792 "Parser.y"
                                     { yyval.num = -1; }
#line 2943 "parser.c"
    break;

  case 135: /* minusminus_plusplus: T_PLUSPLUS  */
#line 793 "Parser.y"
                                     { yyval.num = 1; }
#line 2949 "parser.c"
    break;

  case 136: /* increment_expression: variable_reference minusminus_plusplus  */
#line 796 "Parser.y"
                                                               { 
				_currentBytecodeBuffer->bb_current = bytecode_emitIncrementExpression(_currentBytecodeBuffer, yyvsp[-1].ident.s, yyvsp[-1].ident.heapIndex, yyvsp[-1].ident.isLocalVar, (int)yyvsp[0].num);
			}
#line 2957 "parser.c"
    break;

  case 137: /* simple_term: value  */
#line 800 "Parser.y"
                      { yyval.v = yyvsp[0].v; }
#line 2963 "parser.c"
    break;

  case 140: /* constructor_expression: T_NEW T_TYPE_IDENTIFIER '(' ')'  */
#line 804 "Parser.y"
                                                        {
				YY_EMIT(C_PUSH_NEW_INSTANCE, (GENERIC_DATA){yyvsp[-2].ident.type});
			}
#line 2971 "parser.c"
    break;

  case 141: /* unary_expression: '!' binary_expression  */
#line 808 "Parser.y"
                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NOT}); }
#line 2977 "parser.c"
    break;

  case 142: /* unary_expression: '~' binary_expression  */
#line 809 "Parser.y"
                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_NOT}); }
#line 2983 "parser.c"
    break;

  case 143: /* unary_expression: '+' binary_expression  */
#line 810 "Parser.y"
                                                { yyval.v = yyvsp[0].v; }
#line 2989 "parser.c"
    break;

  case 144: /* unary_expression: '-' variable_reference  */
#line 811 "Parser.y"
                                                 { _currentBytecodeBuffer->bb_current = bytecode_emitMultiplyWithLiteralExpression(_currentBytecodeBuffer, &yyvsp[0].v, -1); }
#line 2995 "parser.c"
    break;

  case 145: /* binary_expression: simple_term  */
#line 814 "Parser.y"
                                    { yyval.ident.type = yyvsp[0].ident.type;}
#line 3001 "parser.c"
    break;

  case 146: /* binary_expression: type_cast simple_term  */
#line 815 "Parser.y"
                                                {
				yyval.ident.type = yyvsp[-1].ident.type;
				_currentBytecodeBuffer->bb_current = bytecode_emitBinaryOperation(_currentBytecodeBuffer, BIN_CAST, yyval.binop);
			}
#line 3010 "parser.c"
    break;

  case 147: /* binary_expression: binary_expression '.' T_IDENT  */
#line 820 "Parser.y"
                                                      {
				yyval.ident.type = parser_pushFieldIndexWithError(yyvsp[-2].ident.type, yyvsp[0].ident.s);
				YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); 
			}
#line 3019 "parser.c"
    break;

  case 149: /* binary_expression: binary_expression '[' expression ']'  */
#line 825 "Parser.y"
                                                               { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AT}); }
#line 3025 "parser.c"
    break;

  case 150: /* binary_expression: binary_expression '~' binary_expression  */
#line 826 "Parser.y"
                                                                    { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_MATCH}); }
#line 3031 "parser.c"
    break;

  case 151: /* binary_expression: binary_expression T_NMATCH binary_expression  */
#line 827 "Parser.y"
                                                                         { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NMATCH}); }
#line 3037 "parser.c"
    break;

  case 152: /* binary_expression: binary_expression '&' binary_expression  */
#line 828 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_AND}); }
#line 3043 "parser.c"
    break;

  case 153: /* binary_expression: binary_expression '|' binary_expression  */
#line 829 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_OR}); }
#line 3049 "parser.c"
    break;

  case 154: /* binary_expression: binary_expression '+' binary_expression  */
#line 830 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_ADD}); }
#line 3055 "parser.c"
    break;

  case 155: /* binary_expression: binary_expression '^' binary_expression  */
#line 831 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_XOR}); }
#line 3061 "parser.c"
    break;

  case 156: /* binary_expression: binary_expression '-' binary_expression  */
#line 832 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SUB}); }
#line 3067 "parser.c"
    break;

  case 157: /* binary_expression: binary_expression '*' binary_expression  */
#line 833 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MUL}); }
#line 3073 "parser.c"
    break;

  case 158: /* binary_expression: binary_expression '/' binary_expression  */
#line 834 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_DIV}); }
#line 3079 "parser.c"
    break;

  case 159: /* binary_expression: binary_expression '%' binary_expression  */
#line 835 "Parser.y"
                                                                        { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_MOD}); }
#line 3085 "parser.c"
    break;

  case 160: /* binary_expression: binary_expression T_SHIFT_LEFT binary_expression  */
#line 836 "Parser.y"
                                                                                { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_LEFT}); }
#line 3091 "parser.c"
    break;

  case 161: /* binary_expression: binary_expression T_SHIFT_RIGHT binary_expression  */
#line 837 "Parser.y"
                                                                            { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_SHIFT_RIGHT}); }
#line 3097 "parser.c"
    break;

  case 162: /* binary_expression: binary_expression T_POWER_TO binary_expression  */
#line 838 "Parser.y"
                                                                         { YY_EMIT(C_BINOP, (GENERIC_DATA){BIN_POWER}); }
#line 3103 "parser.c"
    break;

  case 163: /* @14: %empty  */
#line 839 "Parser.y"
                                                  {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, andid, _shortcutJumpLevel,BRA_TOS_IF_FALSE);
				yyval.num = _shortcutJumpLevel++;
			}
#line 3112 "parser.c"
    break;

  case 164: /* binary_expression: binary_expression T_AND @14 binary_expression  */
#line 842 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, andid, (int)yyvsp[-1].num);
			}
#line 3121 "parser.c"
    break;

  case 165: /* @15: %empty  */
#line 846 "Parser.y"
                                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, orid, _shortcutJumpLevel,BRA_TOS_IF_TRUE);
				yyval.num = _shortcutJumpLevel++;
			}
#line 3130 "parser.c"
    break;

  case 166: /* binary_expression: binary_expression T_OR @15 binary_expression  */
#line 849 "Parser.y"
                                            { 
				yyval.ident.type = PKS_VT_BOOLEAN; 
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, orid, (int)yyvsp[-1].num);
			}
#line 3139 "parser.c"
    break;

  case 167: /* binary_expression: binary_expression '<' binary_expression  */
#line 853 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LT}); }
#line 3145 "parser.c"
    break;

  case 168: /* binary_expression: binary_expression '>' binary_expression  */
#line 854 "Parser.y"
                                                                  { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GT}); }
#line 3151 "parser.c"
    break;

  case 169: /* binary_expression: binary_expression T_LE binary_expression  */
#line 855 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_LE}); }
#line 3157 "parser.c"
    break;

  case 170: /* binary_expression: binary_expression T_GE binary_expression  */
#line 856 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_GE}); }
#line 3163 "parser.c"
    break;

  case 171: /* binary_expression: binary_expression T_EQ binary_expression  */
#line 857 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_EQ}); }
#line 3169 "parser.c"
    break;

  case 172: /* binary_expression: binary_expression T_NE binary_expression  */
#line 858 "Parser.y"
                                                                   { yyval.ident.type = PKS_VT_BOOLEAN; YY_EMIT(C_LOGICAL_OPERATION, (GENERIC_DATA){CT_NE}); }
#line 3175 "parser.c"
    break;

  case 173: /* binary_expression: '(' binary_expression ')'  */
#line 859 "Parser.y"
                                                        { yyval.v = yyvsp[-1].v; }
#line 3181 "parser.c"
    break;

  case 174: /* binary_expression: variable_reference assignment_expression  */
#line 860 "Parser.y"
                                                                   {
				parser_emitAssignment(&yyvsp[-1].ident);
			}
#line 3189 "parser.c"
    break;

  case 176: /* condition: '(' binary_expression  */
#line 867 "Parser.y"
                                                {
				yyerror("Missing closing parenthesis )");
			}
#line 3197 "parser.c"
    break;

  case 177: /* value: T_VARIABLE  */
#line 871 "Parser.y"
                           {
				parser_emitPushVariable(&yyvsp[0].ident);
				yyval.ident.type = yyvsp[0].ident.type;
			}
#line 3206 "parser.c"
    break;

  case 178: /* value: string  */
#line 875 "Parser.y"
                                 {
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[0].ident.s});
				yyval.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[0].ident);
			}
#line 3216 "parser.c"
    break;

  case 179: /* value: simple_literal  */
#line 880 "Parser.y"
                                         {	yyval.ident.type = yyvsp[0].ident.type;	}
#line 3222 "parser.c"
    break;

  case 180: /* value: T_IDENT  */
#line 881 "Parser.y"
                                  {
				yyerror("Undefined identifier %s", yyvsp[0].ident.s);
				parser_emitPushVariable(&yyvsp[0].ident);
				yyval.ident.type = PKS_VT_STRING;  
			}
#line 3232 "parser.c"
    break;

  case 181: /* string: T_STRING  */
#line 887 "Parser.y"
                         {	yyval.ident = yyvsp[0].ident; }
#line 3238 "parser.c"
    break;

  case 182: /* string: string T_STRING  */
#line 888 "Parser.y"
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
#line 3253 "parser.c"
    break;

  case 183: /* break: T_BREAK opt_num ';'  */
#line 900 "Parser.y"
                        {	bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel-(int)yyvsp[-1].num,BRA_ALWAYS); }
#line 3259 "parser.c"
    break;

  case 184: /* continue: T_CONTINUE opt_num ';'  */
#line 902 "Parser.y"
                                       {
				// in the case this is a continue in a for(int i;b;i++) loop, generate the i++ code before continuing.
				parser_flushBuffer(_breaklevel-(int)yyvsp[-1].num+1);
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel-(int)yyvsp[-1].num,BRA_ALWAYS); 
			}
#line 3269 "parser.c"
    break;

  case 185: /* return_expression: T_RETURN optional_bterm  */
#line 909 "Parser.y"
                                                {
				YY_EMIT(C_STOP,(GENERIC_DATA){0});
			}
#line 3277 "parser.c"
    break;

  case 188: /* opt_num: %empty  */
#line 916 "Parser.y"
                {	yyval.num = 1;	}
#line 3283 "parser.c"
    break;

  case 189: /* opt_num: T_NUM  */
#line 917 "Parser.y"
                                {	yyval.num = yyvsp[0].num; }
#line 3289 "parser.c"
    break;

  case 194: /* case_selector: T_DEFAULT ':'  */
#line 926 "Parser.y"
                                      {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NIL, (GENERIC_DATA){.longValue=0});
			}
#line 3297 "parser.c"
    break;

  case 195: /* case_condition: integer_literal  */
#line 931 "Parser.y"
                                        {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_NUMBER, (GENERIC_DATA){.longValue=yyvsp[0].v.data.longValue});
			}
#line 3305 "parser.c"
    break;

  case 196: /* case_condition: T_STRING  */
#line 934 "Parser.y"
                                   {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_STRING, (GENERIC_DATA){.string=yyvsp[0].ident.s});
			}
#line 3313 "parser.c"
    break;

  case 197: /* case_condition: T_NUM T_DOTDOT T_NUM  */
#line 937 "Parser.y"
                                               {
				bytecode_addSwitchCondition(_currentBytecodeBuffer, _breaklevel, PKS_VT_RANGE, (GENERIC_DATA){.range.r_start=yyvsp[-2].num, .range.r_end=yyvsp[0].num});
			}
#line 3321 "parser.c"
    break;

  case 198: /* label: T_IDENT ':'  */
#line 941 "Parser.y"
                            {
				bytecode_createBranchLabel(_currentBytecodeBuffer, yyvsp[-1].ident.s);
				freeident(&yyvsp[-1].ident);
			}
#line 3330 "parser.c"
    break;

  case 199: /* goto_expression: T_GOTO T_IDENT  */
#line 947 "Parser.y"
                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitGotoLabelInstruction(yyvsp[0].ident.s,_currentBytecodeBuffer,BRA_ALWAYS);
				freeident(&yyvsp[0].ident);
			}
#line 3339 "parser.c"
    break;

  case 200: /* $@16: %empty  */
#line 954 "Parser.y"
                        {
				_breaklevel++;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, switchTableId,_breaklevel,BRA_ALWAYS);
				bytecode_startSwitchTable(_breaklevel);
			}
#line 3349 "parser.c"
    break;

  case 201: /* switch_expression: T_SWITCH '(' value ')' $@16 '{' case_clauses '}'  */
#line 960 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, switchTableId,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(switchTableId,_breaklevel);
				bytecode_flushSwitchTable(_currentBytecodeBuffer, _breaklevel);
				_breaklevel--;
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3362 "parser.c"
    break;

  case 202: /* $@17: %empty  */
#line 970 "Parser.y"
                                         {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3371 "parser.c"
    break;

  case 203: /* for_loop_expression: T_FOR for_clause $@17 local_block  */
#line 973 "Parser.y"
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
#line 3388 "parser.c"
    break;

  case 206: /* $@18: %empty  */
#line 989 "Parser.y"
                                       {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3396 "parser.c"
    break;

  case 207: /* $@19: %empty  */
#line 991 "Parser.y"
                                                    {
				parser_switchToBuffer(_breaklevel+1);
			}
#line 3404 "parser.c"
    break;

  case 208: /* $@20: %empty  */
#line 993 "Parser.y"
                                        {
				YY_EMIT(C_POP_STACK,(GENERIC_DATA){0}); 
				parser_switchToBuffer(0);
			}
#line 3413 "parser.c"
    break;

  case 209: /* for_to_clause: '(' opt_for_initializer $@18 ';' binary_expression ';' $@19 for_increment $@20 ')'  */
#line 996 "Parser.y"
                              {
				yyval.ident = yyvsp[-8].ident;
			}
#line 3421 "parser.c"
    break;

  case 211: /* $@21: %empty  */
#line 1001 "Parser.y"
                                                        {
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
			}
#line 3429 "parser.c"
    break;

  case 212: /* opt_for_initializer: type_name variable_identifier $@21 assignment_expression  */
#line 1003 "Parser.y"
                                                {
				yyval.ident = yyvsp[-2].ident;
			}
#line 3437 "parser.c"
    break;

  case 213: /* for_clause: for_to_clause  */
#line 1007 "Parser.y"
                              {
				yyval.ident = yyvsp[0].ident;
			}
#line 3445 "parser.c"
    break;

  case 214: /* for_clause: in_clause  */
#line 1010 "Parser.y"
                                    {
				yyval.ident = yyvsp[0].ident;
			}
#line 3453 "parser.c"
    break;

  case 215: /* for_clause: error  */
#line 1013 "Parser.y"
                                {
				yyval.ident.s = 0;
				yyval.ident.stringIsAlloced = FALSE;
				yyerror("Illegal for-loop expression.");
				yyerrok;
			}
#line 3464 "parser.c"
    break;

  case 216: /* in_clause_begin: type_name variable_identifier  */
#line 1020 "Parser.y"
                                               {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=_localVariableIndex});
				parser_defineVariable(yyvsp[0].ident.s, yyvsp[-1].ident.type, (intptr_t)0, yyvsp[-1].ident.arraySize);
				yyval.ident = yyvsp[0].ident;
				yyval.ident.type = yyvsp[-1].ident.type;
			}
#line 3477 "parser.c"
    break;

  case 217: /* in_clause_begin: T_VARIABLE  */
#line 1029 "Parser.y"
                                   {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, yyvsp[0].ident.s, &key);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
				parser_newForeachCursor();
				YY_EMIT(C_PUSH_INTEGER_LITERAL, (GENERIC_DATA){.intValue=sym.s_index});
				yyval.ident = yyvsp[0].ident;
			}
#line 3491 "parser.c"
    break;

  case 218: /* in_clause: '(' in_clause_begin ':' expression ')'  */
#line 1039 "Parser.y"
                                                       {
				SYMBOL 	sym;
				char *	key;
				sym = sym_find(_currentIdentifierContext, "foreach", &key);
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,
						(GENERIC_DATA){function_getIndexOfFunction((void*)VALUE(sym))}, 3);
				yyval.ident = yyvsp[-3].ident;
			}
#line 3504 "parser.c"
    break;

  case 219: /* $@22: %empty  */
#line 1048 "Parser.y"
                        {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lstartid,_breaklevel);
			}
#line 3512 "parser.c"
    break;

  case 220: /* $@23: %empty  */
#line 1050 "Parser.y"
                                    {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lendid,_breaklevel,BRA_IF_FALSE);
				_breaklevel++;
			}
#line 3521 "parser.c"
    break;

  case 221: /* while: T_WHILE $@22 condition $@23 local_block  */
#line 1053 "Parser.y"
                                      {
				_breaklevel--;
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, lstartid,_breaklevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, lendid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lstartid,_breaklevel);
				bytecode_destroyAutoLabelNamePrefix(lendid,_breaklevel);
			}
#line 3533 "parser.c"
    break;

  case 225: /* $@24: %empty  */
#line 1069 "Parser.y"
                                       {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, iffailid,_iflevel,BRA_IF_FALSE);
				_iflevel++;
			}
#line 3542 "parser.c"
    break;

  case 226: /* $@25: %empty  */
#line 1072 "Parser.y"
                                      {
				_iflevel--;
			}
#line 3550 "parser.c"
    break;

  case 227: /* if_expression: T_IF condition $@24 local_block $@25 else_clause  */
#line 1074 "Parser.y"
                                      {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, ifdoneid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(ifdoneid,_iflevel);
			}
#line 3559 "parser.c"
    break;

  case 228: /* else_clause: %empty  */
#line 1079 "Parser.y"
             {
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3568 "parser.c"
    break;

  case 229: /* $@26: %empty  */
#line 1083 "Parser.y"
                                 {
				bytecode_emitGotoInstruction(_currentBytecodeBuffer, ifdoneid,_iflevel,BRA_ALWAYS);
				bytecode_generateAutoLabelNamePrefix(_currentBytecodeBuffer, iffailid,_iflevel);
				bytecode_destroyAutoLabelNamePrefix(iffailid,_iflevel);
			}
#line 3578 "parser.c"
    break;

  case 234: /* @27: %empty  */
#line 1095 "Parser.y"
                            {
				// Native call
				_currentNativeMethodCalled = yyvsp[-1].funcp;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.funcp = yyvsp[-1].funcp;
			}
#line 3590 "parser.c"
    break;

  case 235: /* call_expression: T_FUNC '(' @27 parameter_list closing_paren  */
#line 1101 "Parser.y"
                                                       {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, C_0FUNC,(GENERIC_DATA){function_getIndexOfFunction(yyvsp[-4].funcp)}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
				_currentNativeMethodCalled = 0;
			}
#line 3600 "parser.c"
    break;

  case 236: /* @28: %empty  */
#line 1106 "Parser.y"
                                                     {
				_currentNativeMethodCalled = 0;
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.funcp = 0;
			}
#line 3611 "parser.c"
    break;

  case 237: /* call_expression: function_id_or_pointer '(' @28 parameter_list closing_paren  */
#line 1111 "Parser.y"
                                                       {
				if (yyvsp[-4].ident.operation == C_MACRO_REF_LOCAL) {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, yyvsp[-4].ident.operation,(GENERIC_DATA){.intValue = yyvsp[-4].ident.heapIndex}, *_currentFunctionCallParamIndexP);
				} else {
					_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, yyvsp[-4].ident.operation,(GENERIC_DATA){.string = yyvsp[-4].ident.s}, *_currentFunctionCallParamIndexP);
					freeident(&yyvsp[-4].ident);
				}
				_currentFunctionCallParamIndexP--;
			}
#line 3625 "parser.c"
    break;

  case 240: /* @29: %empty  */
#line 1123 "Parser.y"
                       {
				_currentFunctionCallParamIndexP++;
				*_currentFunctionCallParamIndexP = 0;
				yyval.funcp = &_functionTable[FUNC_CreateArray];
			}
#line 3635 "parser.c"
    break;

  case 241: /* array_constructor: '[' @29 parameter_list ']'  */
#line 1127 "Parser.y"
                                             {
				_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
					C_0FUNC,(GENERIC_DATA){FUNC_CreateArray}, *_currentFunctionCallParamIndexP);
				_currentFunctionCallParamIndexP--;
			}
#line 3645 "parser.c"
    break;

  case 242: /* @30: %empty  */
#line 1133 "Parser.y"
                     {
		_currentFunctionCallParamIndexP++;
		*_currentFunctionCallParamIndexP = 0;
		yyval.funcp = &_functionTable[FUNC_CreateMap];
	}
#line 3655 "parser.c"
    break;

  case 243: /* map_constructor: '{' @30 optional_map_associates '}'  */
#line 1137 "Parser.y"
                                      {
		_currentBytecodeBuffer->bb_current = bytecode_emitFunctionCall(_currentBytecodeBuffer, 
			C_0FUNC,(GENERIC_DATA){FUNC_CreateMap}, *_currentFunctionCallParamIndexP);
		_currentFunctionCallParamIndexP--;
	}
#line 3665 "parser.c"
    break;

  case 248: /* @31: %empty  */
#line 1153 "Parser.y"
                                     { 
				YY_EMIT(C_PUSH_STRING_LITERAL, (GENERIC_DATA){.string=yyvsp[-1].ident.s});
				yyval.v.type = C_PUSH_STRING_LITERAL;
				freeident(&yyvsp[-1].ident);
				(*_currentFunctionCallParamIndexP) += 2;
			}
#line 3676 "parser.c"
    break;

  case 250: /* function_id_or_pointer: '*' variable_reference  */
#line 1161 "Parser.y"
                                               {
				yyval.ident.operation =  yyvsp[0].ident.isLocalVar ? C_MACRO_REF_LOCAL : C_MACRO_REF;
				if (yyvsp[0].ident.isLocalVar) {
					yyval.ident.heapIndex = yyvsp[0].ident.heapIndex;
				} else {
					yyval.ident = yyvsp[0].ident;
				}
			}
#line 3689 "parser.c"
    break;

  case 251: /* function_id_or_pointer: T_IDENT  */
#line 1170 "Parser.y"
                                {
				yyval.ident = yyvsp[0].ident;
				yyval.ident.operation = C_MACRO;
			}
#line 3698 "parser.c"
    break;

  case 252: /* parameter: expression  */
#line 1175 "Parser.y"
                           { yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; }
#line 3704 "parser.c"
    break;

  case 253: /* parameter: T_ELLIPSIS expression  */
#line 1176 "Parser.y"
                                                { 
				yyval.ident.type = yyvsp[0].ident.type; (*_currentFunctionCallParamIndexP)++; 
				YY_EMIT(C_SPREAD, (GENERIC_DATA){1});
			}
#line 3713 "parser.c"
    break;

  case 254: /* type_cast: '(' type_name ')'  */
#line 1181 "Parser.y"
                                        {	
				yyval.ident.type = yyvsp[-1].ident.type;
				yyval.ident.arraySize = yyvsp[-1].ident.arraySize;
			}
#line 3722 "parser.c"
    break;

  case 255: /* type_name: T_TYPE_IDENTIFIER  */
#line 1186 "Parser.y"
                               {
				yyval.ident.type = yyvsp[0].ident.type;
				yyval.ident.arraySize = 0;
			}
#line 3731 "parser.c"
    break;

  case 256: /* type_name: T_TYPE_IDENTIFIER array_size  */
#line 1190 "Parser.y"
                                                        {	
				yyval.ident.type = PKS_VT_OBJECT_ARRAY;
				yyval.ident.arraySize = yyvsp[0].ident.arraySize;
			}
#line 3740 "parser.c"
    break;

  case 258: /* array_size: '[' T_NUM ']'  */
#line 1196 "Parser.y"
                                        {
				yyval.ident.arraySize = (int)yyvsp[-1].num;
			}
#line 3748 "parser.c"
    break;

  case 259: /* boolean_literal: T_TRUE  */
#line 1200 "Parser.y"
                        {
			yyval.v.type = C_PUSH_BOOLEAN_LITERAL; 
			yyval.v.data.booleanValue = 1;
		}
#line 3757 "parser.c"
    break;

  case 260: /* boolean_literal: T_FALSE  */
#line 1203 "Parser.y"
                            {
			yyval.v.type = C_PUSH_BOOLEAN_LITERAL; 
			yyval.v.data.booleanValue = 0;
		}
#line 3766 "parser.c"
    break;

  case 261: /* null_literal: T_NULL  */
#line 1208 "Parser.y"
                     {
			yyval.v.type = C_PUSH_NULL_LITERAL; 
			yyval.v.data.booleanValue = 0;
		}
#line 3775 "parser.c"
    break;

  case 262: /* float_literal: T_FLOATING_POINT_NUMBER  */
#line 1213 "Parser.y"
                                       {
				yyval.v.type = C_PUSH_FLOAT_LITERAL; 
				yyval.v.data.doubleValue = yyvsp[0].v.data.doubleValue;
			}
#line 3784 "parser.c"
    break;

  case 263: /* integer_literal: T_NUM  */
#line 1218 "Parser.y"
                       {
				yyval.v.type = C_PUSH_LONG_LITERAL; 
				yyval.v.data.longValue  = yyvsp[0].num;
			}
#line 3793 "parser.c"
    break;

  case 264: /* integer_literal: '-' T_NUM  */
#line 1222 "Parser.y"
                                    {
				yyval.ident.type = PKS_VT_NUMBER;
				yyval.v.type = C_PUSH_LONG_LITERAL; 
				yyval.v.data.longValue  = -yyvsp[0].num;
			}
#line 3803 "parser.c"
    break;

  case 265: /* character_literal: T_CHARACTER  */
#line 1229 "Parser.y"
                               {
				yyval.v.type = C_PUSH_CHARACTER_LITERAL; 
				yyval.v.data.uchar = (char)yyvsp[0].num;
			}
#line 3812 "parser.c"
    break;

  case 266: /* simple_literal: integer_literal  */
#line 1234 "Parser.y"
                                { 
				if (!_bDefiningConst) {
					bytecode_emitPushParameterInstruction(yyvsp[0].v.data.longValue);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_NUMBER;
			}
#line 3825 "parser.c"
    break;

  case 267: /* simple_literal: float_literal  */
#line 1242 "Parser.y"
                                        { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_FLOAT_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_FLOAT;
			}
#line 3838 "parser.c"
    break;

  case 268: /* simple_literal: character_literal  */
#line 1250 "Parser.y"
                                            { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_CHARACTER_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_CHAR;
			}
#line 3851 "parser.c"
    break;

  case 269: /* simple_literal: null_literal  */
#line 1258 "Parser.y"
                                       { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_NULL_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_NIL;
			}
#line 3864 "parser.c"
    break;

  case 270: /* simple_literal: boolean_literal  */
#line 1266 "Parser.y"
                                          { 
				if (!_bDefiningConst) {
					YY_EMIT(C_PUSH_BOOLEAN_LITERAL, yyvsp[0].v.data);
				} else {
					yyval.v = yyvsp[0].v;
				}
				yyval.ident.type = PKS_VT_BOOLEAN;
			}
#line 3877 "parser.c"
    break;


#line 3881 "parser.c"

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

#line 1274 "Parser.y"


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

