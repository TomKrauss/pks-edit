/*
 * MacroTypes.c
 *
 * Describes the types of the PKSMacroC scripting language.
 *
 * PROJECT: PKSEDIT
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * author: Tom
 * created: 13.03.2022
 */

#include "alloc.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "pksmacro.h"
#include "pksmacrocvm.h"
#include "symbols.h"
#include "winfo.h"
#include "funcdef.h"
#include "stringutil.h"

static PKS_TYPE_DESCRIPTOR** _typeDescriptors;
static int _typeTableSize = 0;

static void types_destroyDescriptorProperties(PKS_TYPE_DESCRIPTOR* pType) {
	TYPE_PROPERTY_DESCRIPTOR* pDescriptors = pType->ptd_elements.ptd_properties;
	if (!pType->ptd_isUnionType && !pType->ptd_isValueType) {
		// This hack assumes, that PARAMETER_ENUM_VALUEs have almost the same structure
		// as TYPE_PROPERTY_DESCRIPTORs - a documentation and a name field - both allocated
		// and both at the same structure offset.
		PARAMETER_ENUM_VALUE* pTd = pType->ptd_elements.ptd_enumValues;
		if (pTd) {
			for (int nProp = 0; nProp < pType->ptd_numberOfProperties; nProp++) {
				free((char*)pTd[nProp].pev_documentation);
				free((char*)pTd[nProp].pev_name);
			}
		}
	}

	free(pDescriptors);
	pType->ptd_elements.ptd_properties = 0;
	pType->ptd_numberOfProperties = 0;
}

/*
 * Destroy a type descriptor with all allocated dependent objects.
 */
void types_destroyDescriptor(PKS_TYPE_DESCRIPTOR* pType) {
	if(!pType) {
		return;
	}
	types_destroyDescriptorProperties(pType);
	free((char*)pType->ptd_name);
	free((char*)pType->ptd_documentation);
	free(pType);
}

/*
 * Destroy all types previously registered.
 */
void types_destroy() {
	if (_typeDescriptors == 0) {
		return;
	}
	for (int i = 0; i < _typeTableSize; i++) {
		types_destroyDescriptor(_typeDescriptors[i]);
		_typeDescriptors[i] = 0;
	}
	free(_typeDescriptors);
	_typeDescriptors = 0;
}

static int types_ensureCapacity(int nTypeIndex) {
	if (nTypeIndex < 0) {
		return 0;
	}
	if (nTypeIndex >= _typeTableSize) {
		void* p = realloc(_typeDescriptors, sizeof *_typeDescriptors * (nTypeIndex + 64));
		if (p == 0) {
			return 0;
		}
		_typeDescriptors = p;
		memset(_typeDescriptors + _typeTableSize, 0, sizeof *_typeDescriptors * (nTypeIndex + 64 - _typeTableSize));
		_typeTableSize = nTypeIndex + 64;
	}
	return 1;
}

/*
 * Determine the next free type index. Allocate or resize the type table if needed.
 */
int types_getNextTypeIndex() {
	if (_typeDescriptors == 0) {
		int nSize = 64;
		_typeDescriptors = calloc(sizeof * _typeDescriptors, nSize);
		_typeTableSize = nSize;
		return 0;
	}
	for (int i = 0; i < _typeTableSize; i++) {
		if (_typeDescriptors[i] == 0) {
			return i;
		}
	}
	int nResult = _typeTableSize;
	if (!types_ensureCapacity(nResult)) {
		return -1;
	}
	return nResult;
}

/*
 * Register one type in the MacroC type registry. If 'nPreferredIndex is greater or equals 0
 * it is used as the internal type index in PKSMacroC, if it is negative, a dynamic type index
 * is created.
 */
