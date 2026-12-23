/*
 * ParseMacros.c
 *
 * PROJECT: PKSEDIT - Configuration
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 * 
 * author: Tom
 * created: 07.02.1991
 */

#include "pksmacro.h"
#include "pksmacrocvm.h"
#include "funcdef.h"
#include "symbols.h"
#include "stringutil.h"
#include "xdialog.h"

extern HINSTANCE	hInst;
extern void yyerror(const char* s, ...);

/*--------------------------------------------------------------------------
 * function_initializeFunctionsAndTypes()
 */
int function_initializeFunctionsAndTypes(void) {
	static int initialized;
	NATIVE_FUNCTION	*		ep;
	NATIVE_FUNCTION *		epend;
	char *			pszCopy;
	int				idx = 0;

	if (initialized) {
		return 1;
	}
	// Initializes the function table sizes.
	function_getNumberOfStaticallyDefinedFunctions();
	initialized = TRUE;
	for (ep = _functionTable, epend = ep+_functionTableSize; ep < epend;  ep++, idx++) {
		if ((pszCopy = (char*)macro_loadStringResource(idx)) == 0 ||
			!sym_createSymbol(sym_getKeywordContext(), pszCopy, S_EDFUNC, 0, (GENERIC_DATA) {
			.val = (intptr_t)ep
		}, 0)) {
			return 0;
		}
	}
	return 1;
}

/*
 * Returns the enum value with the given name in the given enum nPksValueType.
 */
PARAMETER_ENUM_VALUE* function_getParameterEnumValue(const char* pszEnumType, const char* pszEnumName) {
	char* unused;
	SYMBOL sym = sym_find(sym_getKeywordContext(), pszEnumName, &unused);
	if (sym.s_type == S_ENUM) {
		return (PARAMETER_ENUM_VALUE * )VALUE(sym);
	}
	return 0;
}

/*--------------------------------------------------------------------------
 * function_enumValueFor()
 */
long function_enumValueFor(const PARAMETER_ENUM_VALUE *enp)
{
	return enp->pev_val;
}

/*--------------------------------------------------------------------------
 * function_getIndexOfFunction()
 */
int function_getIndexOfFunction(const NATIVE_FUNCTION *ep)
{
	return (int)(size_t)(ep - _functionTable);
}

/*
 * Returns the internally defined number of parameters of a native macro function.
 */
int function_getParameterCount(NATIVE_FUNCTION* ep) {
	if (ep->nf_paramCount >= 0) {
		return ep->nf_paramCount;
	}
	function_initializeFunctionsAndTypes();
	char* pT = ep->nf_paramTypes;
	int nCount = 0;
	pT++;

	while (*pT) {
		if (*pT == PARAM_TYPE_ENUM || *pT == PARAM_TYPE_BITSET) {
			while (*pT != '_') {
				if (!*pT) {
					return nCount+1;
				}
				pT++;
			}
		}
		nCount++;
		pT++;
	}
	ep->nf_paramCount = nCount;
	return nCount;
}

/*
 * Returns the parameter type descriptor for a given String.
 */
static PARAMETER_TYPE_DESCRIPTOR function_getPTDescriptor(const char* pT) {
	char tType = *pT;
	PKS_VALUE_TYPE nPksValueType;
	if (tType == PARAM_TYPE_ENUM || tType == PARAM_TYPE_BITSET) {
		char szPrefix[20];
		char* pszDest = szPrefix;
		pT++;
		while (*pT) {
			*pszDest++ = *pT;
			if (*pT++ == '_') {
				break;
			}
		}
		*pszDest = 0;
		PARAMETER_ENUM_VALUE* pMatch;
		int nCount;

		if (types_getEnumDescriptorForEnumPrefix(szPrefix, &pMatch, &nCount, &nPksValueType)) {
			return (PARAMETER_TYPE_DESCRIPTOR) {
				.pt_type = tType,
					.pt_valueType = nPksValueType,
					.pt_enumVal = pMatch,
					.pt_enumCount = nCount
			};
		}
	}
	int bEllipsis = 0;
	int bOptional = 0;
	switch (tType) {
	case PARAM_TYPE_EDITOR_WINDOW: nPksValueType = PKS_VT_EDITOR_HANDLE; break;
	case PARAM_TYPE_INT: nPksValueType = PKS_VT_NUMBER; break;
	case PARAM_TYPE_STRING_ARRAY: nPksValueType = PKS_VT_OBJECT_ARRAY; break;
	case PARAM_TYPE_BOOLEAN: nPksValueType = PKS_VT_BOOLEAN; break;
	case PARAM_TYPE_ENUM: nPksValueType = PKS_VT_NUMBER; break;
	case PARAM_TYPE_BITSET: nPksValueType = PKS_VT_NUMBER; break;
	case PARAM_TYPE_VOID: nPksValueType = PKS_VT_NIL; break;
	case PARAM_TYPE_PKS_VALUE: nPksValueType = PKS_VT_AUTO; bEllipsis = 1; bOptional = 1; break;
	default: nPksValueType = PKS_VT_STRING; break;
	}
	return (PARAMETER_TYPE_DESCRIPTOR) {
		.pt_type = tType,
			.pt_isEllipsis = bEllipsis,
			.pt_isOptional = bOptional,
			.pt_valueType = nPksValueType
	};
}