int types_register(int nPreferredIndex, PKS_TYPE_DESCRIPTOR *pTemplate) {
	PKS_VALUE_TYPE t;
	int nNext = types_getNextTypeIndex();
	char* unused;
	SYMBOL s = sym_find(sym_getKeywordContext(), pTemplate->ptd_name, &unused);
	if (s.s_type == S_TYPE_IDENTIFIER) {
		t = s.s.symbol.s_valueType;
	} else {
		t = nPreferredIndex;
	}
	if (nPreferredIndex < 0) {
		return -1;
	}
	if (!types_ensureCapacity(t)) {
		return -1;
	}
	PKS_TYPE_DESCRIPTOR* pDescriptor = _typeDescriptors[t];
	if (pDescriptor == 0) {
		pDescriptor = calloc(1, sizeof * pDescriptor);
		pDescriptor->ptd_name = _strdup(pTemplate->ptd_name);
		_typeDescriptors[t] = pDescriptor;
		pDescriptor->ptd_type = t;
		if (pDescriptor->ptd_name[0] != '#') {
			// do not register "special types names"
			sym_createSymbol(sym_getKeywordContext(), (char*)pDescriptor->ptd_name, S_TYPE_IDENTIFIER, t, (GENERIC_DATA) { 0 }, 0);
		}
		pDescriptor->ptd_isEnumType = pTemplate->ptd_isEnumType;
		pDescriptor->ptd_isUnionType= pTemplate->ptd_isUnionType;
	} else {
		if (pDescriptor->ptd_isEnumType != pTemplate->ptd_isEnumType) {
			return -1;
		}
		free((char*)pDescriptor->ptd_documentation);
		pDescriptor->ptd_documentation = 0;
		if (t <= PKS_VT_EDITOR_HANDLE) {
			// For default PKS Edit types - ensure proper properties.
			pTemplate->ptd_isValueType = pDescriptor->ptd_isValueType;
			pTemplate->ptd_hasDefaultValue = pDescriptor->ptd_hasDefaultValue;
			pTemplate->ptd_hasDynamicSize = pDescriptor->ptd_hasDynamicSize;
			pTemplate->ptd_isHandleType = pDescriptor->ptd_isHandleType;
		}
	}
	if (pTemplate->ptd_documentation) {
		pDescriptor->ptd_documentation = _strdup(pTemplate->ptd_documentation);
	}
	pDescriptor->ptd_hasDefaultValue = pTemplate->ptd_hasDefaultValue;
	pDescriptor->ptd_callbacks = pTemplate->ptd_callbacks;
	pDescriptor->ptd_hasDynamicSize = pTemplate->ptd_hasDynamicSize;
	pDescriptor->ptd_isValueType = pTemplate->ptd_isValueType;
	pDescriptor->ptd_isHandleType = pTemplate->ptd_isHandleType;
	pDescriptor->ptd_isUnionType = pTemplate->ptd_isUnionType;
	if (!pDescriptor->ptd_isValueType && !pDescriptor->ptd_isHandleType && !pDescriptor->ptd_isUnionType) {
		if (pDescriptor->ptd_elements.ptd_enumValues) {
			for (int i = 0; i < pDescriptor->ptd_numberOfProperties; i++) {
				PARAMETER_ENUM_VALUE* pSource = &pDescriptor->ptd_elements.ptd_enumValues[i];
				if (pSource->pev_name) {
					sym_remove(sym_getKeywordContext(), (char*)pSource->pev_name);
				}
			}
		}
	}
	types_destroyDescriptorProperties(pDescriptor);
	pDescriptor->ptd_numberOfProperties = pTemplate->ptd_numberOfProperties;
	if (pTemplate->ptd_isEnumType) {
		if (pTemplate->ptd_elements.ptd_enumValues) {
			pDescriptor->ptd_elements.ptd_enumValues = calloc(pTemplate->ptd_numberOfProperties, sizeof * pTemplate->ptd_elements.ptd_enumValues);
			if (pDescriptor->ptd_elements.ptd_enumValues == NULL) {
				return -1;
			}
			PARAMETER_ENUM_VALUE* pSource = pTemplate->ptd_elements.ptd_enumValues;
			PARAMETER_ENUM_VALUE* pTarget = pDescriptor->ptd_elements.ptd_enumValues;
			for (int i = 0; i < pDescriptor->ptd_numberOfProperties; i++) {
				if (pSource->pev_documentation) {
					pTarget->pev_documentation  = _strdup(pSource->pev_documentation);
				}
				if (pSource->pev_name) {
					pTarget->pev_name = _strdup(pSource->pev_name);
					sym_createSymbol(sym_getKeywordContext(), (char*)pTarget->pev_name, S_ENUM, 0, (GENERIC_DATA) {
						.val = (intptr_t)pTarget
					}, 0);
				}
				pTarget->pev_val = pSource->pev_val;
				pTarget->pev_elementType = pSource->pev_elementType;
				pSource++;
				pTarget++;
			}
		}
	} else if (pTemplate->ptd_isUnionType) {
		if (pTemplate->ptd_elements.ptd_properties && pTemplate->ptd_numberOfProperties) {
			pDescriptor->ptd_elements.ptd_subTypes = calloc(pTemplate->ptd_numberOfProperties, sizeof * pTemplate->ptd_elements.ptd_subTypes);
			if (!pDescriptor->ptd_elements.ptd_subTypes) {
				return -1;
			}
			for (int i = 0; i < pDescriptor->ptd_numberOfProperties; i++) {
				pDescriptor->ptd_elements.ptd_subTypes[i] = pTemplate->ptd_elements.ptd_subTypes[i];
			}
		}
	} else {
		// struct type.
		if (pTemplate->ptd_elements.ptd_properties && pTemplate->ptd_numberOfProperties) {
			pDescriptor->ptd_elements.ptd_properties = calloc(pTemplate->ptd_numberOfProperties, sizeof * pTemplate->ptd_elements.ptd_properties);
			if (!pDescriptor->ptd_elements.ptd_properties) {
				return -1;
			}
			for (int i = 0; i < pDescriptor->ptd_numberOfProperties; i++) {
				TYPE_PROPERTY_DESCRIPTOR* pSource = &pTemplate->ptd_elements.ptd_properties[i];
				TYPE_PROPERTY_DESCRIPTOR* pTarget = &pDescriptor->ptd_elements.ptd_properties[i];
				pTarget->tpd_type = pSource->tpd_type;
				pTarget->tpd_elementType = pSource->tpd_elementType;
				pTarget->tpd_name = _strdup(pSource->tpd_name);
				if (pSource->tpd_documentation) {
					pTarget->tpd_documentation = _strdup(pSource->tpd_documentation);
				}
			}
		}
	}
	return pDescriptor->ptd_type;
}

/*
 * Close a file, when a FILE type object is garbagge collected.
 */
static void file_close(PKS_VALUE v) {
	FILE* fp = (FILE*)TOP_DATA_POINTER(memory_getNestedObjectPointer(v, 0));
	if (fp) {
		fclose(fp);
		memory_setNestedObject(v, 0, (PKS_VALUE) {.pkv_type = PKS_VT_NIL});
	}
}

/*
 * Converts a WINFO structure to a HWND handle to be stored in the EDITOR_HANDLE. 
 */
static void* types_toHwnd(const WINFO* wp) {
	return wp->ww_handle;
}

/*
 * Register the default types of PKSMacroC
 */
void types_registerDefaultTypes() {
	if (_typeDescriptors != 0 && _typeDescriptors[PKS_VT_NIL]) {
		return;
	}
	types_register(PKS_VT_NIL, &(PKS_TYPE_DESCRIPTOR) { .ptd_name = "#undefined#", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_BOOLEAN, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "boolean", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_NUMBER, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "int", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_STRING, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "string", .ptd_isValueType = 0, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_FLOAT, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "float", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_CHAR, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "char", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_RANGE, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "range", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_OBJECT_ARRAY, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "#array#", .ptd_isValueType = 0, .ptd_hasDynamicSize = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_MAP, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "map", .ptd_isValueType = 0, .ptd_hasDynamicSize = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_AUTO, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = "auto", .ptd_isValueType = 1, .ptd_hasDefaultValue = 1});
	types_register(PKS_VT_FILE, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = PKS_TYPE_FILE, .ptd_isValueType = 0, .ptd_objectSize = 1, .ptd_hasDefaultValue = 0, 
		.ptd_isHandleType = 1,
		.ptd_callbacks = {
			.tc_close = (T_FINALIZER)file_close
		}});
	TYPE_PROPERTY_DESCRIPTOR mapDescriptors[] = {
			{.tpd_type = PKS_VT_STRING, .tpd_name = "key"},
			{.tpd_type = PKS_VT_AUTO, .tpd_name = "value"},
	};
	types_register(PKS_VT_MAP_ENTRY, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = PKS_TYPE_MAP_ENTRY, .ptd_isValueType = 0, .ptd_objectSize = 1, .ptd_hasDefaultValue = 0,
		.ptd_elements.ptd_properties = mapDescriptors, .ptd_numberOfProperties = DIM(mapDescriptors)
	});
	types_register(PKS_VT_EDITOR_HANDLE, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = PKS_TYPE_EDITOR, .ptd_isValueType = 0, .ptd_objectSize = 1, .ptd_hasDefaultValue = 0,
		.ptd_isHandleType = 1,
		.ptd_callbacks = {
			.tc_handleFromMacroMemory = ww_winfoFromWorkwinHandle,
			.tc_handleToMacroMemory = types_toHwnd,
	}});
	TYPE_PROPERTY_DESCRIPTOR caretDescriptors[] = {
			{.tpd_type = PKS_VT_NUMBER, .tpd_name = "line"},
			{.tpd_type = PKS_VT_NUMBER, .tpd_name = "offset"},
			{.tpd_type = PKS_VT_NUMBER, .tpd_name = "column"},
	};
	types_register(PKS_VT_CARET, &(PKS_TYPE_DESCRIPTOR) {.ptd_name = PKS_TYPE_CARET, .ptd_isValueType = 0, .ptd_objectSize = 3, .ptd_hasDefaultValue = 0,
		.ptd_elements.ptd_properties = caretDescriptors, .ptd_numberOfProperties = DIM(caretDescriptors)
	});
}