/*
 * Returns the parameter descriptor for a function for the n-th parameter. Parameter count
 * starts with 1, parameter nPksValueType 0 is the return nPksValueType of the function.
 */
PARAMETER_TYPE_DESCRIPTOR function_getParameterTypeDescriptor(NATIVE_FUNCTION* ep, int nParamIdx) {
	char* pT = ep->nf_paramTypes;
	PARAMETER_TYPE tType = 'P';

	function_initializeFunctionsAndTypes();

	if (!pT) {
		pT = "P";
	}
	while (*pT && --nParamIdx >= 0) {
		if (*pT == PARAM_TYPE_ENUM || *pT == PARAM_TYPE_BITSET) {
			while (*pT != '_') {
				if (!*pT) {
					goto notfound;
				}
				pT++;
			}
		}
		pT++;
	}
notfound:
	return function_getPTDescriptor(pT);
}

/*
 * Returns the signature of a native function.
 */
API_SIGNATURE function_getSignature(NATIVE_FUNCTION* ep) {
	int minParams = 0;
	int maxParams = 32767;
	if (ep->nf_parameterDescriptors) {
		for (int i = 1; i < ep->nf_parameterDescriptorCount; i++) {
			PARAMETER_TYPE_DESCRIPTOR ptd = ep->nf_parameterDescriptors[i];
			if (!ptd.pt_isOptional && !ptd.pt_isEllipsis) {
				minParams++;
			}
			if (ptd.pt_isEllipsis) {
				maxParams = 32767;
				break;
			}
		}
	}
	return (API_SIGNATURE) {
		.as_maxParameters = maxParams,
		.as_minParameters = minParams,
		.as_returnType = ep->nf_parameterDescriptors,
		.as_numberOfArgumentDescriptors = ep->nf_parameterDescriptorCount,
		.as_argumentDescriptors = ep->nf_parameterDescriptors+1
	};
}

/*
 * Can be used to find out, whether a method is more tightly integrated with the macroC VM and works on PKS_VALUES directly.
 * Signature is: PKS_VALUE myMethod(EXECUTION_CONTEXT*pContext, PKS_VALUE* pValues, int nArguments)
 */
int function_hasInternalVMPrototype(NATIVE_FUNCTION* ep) {
	return ep->nf_paramTypes[0] == PARAM_TYPE_PKS_VALUE;
}

/*--------------------------------------------------------------------------
 * function_parameterIsFormStart()
 */
int function_parameterIsFormStart(NATIVE_FUNCTION *ep, int parno) {
	if (parno > 1)
		return 0;
	PARAMETER_TYPE_DESCRIPTOR ptd = function_getParameterTypeDescriptor(ep, parno);
	return ptd.pt_enumVal && (string_startsWith(ptd.pt_enumVal->pev_name, "FORM_"));
}

static int function_parseArgumentDeclaration(PARAMETER_TYPE_DESCRIPTOR* pdt, char* pszStart) {
	char* pszIdent = 0;
	char* pszRun = pszStart;
	char c = 0;
	while (1) {
		c = *pszRun++;
		if (c == ' ' || c == 0) {
			pszRun[-1] = 0;
			if (strcmp(pszStart, "...") == 0) {
				pdt->pt_isEllipsis = 1;
				pdt->pt_valueType = PKS_VT_AUTO;
				return 1;
			}
			else {
				pdt->pt_valueType = pdt->pt_arrayDimension > 0 ? PKS_VT_OBJECT_ARRAY : types_forName(pszStart);
			}
			break;
		}
		if (c == '?') {
			pszRun[-1] = 0;
			pdt->pt_isOptional = 1;
		}
		else if (c == '[') {
			pszRun[-1] = 0;
			pdt->pt_arrayDimension++;
		}
	}
	if (c != 0 && strlen(pszRun) <= MAX_PARAM_IDENTIFIER_SIZE) {
		strcpy(pdt->pt_identifier, pszRun);
	}
	return 0;
}

/*
 * Parse the parameter descriptor given a signature (e.g.: void, int p1, auto? anotherParam, char[] result).
 */