/*
 * Returns the "type descriptor" for the PKS value type or null of an unknown value type is passed.
 */
PKS_TYPE_DESCRIPTOR* types_getDescriptorForType(PKS_VALUE_TYPE t) {
	return _typeDescriptors != 0 && t >= 0 && t < _typeTableSize ? _typeDescriptors[t] : 0;
}

/*
 * Answer true, if the passed type exists.
 */
int types_existsType(PKS_VALUE_TYPE t) {
	return types_getDescriptorForType(t) != 0;
}

/*
 * Returns the PKS_VALUE_TYPE for a given type name.
 */
PKS_VALUE_TYPE types_forName(const char* pszName) {
	if (strcmp(pszName, "void") == 0) {
		return PKS_VT_NIL;
	}
	PKS_TYPE_DESCRIPTOR* pDT = types_getTypeDescriptor(pszName);
	return pDT == 0 ? PKS_VT_AUTO : pDT->ptd_type;
}

/*
 * Returns the name of a given PKSMacroC value type.
 */
const char* types_nameFor(PKS_VALUE_TYPE t) {
	if (t == PKS_VT_NIL) {
		return "void";
	}
	if (t == PKS_VT_OBJECT_ARRAY) {
		return "string[]";
	}
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(t);
	return pDescriptor ? pDescriptor->ptd_name : "?";
}

/*
 * Check, whether a value with type `assignedType` can be assigned to a variable with type `targetType`.
 * This will consider union types and auto types etc when doing the calculation.
 */
int types_isAssignable(PKS_VALUE_TYPE targetType, PKS_VALUE_TYPE assignedType) {
	if (targetType == PKS_VT_AUTO || assignedType == PKS_VT_AUTO || assignedType == targetType) {
		return 1;
	}
	if (targetType == PKS_VT_FLOAT || targetType == PKS_VT_NUMBER) {
		return assignedType == PKS_VT_FLOAT || assignedType == PKS_VT_NUMBER;
	}
	PKS_TYPE_DESCRIPTOR* pDT = types_getDescriptorForType(targetType);
	if (pDT && pDT->ptd_isUnionType) {
		for (int i = 0; i < pDT->ptd_numberOfProperties; i++) {
			if (types_isAssignable(pDT->ptd_elements.ptd_subTypes[i], assignedType)) {
				return 1;
			}
		}
	}
	return 0;
}

/*
 * Return the finalizer for a given value type or 0 if not finalizer exists.
 */
T_FINALIZER types_getFinalizer(PKS_VALUE_TYPE vType) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(vType);
	return pDescriptor ? pDescriptor->ptd_callbacks.tc_close : 0;
}

/*
 * Return the converter for a given value handle or 0 if not converter exists.
 */
T_CONVERT_HANDLE types_getConverterFromMemory(PKS_VALUE_TYPE vType) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(vType);
	return pDescriptor ? pDescriptor->ptd_callbacks.tc_handleFromMacroMemory : 0;
}

/*
 * Return the converter for a given value handle or 0 if not converter exists.
 */
T_CONVERT_HANDLE types_getConverterToMemory(PKS_VALUE_TYPE vType) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(vType);
	return pDescriptor ? pDescriptor->ptd_callbacks.tc_handleToMacroMemory : 0;
}

/*
 * Returns true, if a type is a value type.
 */
BOOL types_isValueType(PKS_VALUE_TYPE vType) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(vType);
	return pDescriptor ? pDescriptor->ptd_isValueType : 0;
}

/*
 * Returns true, if this is a "handle" type wrapping a native C pointer (FILE*, WINFO*, ...) 
 */
BOOL types_isHandleType(PKS_VALUE_TYPE vType) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(vType);
	return pDescriptor ? pDescriptor->ptd_isHandleType : 0;
}

/*
 * Returns true, if objects of the given type are automatically created when declaring them.
 */
BOOL types_hasDefaultValue(PKS_VALUE_TYPE vType) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(vType);
	return pDescriptor ? pDescriptor->ptd_hasDefaultValue : 0;
}

/*
 * Used for structured data types to define the number of instance variables. 
 */
int types_getObjectSize(PKS_VALUE_TYPE t) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(t);
	if (pDescriptor) {
		return pDescriptor->ptd_numberOfProperties;
	}
	return 0;
}

/*
 * Returns true, if the passed value type is a "structured" type.
 */
inline BOOL types_isStructuredType(PKS_VALUE_TYPE t) {
	return types_getObjectSize(t) > 0;
}

/*
 * Returns the index for a given types property name or -1, if that cannot be determined.
 * The pProperty parameter receives the internal index of the property for memory-object access.
 * The pType parameter receives the known element type.
 */
int types_indexForProperty(PKS_VALUE_TYPE t, const char* pszPropertyName, int* pProperty, PKS_VALUE_TYPE *pType) {
	*pProperty = 0;
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(t);
	if (pDescriptor != 0 && !pDescriptor->ptd_isEnumType && pDescriptor->ptd_elements.ptd_properties != 0) {
		for (int i = 0; i < pDescriptor->ptd_numberOfProperties; i++) {
			if (strcmp(pszPropertyName, pDescriptor->ptd_elements.ptd_properties[i].tpd_name) == 0) {
				*pProperty = pDescriptor->ptd_elements.ptd_properties[i].tpd_type;
				*pType = pDescriptor->ptd_elements.ptd_properties[i].tpd_elementType;
				return i;
			}
		}
	}
	return -1;
}

/*
 * Returns the name of a property of a structured object given the type index and the property index.
 */
const char* types_getPropertyName(PKS_VALUE_TYPE t, int aPropertyIndex) {
	PKS_TYPE_DESCRIPTOR* pDescriptor = types_getDescriptorForType(t);
		if (pDescriptor != 0 && !pDescriptor->ptd_isEnumType && pDescriptor->ptd_elements.ptd_properties != 0 && pDescriptor->ptd_numberOfProperties > aPropertyIndex) {
			return pDescriptor->ptd_elements.ptd_properties[aPropertyIndex].tpd_name;
	}
	return 0;
}

/*
 * Returns the "type descriptor" for the named type.
 */
PKS_TYPE_DESCRIPTOR* types_getTypeDescriptor(const char* pszTypeName) {
	char* unused;
	SYMBOL s = sym_find(sym_getKeywordContext(), pszTypeName, &unused);
	if (s.s_type != S_TYPE_IDENTIFIER) {
		return 0;
	}
	PKS_VALUE_TYPE t = s.s.symbol.s_valueType;
	return types_getDescriptorForType(t);
}

/*
 * Returns the enum value table for a PKSMacroC enum type plus the respective size. The type is searched,
 * where the enum values start with a given prefix.
 */
int types_getEnumDescriptorForEnumPrefix(const char* pszPrefix, PARAMETER_ENUM_VALUE** pValues, int* pCount, PKS_VALUE_TYPE* pType) {
	PKS_VALUE_TYPE t;
	
	if (_typeDescriptors == 0) {
		return 0;
	}
	for (t = PKS_VT_FILE; t < _typeTableSize; t++) {
		PKS_TYPE_DESCRIPTOR* pDescriptor = _typeDescriptors[t];
		if (pDescriptor != 0 && pDescriptor->ptd_isEnumType && pDescriptor->ptd_numberOfProperties > 0) {
			if (string_startsWith(pDescriptor->ptd_elements.ptd_enumValues[0].pev_name, pszPrefix)) {
				*pCount = pDescriptor->ptd_numberOfProperties;
				*pValues = pDescriptor->ptd_elements.ptd_enumValues;
				*pType = t;
				return 1;

			}
		}
	}
	return 0;
}