static PARAMETER_TYPE_DESCRIPTOR* function_parseParameterDescriptors(const char* pszParamSignature, const char* pszSignature, int* pNParameters) {
	char buffer[512];
	PARAMETER_TYPE_DESCRIPTOR pdtArray[16];

	*pNParameters = 0;
	if (!pszSignature || !*pszSignature || strlen(pszSignature) > sizeof buffer -1) {
		return 0;
	}
	memset(pdtArray, 0, sizeof pdtArray);
	strcpy(buffer, pszSignature);
	char* pszStart = strtok(buffer, ",");
	if (!*pszParamSignature) {
		return 0;
	}
	pdtArray[0] = function_getPTDescriptor(pszParamSignature);
	if (pszStart[0] == '#') {
		function_parseArgumentDeclaration(pdtArray, pszStart + 1);
		pszStart = strtok(NULL, ",");
	}
	*pNParameters = 1;
	while (pszStart && *pNParameters < 16) {
		PARAMETER_TYPE_DESCRIPTOR* pdt = &pdtArray[*pNParameters];
		(*pNParameters)++;
		if (function_parseArgumentDeclaration(pdt, pszStart)) {
			break;
		}
		pszStart = strtok(NULL, ",");
	}
	if (*pNParameters == 0) {
		return 0;
	}
	size_t nSize = *pNParameters * sizeof(PARAMETER_TYPE_DESCRIPTOR);
	PARAMETER_TYPE_DESCRIPTOR* pResult = malloc(nSize);
	if (pResult != 0) {
		memcpy(pResult, pdtArray, nSize);
	} else {
		*pNParameters = 0;
	}
	return pResult;
}

/*
 * Register a macro C function given the name with which it should be visible in PKSMacroC, the windows proc name, the optional
 * module (if null it is loaded from PKS Edit), the signature description and an optional help text.
 */
int function_registerNativeFunctionWithHandler(const char* pszMacroCName, const char* pszFunctionName, const char* pszModule,
		const char* pszParamTypes, const char* pszDescription, const char* pszParameters, void (*reportError)(const char* s, ...)) {
		int ret = 1;
	HINSTANCE hInstance = hInst;
	int newTableSize;
	int nStatic = function_getNumberOfStaticallyDefinedFunctions();
	newTableSize = _functionTableSize;
	if (pszModule && strcmp(pszModule, "PKSEDIT") != 0) {
		hInstance = LoadLibrary(pszModule);
		if (hInstance == NULL) {
			hInstance = hInst;
		}
	}
	char* existingKey;
	SYMBOL symbol = sym_find(sym_getKeywordContext(), pszMacroCName, &existingKey);
	int nIndex;
	if (symbol.s_type == S_EDFUNC) {
		nIndex = (int)((NATIVE_FUNCTION*)VALUE(symbol) - _functionTable);
	}
	else {
		nIndex = newTableSize++;
	}
	long long (*p)() = nIndex < nStatic ? 0 : GetProcAddress(hInstance, pszFunctionName);
	if (!p && nIndex >= nStatic) {
		ret = 0;
		reportError("Cannot find proc address for %s (lib=%s)", pszFunctionName, pszModule ? pszModule : "PKSEDIT");
		return 0;
	} else {
		int nMax = MAX_NATIVE_FUNCTIONS;
		if (nIndex >= nMax) {
			reportError("Too many native functions.");
			return 0;
		} else {
			NATIVE_FUNCTION* pFunc = &_functionTable[nIndex];
			if (nIndex < nStatic) {
				free((char*)pFunc->nf_description);
				free(pFunc->nf_parameterDescriptors);
				pFunc->nf_parameterDescriptors = 0;
				pFunc->nf_description = 0;
				if (!pszParamTypes) {
					pszParamTypes = pFunc->nf_paramTypes;
				}
			} else {
				if (!pszParamTypes) {
					pszParamTypes = "";
				}
				function_destroyRegisteredNative(pFunc);
				sym_createSymbol(sym_getKeywordContext(), (char*)pszMacroCName, S_EDFUNC, 0, (GENERIC_DATA) {
					.val = (intptr_t)pFunc
				}, 0);
				pFunc->nf_name = _strdup(pszMacroCName);
				pFunc->nf_paramTypes = _strdup(pszParamTypes);
				pFunc->nf_execute = p;
			}
			pFunc->nf_description = pszDescription ? _strdup(pszDescription) : 0;
			if (pszParameters && pszParameters[0]) {
				pFunc->nf_parameterDescriptors = function_parseParameterDescriptors(pszParamTypes, pszParameters, &pFunc->nf_parameterDescriptorCount);
			}
			_functionTableSize = newTableSize;
		}
	}
	if (hInstance != hInst) {
		FreeLibrary(hInstance);
	}
	return ret;
}


/*
 * Register a macro C function given the name with which it should be visible in PKSMacroC, the windows proc name, the optional
 * module (if null it is loaded from PKS Edit), the signature description and an optional help text.
 */
int function_registerNativeFunction(const char* pszMacroCName, const char* pszFunctionName, const char* pszModule,
	const char* pszParamTypes, const char* pszDescription, const char* pszParameters) {
	return function_registerNativeFunctionWithHandler(pszMacroCName, pszFunctionName, pszModule, pszParamTypes, pszDescription, pszParameters, interpreter_raiseError);
}


