/*
 * MacroCFunctions.c
 *
 * Provides functions to be invoked from the PKSMacroC language.
 *
 * PROJECT: PKSEDIT
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * author : TOM
 * created: 13.03.1991
 *
 */

#include <windows.h>
#include <CommCtrl.h>
#include <stdio.h>
#include <Shlwapi.h>
#include <corecrt_io.h>
#include "hashmap.h"
#include "arraylist.h"
#include "documentmodel.h"
#include "mainframe.h"
#include "winfo.h"
#include "jsonparser.h"
#include "pathname.h"
#include "textblocks.h"
#include "findandreplace.h"
#include "editorconfiguration.h"
#include "editoperations.h"
#include "edierror.h"
#include "caretmovement.h"
#include "stringutil.h"
#include "edctype.h"
#include "pksmacrocvm.h"
#include "fileutil.h"
#include "customcontrols.h"
#include "grammar.h"
#include "crossreferencelinks.h"

typedef struct tag_JSON_ENCODE_OPTION {
	// whether the output should contain indents and newlines
	int jeo_prettyPrint : 1;
	// whether keys should be sorted alphabetically in the output
	int jeo_sortKeys : 1;
	// whether arrays should be sorted in the output
	int jeo_sortLists : 1;
	int jeo_indentSize;
	int jeo_indentLevel;
	int jeo_elementCount;
	STRING_BUF* jeo_outputBuffer;
} JSON_ENCODE_OPTION;


static int json_encodeEntry(intptr_t k, intptr_t v, void* pParam);
static void json_encodeArrayList(ARRAY_LIST* list, JSON_ENCODE_OPTION* pOption);
static void json_encodeMap(HASHMAP* map, JSON_ENCODE_OPTION* pOption);

static const char* consoleFileName = "console.log";

static const PKS_VALUE PKS_V_NIL = {.pkv_type = PKS_VT_NIL};
static const PKS_VALUE PKS_V_TRUE = { .pkv_type = PKS_VT_BOOLEAN, .pkv_data.booleanValue = 1 };
static const PKS_VALUE PKS_V_FALSE = { .pkv_type = PKS_VT_BOOLEAN, .pkv_data.booleanValue = 0 };

static int macroc_expectNumberOfArgs(int nExpected, int nArgs, const char* pszFunction) {
	if (nArgs < nExpected) {
		interpreter_raiseError("Invalid number of arguments (%d) for %s. Must pass at least %d arguments.", nArgs, pszFunction, nExpected);
		return 0;
	}
	return 1;
}

static int macroc_expectArgumentTypes(int nArguments, const PKS_VALUE_TYPE *pTypes, 
		int nArgsPassed, PKS_VALUE* pValues, const char* pszFunction) {
	if (!macroc_expectNumberOfArgs(nArguments, nArgsPassed, pszFunction)) {
		return 0;
	}
	for (int i = 0; i < nArguments; i++) {
		if (!types_isAssignable(pTypes[i], pValues[i].pkv_type)) {
			interpreter_raiseError("Invalid argument type for argument %d of %s. Expected %s, but got %s.", i+1, pszFunction, 
				types_nameFor(pTypes[i]), types_nameFor(pValues[i].pkv_type));
			return 0;
		}
	}
	return 1;
}

/*
 * Opens the console, if not yet open. 
 */
static FTABLE* macroc_openConsole() {
	char szCompleteFileName[EDMAXPATHLEN];

	string_concatPathAndFilename(szCompleteFileName, config_getPKSEditTempPath(), consoleFileName);
	FTABLE* fp = ft_fpbyname(szCompleteFileName);
	if (!fp) {
		fp = ft_openFileWithoutFileselector(szCompleteFileName, 0L, &(FT_OPEN_OPTIONS) {.fo_dockName = DOCK_NAME_RIGHT, .fo_isNewFile = 1});
		if (fp) {
			fp->flags |= F_RDONLY|F_TRANSIENT;
		}
	}
	return fp;
}

/*
 * Print a text to the PKS Edit console.
 */
static long long macroc_printToConsole(int bNewLine, const char* pszText) {
	FTABLE* fp = macroc_openConsole();
	if (!fp) {
		return 0;
	}
	if (!pszText) {
		pszText = "";
	}
	WINFO* wp = WIPOI(fp);
	PASTE pasteBuffer;
	memset(&pasteBuffer, 0, sizeof pasteBuffer);
	strcpy(_linebuf, pszText);
	strcat(_linebuf, bNewLine ? "\n\n" : "\n");
	if (bl_convertTextToPasteBuffer(&pasteBuffer, _linebuf, _linebuf + strlen(_linebuf), '\n', 0, 0)) {
		CARET oldCaret = wp->caret;
		bl_pasteBlock(wp, &pasteBuffer, 0, oldCaret.offset, 0);
		ln_removeFlag(fp->firstl, fp->lastl, LNMODIFIED);
		ft_setFlags(fp, fp->flags & ~F_MODIFIED);
		bl_free(&pasteBuffer);
	}
	return 1;
}

/*
 * Print a text including a trailing newline to the PKS Edit console.
 */
long long macroc_println(const char* pszText) {
	return macroc_printToConsole(1, pszText);
}

/*
 * Print a text to the PKS Edit console.
 */
long long macroc_print(const char* pszText) {
	return macroc_printToConsole(0, pszText);
}

/*
 * Empty the console.
 */
long long macroc_clearConsole() {
	char szCompleteFileName[EDMAXPATHLEN];

	string_concatPathAndFilename(szCompleteFileName, config_getPKSEditTempPath(), consoleFileName);
	FTABLE* fp = ft_fpbyname(szCompleteFileName);
	if (!fp) {
		return 0;
	}
	WINFO* wp = WIPOI(fp);
	LINE* lpLast = fp->lastl->prev;
	caret_placeCursorInCurrentFile(wp, 0, 0);
	bl_delete(wp, fp->firstl, lpLast, 0, lpLast->len, 0, 0);
	ft_setFlags(fp, fp->flags & ~F_MODIFIED);
	wp->caret.linePointer = fp->firstl;
	wp->caret.ln = 0;
	wp->caret.offset = 0;
	wp->cachedLineIndex = 0;
	wp->lpMinln = fp->firstl;
	render_repaintAllForFile(fp);
	return 1;
}

/*
 * Open the PKS Edit toast window and show a message from MacroC code.
 */
PKS_VALUE macroc_showInfoMessage(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	PKS_VALUE_TYPE expectedTypes[] = { PKS_VT_STRING };
	if (!macroc_expectArgumentTypes(1, expectedTypes, nArgs, pValues, "ShowInfoMessage")) {
		return PKS_V_FALSE;
	}
	const char* pszMessage = memory_accessString(pValues[0]);
	COLORREF color = CLR_DEFAULT;
	if (nArgs > 1) {
		if (pValues[1].pkv_type == PKS_VT_NUMBER) {
			color = (COLORREF)pValues[1].pkv_data.longValue;
		} else if (pValues[1].pkv_type == PKS_VT_STRING) {
			color = json_convertColor(memory_accessString(pValues[1]));
		}
	}
	cust_createToastWindow(pszMessage, color);
	return PKS_V_TRUE;
}

/*
 * Fold an array with numbers, given the macroc iterable and an optional start value.
 */
PKS_VALUE macroc_fold(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectNumberOfArgs(1, nArgs, "fold")) {
		return PKS_V_NIL;
	}
	PKS_VALUE arg1 = pValues[0];
	double value = 0;
	PKS_VALUE argStartValue = {
		.pkv_type = PKS_VT_NUMBER,
		.pkv_data.longValue = 0
	};
	if (nArgs > 1) {
		argStartValue = pValues[1];
	}
	return interpreter_foldIterable(arg1, argStartValue);
}

/*
 * Join an iterable object, given the macroc array and an optional delimiter.
 */
PKS_VALUE macroc_join(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectNumberOfArgs(1, nArgs, "join")) {
		return PKS_V_NIL;
	}
	PKS_VALUE arg1 = pValues[0];
	const char* pszDelim = ", ";
	if (nArgs > 1) {
		PKS_VALUE argDelimiter = pValues[1];
		if (argDelimiter.pkv_type == PKS_VT_STRING) {
			pszDelim = memory_accessString(argDelimiter);
		}
	}
	interpreter_joinIterable(_linebuf, &_linebuf[LINEBUFSIZE], arg1, pszDelim);
	return memory_createObject(pContext, PKS_VT_STRING, 0, _linebuf);
}

/*
 * Convert a text to upper / lower / toggle case.
 */
static char* macroc_convertChars(const char* pszString, CC_OPERATION operation) {
	char c;
	char* pszDest = _linebuf;
	char* pszEnd = &_linebuf[MAXLINELEN-3];
	while ((c = *pszString++) != 0 && pszDest < pszEnd) {
		char c1 = c;
		if (operation == CC_TOGGLE || operation == CC_UPPER) {
			c1 = _l2uset[c];
		}
		if ((c == c1 && operation == CC_TOGGLE) || operation == CC_LOWER) {
			c1 = _u2lset[c];
		}
		*pszDest++ = c1;
	}
	*pszDest = 0;
	return _linebuf;
}

char* macroc_toupper(const char* pszString) {
	return macroc_convertChars(pszString, CC_UPPER);
}


char* macroc_tolower(const char* pszString) {
	return macroc_convertChars(pszString, CC_LOWER);
}

/*
 * Tokenize a string and split into subtokens delimited by pszCharacters.
 */
ARRAY_LIST * macroc_stringTokenize(const char* pszString, const char* pszCharacters) {
	ARRAY_LIST* pResult = arraylist_create(7);
	if (!pszString) {
		return pResult;
	}
	if (!pszCharacters) {
		pszCharacters = " \t";
	}
	char* pszInput = _strdup(pszString);
	const char* pszNext = strtok(pszInput, pszCharacters);
	while (pszNext) {
		arraylist_add(pResult, _strdup(pszNext));
		pszNext = strtok(0, pszCharacters);
	}
	free(pszInput);
	return pResult;
}

/*
 * Implements the FileOpen() which opens a file for reading or writing.
 */
PKS_VALUE macroc_fileOpen(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectArgumentTypes(1, (const PKS_VALUE_TYPE[]) { PKS_VT_STRING }, nArgs, pValues, "FileOpen")) {
		return PKS_V_NIL;
	}
	const char* pszFilename = memory_accessString(pValues[0]);
	const char* pszAccessMode = nArgs > 1 && pValues[1].pkv_type == PKS_VT_STRING ? memory_accessString(pValues[1]) : "r";
	FILE* fp = fopen(pszFilename, pszAccessMode);
	if (!fp) {
		return PKS_V_NIL;
	}
	return memory_createHandleObject(pContext, PKS_VT_FILE, fp);
}

const char* macroc_accessString(PKS_VALUE v, int idx) {
	const char* pszResult = memory_accessString(v);
	if (!pszResult) {
		interpreter_raiseError("Expecting argument %d to be of type string.", idx);
		return "";
	}
	return pszResult;
}

/*
 * Implements the PathCreateFromSegments() which creates a windows path concatenating multiple path segments.
 */
PKS_VALUE macroc_pathCreateFromSegments(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectNumberOfArgs(2, nArgs, "PathCreateFromSegments")) {
		return PKS_V_NIL;
	}
	for (int i = 0; i < nArgs; i++) {
		if (pValues[i].pkv_type != PKS_VT_STRING) {
			interpreter_raiseError("All arguments passed to PathCreateFromSegments must have a type of string.");
			return PKS_V_NIL;
		}
	}
	int i = 0;
	const char* pszDir = macroc_accessString(pValues[0], 0);
	char* pszResult = malloc(EDMAXPATHLEN);
	if (pszResult == NULL) {
		return PKS_V_NIL;
	}
	size_t total = strlen(pszDir);
	while (i < nArgs - 1) {
		const char* pszNext = macroc_accessString(pValues[i+1], i+1);
		total += (strlen(pszNext) + 2);
		if (total > EDMAXPATHLEN) {
			free(pszResult);
			return PKS_V_NIL;
		}
		string_concatPathAndFilename(_linebuf, pszDir, pszNext);
		strcpy(pszResult, _linebuf);
		pszDir = pszResult;
		i++;
	}
	PathCanonicalize(_linebuf, pszResult);
	free(pszResult);
	return memory_createObject(pContext, PKS_VT_STRING, 0, _linebuf);
}

/*
 * Implements the FileReadLine() method, which reads and returns one line of text from a given file (FileReadLine(fp)).
 */
PKS_VALUE macroc_fileReadLine(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	PKS_VALUE_TYPE t = PKS_VT_FILE;
	if (!macroc_expectArgumentTypes(1, (const PKS_VALUE_TYPE[]) { t }, nArgs, pValues, "FileReadLine")) {
		return PKS_V_NIL;
	}
	FILE* fp = memory_handleForValue(pValues[0]);
	if (fp == 0) {
		interpreter_raiseError("0 filepointer used in FileReadLine");
	} else {
		if (fgets(_linebuf, MAXLINELEN, fp)) {
			_linebuf[strcspn(_linebuf, "\r\n")] = 0;
			return memory_createObject(pContext, PKS_VT_STRING, 0, _linebuf);
		}
	}
	return PKS_V_NIL;
}

/*
 * Implements the FileReadBytes() method, which reads and returns up to a specified number of bytes from a file.
 */
PKS_VALUE macroc_fileReadBytes(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	PKS_VALUE_TYPE t = PKS_VT_FILE;
	if (!macroc_expectArgumentTypes(2, (const PKS_VALUE_TYPE[]) { t, PKS_VT_NUMBER }, nArgs, pValues, "FileReadBytes")) {
		return PKS_V_NIL;
	}
	FILE* fp = memory_handleForValue(pValues[0]);
	if (fp == 0) {
		interpreter_raiseError("0 filepointer used in FileReadBytes");
	} else {
		long long size = pValues[1].pkv_data.longValue;
		char* pBuf = calloc(size+1, 1);
		if (pBuf == 0) {
			interpreter_raiseError("Not enough memory to read %ld bytes in FileReadBytes", size);
			return PKS_V_NIL;
		}
		size_t nGot = fread(pBuf, 1, size, fp);
		if (nGot == 0) {
			return PKS_V_NIL;
		}
		pBuf[nGot] = 0;
		PKS_VALUE result = memory_createObject(pContext, PKS_VT_STRING, 0, pBuf);
		free(pBuf);
		return result;
	}
	return PKS_V_NIL;
}

/*
 * Implements the FileWriteLine() method, which writes one line of text to a given file (FileWriteLine(fp, s)).
 */
PKS_VALUE macroc_fileWriteLine(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	BOOL bSuccess = 0;
	if (!macroc_expectNumberOfArgs(2, nArgs, "FileWriteLine")) {
		return PKS_V_NIL;
	}
	PKS_VALUE_TYPE t = PKS_VT_FILE;
	if (pValues[0].pkv_type != t || pValues[1].pkv_type != PKS_VT_STRING) {
		interpreter_raiseError("No file pointer / no string to write passed to FileWriteLine");
	}
	else {
		FILE* fp = memory_handleForValue(pValues[0]);
		if (fp == 0) {
			interpreter_raiseError("0 filepointer used in FileWriteLine");
		}
		else {
			bSuccess = fputs(memory_accessString(pValues[1]), fp) >= 0;
			fputc('\n', fp);
		}
	}
	return (PKS_VALUE) {
		.pkv_type = VT_BOOL, .pkv_data.booleanValue = bSuccess
	};
}

/*
 * Implements the FileOpen() which opens a file for reading or writing.
 */
PKS_VALUE macroc_fileClose(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectArgumentTypes(1, (const PKS_VALUE_TYPE[]){ PKS_VT_FILE }, nArgs, pValues, "FileClose")) {
		return PKS_V_NIL;
	}
	FILE* fp = memory_handleForValue(pValues[0]);
	if (fp) {
		fclose(fp);
		memory_setNestedPointer(pValues[0], 0, (MAKE_TYPED_OBJECT_POINTER(0, 0, 0)));
	}
	return PKS_V_TRUE;
}

/*
 * Determine the index of one object in another. Supported combinations: search any type of object in an array
 * or search a substring or a character inside a string.
 */
PKS_VALUE macroc_indexOf(EXECUTION_CONTEXT* pContext, const PKS_VALUE* pValues, int nArgs) {
	macroc_expectNumberOfArgs(2, nArgs, "IndexOf");
	PKS_VALUE vTarget = pValues[0];
	PKS_VALUE vOf = pValues[1];
	int nIndex = -2;
	if (vTarget.pkv_type == PKS_VT_OBJECT_ARRAY) {
		nIndex = memory_indexOf(vTarget, vOf);
	} else if (vTarget.pkv_type == PKS_VT_STRING) {
		const char* pszString = memory_accessString(vTarget);
		const char* pszIndex = 0;
		if (vOf.pkv_type == PKS_VT_STRING) {
			const char* pszOther = memory_accessString(vOf);
			pszIndex = strstr(pszString, pszOther);
			nIndex = pszIndex ? (int)(pszIndex - pszString) : -1;
		} else if (vOf.pkv_type == PKS_VT_CHAR) {
			pszIndex = strchr(pszString, vOf.pkv_data.uchar);
			nIndex = pszIndex ? (int)(pszIndex - pszString) : -1;
		} else {
			nIndex = -2;
		}
	}
	if (nIndex == -2) {
		interpreter_raiseError("Unsupported argument type for IndexOf");
		return PKS_V_NIL;
	}
	return (PKS_VALUE) {.pkv_type = PKS_VT_NUMBER, .pkv_data.longValue = nIndex};
}

/*
 * Test a number of flags to check the type of a file.
 * -e - file exists?
 * -d - file is directory?
 * -s - file is a system file?
 * -r - file is readonly ?
 * -a - file is archive?
 */
PKS_VALUE macroc_fileTest(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectArgumentTypes(1, (const PKS_VALUE_TYPE[]) { PKS_VT_STRING }, nArgs, pValues, "FileTest")) {
		return PKS_V_NIL;
	}

	const char* pszFile = memory_accessString(*pValues);
	const char* pszMode = nArgs > 1 && pValues[1].pkv_type == PKS_VT_STRING ? memory_accessString(pValues[1]) : "-e";
	if (file_exists(pszFile) < 0) {
		return PKS_V_FALSE;
	}
	while (pszMode && *pszMode) {
		char c = *pszMode++;
		if (c == '-') {
			continue;
		}
		if (c == 'e') {
			continue;
		}
		int nMode = file_getFileMode(pszFile);
		if (c == 'd' && (nMode & _A_SUBDIR) == 0) {
			return PKS_V_FALSE;
		}
		if (c == 'r' && (nMode & _A_RDONLY) == 0) {
			return PKS_V_FALSE;
		}
		if (c == 's' && (nMode & _A_SYSTEM) == 0) {
			return PKS_V_FALSE;
		}
		if (c == 'h' && (nMode & _A_HIDDEN) == 0) {
			return PKS_V_FALSE;
		}
		if (c == 'a' && (nMode & _A_ARCH) == 0) {
			return PKS_V_FALSE;
		}
	}
	return PKS_V_TRUE;
}

/*
 * Lists all files in a directory given a matching pattern.
 */
ARRAY_LIST* macroc_fileListFiles(const char* pszDir, const char* pszPattern) {
	ARRAY_LIST* pResult = arraylist_create(17);
	if (pszDir) {
		char szBuf[EDMAXPATHLEN];
		if (!pszPattern) {
			pszPattern = "*.*";
		}
		string_concatPathAndFilename(szBuf, pszDir, pszPattern);
		struct _finddata_t dta;
		intptr_t handle;

		if ((handle = _findfirst(szBuf, &dta)) >= 0) {
			arraylist_add(pResult, _strdup(dta.name));
			while (_findnext(handle, &dta) >= 0) {
				arraylist_add(pResult, _strdup(dta.name));
			}
			_findclose(handle);
		}
	}
	return pResult;
}

/*
 * Returns an array with all window handles.
 */
PKS_VALUE edit_getAllEditors(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	PKS_VALUE tResult = memory_createObject(pContext, PKS_VT_OBJECT_ARRAY, 5, 0);
	WINFO* wp = ww_getCurrentEditorWindow();
	while (wp) {
		PKS_VALUE vWin = memory_createHandleObject(pContext, PKS_VT_EDITOR_HANDLE, wp);
		memory_addObject(pContext, &tResult, vWin);
		wp = wp->next;
	}
	return tResult;
}

PKS_VALUE edit_getCaretPosition(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	WINFO* wp = ww_getCurrentEditorWindow();
	if (nArgs >= 1 && pValues->pkv_type == PKS_VT_EDITOR_HANDLE) {
		wp = memory_handleForValue(*pValues);
	}
	PKS_VALUE vCaret = memory_createObject(pContext, PKS_VT_CARET, 3, 0);
	CARET* pCaret = &wp->caret;
	memory_fillCaret(vCaret, pCaret->ln, pCaret->offset, pCaret->col);
	return vCaret;
}

/*
 * Replace all lines in the specified range with a list of strings.
 */
PKS_VALUE edit_replaceLines(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	WINFO* wp = ww_getCurrentEditorWindow();
	int nFirst = 0;
	if (nArgs >= 1 && pValues->pkv_type == PKS_VT_EDITOR_HANDLE) {
		wp = memory_handleForValue(*pValues);
		nFirst = 1;
	}
	macroc_expectNumberOfArgs(2, nArgs-nFirst, "EditorReplaceLines");
	PKS_VALUE range = pValues[nFirst];
	PKS_VALUE lines = pValues[nFirst+1];
	long long bRet = 0;
	if (range.pkv_type == PKS_VT_RANGE && lines.pkv_type == PKS_VT_OBJECT_ARRAY) {
		size_t nSize = memory_size(lines);
		ARRAY_LIST* pStrings = arraylist_create(nSize);
		for (int i = 0; i < nSize; i++) {
			PKS_VALUE vElement = memory_getNestedObject(lines, i);
			if (vElement.pkv_type == PKS_VT_STRING) {
				arraylist_add(pStrings, (void*)memory_accessString(vElement));
			}
		}
		bRet = edit_replaceSelectedRange(wp, range.pkv_data.range.r_start, range.pkv_data.range.r_end, pStrings);
		arraylist_destroy(pStrings);
	} else {
		interpreter_raiseError("Expecting range and line array argument in EditorReplaceLines");
	}
	return (PKS_VALUE) { .pkv_type = PKS_VT_BOOLEAN, .pkv_data.booleanValue = (int)bRet};
}

/*
 * Returns a range of the lines currently selected in the editor passed as the 1st argument or
 * the current editor. If no lines are selected a range with a single line - the line containing
 * the caret is returned.
 */
PKS_VALUE edit_getSelectedLineRange(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	WINFO* wp = ww_getCurrentEditorWindow();
	if (nArgs == 1 && pValues->pkv_type == PKS_VT_EDITOR_HANDLE) {
		wp = memory_handleForValue(*pValues);
	}
	if (wp == NULL) {
		return PKS_V_NIL;
	}
	long nLow = wp->caret.ln;
	long nHigh = nLow;
	if (wp->blstart && wp->blend) {
		FTABLE* fp = wp->fp;
		nLow = ln_indexOfWP(wp, wp->blstart->m_linePointer);
		nHigh = ln_indexOfWP(wp, wp->blend->m_linePointer);
		if (nHigh > nLow && wp->blend->m_column == 0) {
			nHigh--;
		}
	}
	return (PKS_VALUE) { .pkv_type = PKS_VT_RANGE, .pkv_data.range.r_start = nLow, .pkv_data.range.r_end = nHigh };
}

/*
 * Returns the length of the specified line in number of characters.
 */
int edit_getLineLen(WINFO* wp, long nLine) {
	if (wp == NULL) {
		wp = ww_getCurrentEditorWindow();
	}
	LINE* lp;
	if (nLine < 0) {
		lp = wp->caret.linePointer;
	} else {
		lp = ln_gotoWP(wp, nLine);
	}
	return lp ? lp->len : -1;
}

/*
 * Position the caret to a given offset and line.
 */
int edit_setCaret(WINFO* wp, long nLine, long nOffset) {
	if (wp == NULL) {
		wp = ww_getCurrentEditorWindow();
	}
	if (nLine < 0) {
		nLine = wp->caret.ln;
	}
	if (nOffset < 0) {
		nOffset = wp->caret.offset;
	}
	caret_placeCursorAndSavePosition(wp, nLine, nOffset);
	return 1;
}

/*
 * Returns the string representing the contents of the specified line.
 */
char* edit_getLineText(WINFO* wp, long nLine) {
	if (wp == NULL) {
		wp = ww_getCurrentEditorWindow();
	}
	if (nLine < 0) {
		nLine = wp->caret.ln;
	}
	LINE* lp = ln_gotoWP(wp, nLine);
	if (!lp) {
		return 0;
	}
	memcpy(_linebuf, lp->lbuf, (size_t)lp->len + 1);
	_linebuf[lp->len] = 0;
	return _linebuf;
}

/*
 * In the passed text replace spaces with tabs according to the tab stop specification for the given editor.
 */
char* edit_replaceSpacesWithTabs(WINFO* wp, char* pszLine) {
	int t;
	int nLen = ft_compressSpacesToTabs(wp, _linebuf, LINEBUFSIZE, pszLine, strlen(pszLine), &t);
	_linebuf[nLen] = 0;
	return _linebuf;
}

/*
 * In the passed text replace all tabs with spaces according to the tab stop specification for the given editor.
 */
char* edit_replaceTabsWithSpaces(WINFO* wp, char* pszLine) {
	int t = 0;
	int nLen = ft_expandTabsWithSpaces(wp, _linebuf, LINEBUFSIZE, pszLine, strlen(pszLine), &t);
	_linebuf[nLen] = 0;
	return _linebuf;
}

/*--------------------------------------------------------------------------
 * macroc_substituteStringWith()
 * substitute in a string
 */
char* macroc_substituteStringWith(char* string, char* pattern, char* with, long nREFlags, int maxOccurence) {
	char	ebuf[ESIZE];
	char* src;
	char* send;
	int		newlen;
	unsigned char nlchar;
	char		replace[256];
	RE_MATCH	match;
	RE_PATTERN  rePattern;
	REPLACEMENT_PATTERN replacementPattern;

	_linebuf[0] = 0;
	replace[0] = 0;
	RE_PATTERN* pPattern;
	if (ft_getCurrentDocument()) {
		nlchar = ft_getCurrentDocument()->documentDescriptor->nl;
	}
	else {
		nlchar = '\n';
	}
	if (pattern &&
		string &&
		with &&
		(pPattern = find_regexCompile(&rePattern, ebuf, pattern, nREFlags)) &&
		regex_initializeReplaceByExpressionOptions(&(REPLACEMENT_OPTIONS) { with, nREFlags, nlchar, pPattern->nbrackets }, & replacementPattern)) {
		src = string;
		send = _linebuf;

		/* copy default string */
		while ((*send++ = *src++) != 0)
			;
		src = _linebuf;

		while (maxOccurence-- > 0) {
			if (!regex_match(pPattern, src, send, &match)) {
				break;
			}
			if (match.circf && match.loc1 != _linebuf) {
				break;
			}
			if ((newlen = regex_replaceSearchString(&replacementPattern, replace, sizeof replace, &match)) < 0) {
				break;
			}
			memmove(match.loc1 + newlen, match.loc2, (int)(send - match.loc2));
			send += (newlen - (match.loc2 - match.loc1));
			*send = 0;
			memcpy(match.loc1, replace, newlen);
			src = match.loc2;
		}
	}
	return _linebuf;
}

/*--------------------------------------------------------------------------
 * macroc_findPattern()
 * Find a pattern in a string and return the index in the string or -1 if not found.
 */
long long macroc_findPattern(const char* string, char* pattern, int nREFlags) {
	char		ebuf[ESIZE];
	RE_MATCH	match;
	RE_PATTERN  rePattern;
	RE_PATTERN* pPattern;

	if (!pattern ||
		!string ||
		!(pPattern = find_regexCompile(&rePattern, ebuf, pattern, nREFlags))) {
		interpreter_raiseError("Wrong parameters or failure to compile pattern %s", pattern ? pattern : "NO_PATTERN");
		return -1;
	} 
	if (!regex_match(pPattern, string, 0, &match)) {
		return -1;
	}
	return (long long)(match.loc1 - string);
}

static void json_encodePKSValue(TYPED_OBJECT_POINTER pointer, JSON_ENCODE_OPTION* pOption) {
	STRING_BUF* pOutput = pOption->jeo_outputBuffer;
	char szTemp[1024];
	PKS_VALUE v = memory_asValue(pointer);
	if (v.pkv_type == PKS_VT_STRING) {
		const char* pszString = memory_accessString(v);
		json_printString(szTemp, pszString, &szTemp[sizeof szTemp]);
		stringbuf_appendString(pOutput, szTemp);
	} else if (v.pkv_type == PKS_VT_NUMBER) {
		sprintf(szTemp, "%lld", v.pkv_data.longValue);
		stringbuf_appendString(pOutput, szTemp);
	} else if (v.pkv_type == PKS_VT_BOOLEAN) {
		stringbuf_appendString(pOutput, v.pkv_data.booleanValue ? "true" : "false");
	} else if (v.pkv_type == PKS_VT_FLOAT) {
		sprintf(szTemp, "%f", v.pkv_data.doubleValue);
		stringbuf_appendString(pOutput, szTemp);
	} else if (v.pkv_type == PKS_VT_NIL) {
		stringbuf_appendString(pOutput, "null");
	} else if (v.pkv_type == PKS_VT_MAP) {
		HASHMAP* map = memory_getMap(v);
		json_encodeMap(map, pOption);
	} else if (v.pkv_type == PKS_VT_OBJECT_ARRAY) {
		ARRAY_LIST* list = memory_getArrayList(v);
		json_encodeArrayList(list, pOption);
	}
}


static void json_printIndent(JSON_ENCODE_OPTION* pOption) {
	if (!pOption->jeo_prettyPrint) {
		return;
	}
	STRING_BUF* pOutput = pOption->jeo_outputBuffer;
	int nSpaces = pOption->jeo_indentLevel * pOption->jeo_indentSize;
	for (int i = 0; i < nSpaces; i++) {
		stringbuf_appendChar(pOutput, ' ');
	}
}

static int json_comparePKSValueKeys(const void* k1, const void* k2) {
	TYPED_OBJECT_POINTER p1 = *(TYPED_OBJECT_POINTER*)k1;
	TYPED_OBJECT_POINTER p2 = *(TYPED_OBJECT_POINTER*)k2;
	const char* pszK1 = memory_accessString(memory_asValue(p1));
	const char* pszK2 = memory_accessString(memory_asValue(p2));
	return strcmp(pszK1, pszK2);
}

static void json_encodeMap(HASHMAP* map, JSON_ENCODE_OPTION* pOption) {
	STRING_BUF* pOutput = pOption->jeo_outputBuffer;

	stringbuf_appendChar(pOutput, '{');
	if (pOption->jeo_prettyPrint) {
		stringbuf_appendChar(pOutput, '\n');
	}
	pOption->jeo_indentLevel++;
	int elementCount = pOption->jeo_elementCount;
	pOption->jeo_elementCount = hashmap_size(map);
	int (*compareFunction)(const void* k1, const void* k2) = 0;
	if (pOption->jeo_sortKeys) {
		compareFunction = json_comparePKSValueKeys;
	}
	hashmap_forEachEntryOrdered(map, compareFunction, json_encodeEntry, pOption);
	pOption->jeo_indentLevel--;
	pOption->jeo_elementCount = elementCount;
	json_printIndent(pOption);
	stringbuf_appendChar(pOutput, '}');
}

static int json_compareArrayElements(const void* p1, const void* p2) {
	TYPED_OBJECT_POINTER top1 = *(TYPED_OBJECT_POINTER*)p1;
	PKS_VALUE v1 = memory_asValue(top1);
	TYPED_OBJECT_POINTER top2 = *(TYPED_OBJECT_POINTER*)p2;
	PKS_VALUE v2 = memory_asValue(top2);
	if (v1.pkv_type == v2.pkv_type) {
		if (v1.pkv_type == PKS_VT_STRING) {
			return strcmp(memory_accessString(v1), memory_accessString(v2));
		}
		if (v1.pkv_type == PKS_VT_NUMBER) {
			long long r = v1.pkv_data.longValue - v2.pkv_data.longValue;
			if (r > 0) {
				return 1;
			}
			if (r < 0) {
				return -1;
			}
		}
		if (v1.pkv_type == PKS_VT_BOOLEAN) {
			return v1.pkv_data.booleanValue - v2.pkv_data.booleanValue;
		}
	}
	return 0;
}

static void json_encodeArrayList(ARRAY_LIST* list, JSON_ENCODE_OPTION* pOption) {
	STRING_BUF* pOutput = pOption->jeo_outputBuffer;

	stringbuf_appendChar(pOutput, '[');
	if (pOption->jeo_prettyPrint) {
		stringbuf_appendChar(pOutput, '\n');
	}
	pOption->jeo_indentLevel++;
	ARRAY_LIST* pCopy = 0;
	size_t size = arraylist_size(list);
	if (pOption->jeo_sortLists) {
		pCopy = arraylist_create(size);
		for (int i = 0; i < size; i++) {
			arraylist_add(pCopy, arraylist_get(list, i));
		}
		arraylist_sort(pCopy, json_compareArrayElements);
		list = pCopy;
	}
	ARRAY_ITERATOR iterator = arraylist_iterator(list);
	while (iterator.i_buffer < iterator.i_bufferEnd) {
		json_printIndent(pOption);
		TYPED_OBJECT_POINTER top = (TYPED_OBJECT_POINTER)*iterator.i_buffer++;
		json_encodePKSValue(top, pOption);
		if (--size > 0) {
			stringbuf_appendChar(pOutput, ',');
		}
		if (pOption->jeo_prettyPrint) {
			stringbuf_appendChar(pOutput, '\n');
		}
	}
	if (pCopy) {
		arraylist_destroy(pCopy);
	}
	pOption->jeo_indentLevel--;
	json_printIndent(pOption);
	stringbuf_appendChar(pOutput, ']');
}

static int json_encodeEntry(intptr_t k, intptr_t v, void* pParam) {
	TYPED_OBJECT_POINTER pKey = (TYPED_OBJECT_POINTER)k;
	TYPED_OBJECT_POINTER pValue = (TYPED_OBJECT_POINTER)v;
	JSON_ENCODE_OPTION* pOption = (JSON_ENCODE_OPTION*)pParam;
	STRING_BUF* pOutput = pOption->jeo_outputBuffer;
	json_printIndent(pOption);
	json_encodePKSValue(pKey, pOption);
	stringbuf_appendChar(pOutput, ':');
	stringbuf_appendChar(pOutput, ' ');
	json_encodePKSValue(pValue, pOption);
	pOption->jeo_elementCount--;
	if (pOption->jeo_elementCount > 0) {
		stringbuf_appendChar(pOutput, ',');
	}
	if (pOption->jeo_prettyPrint) {
		stringbuf_appendChar(pOutput, '\n');
	}
	return 1;
}

/*
 * Encode a PKS Map object into a JSON string. One must pass a PKS Map object as the first argument. The second argument is optional and can be used to
 * specify the indentation size for pretty printing.
 */
PKS_VALUE macroc_jsonEncode(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectArgumentTypes(1, (const PKS_VALUE_TYPE[]){ types_forName("MAP_OR_ARRAY") }, nArgs, pValues, "JsonEncode")) {
		return PKS_V_NIL;
	}
	PKS_VALUE vInput = pValues[0];
	JSON_ENCODE_OPTION option = {
		.jeo_prettyPrint = 1,
		.jeo_indentSize = 2,
		.jeo_indentLevel = 0,
		.jeo_sortKeys = 0,
		.jeo_outputBuffer = stringbuf_create(1024)
	};
	if (nArgs > 1) {
		PKS_TYPE_DESCRIPTOR *pd = types_getDescriptorForType(pValues[1].pkv_type);
		if (pd != 0 && pd->ptd_numberOfProperties >= 2) {
			PKS_VALUE vOptions = pValues[1];
			PKS_VALUE pPretty = memory_getNestedObject(vOptions, 0);
			PKS_VALUE pIndentSize = memory_getNestedObject(vOptions, 1);
			PKS_VALUE pSortKeys = memory_getNestedObject(vOptions, 2);
			PKS_VALUE pSortLists = memory_getNestedObject(vOptions, 3);
			if (pPretty.pkv_type == PKS_VT_BOOLEAN) {
				option.jeo_prettyPrint = pPretty.pkv_data.booleanValue;
			}
			if (pSortKeys.pkv_type == PKS_VT_BOOLEAN) {
				option.jeo_sortKeys = pSortKeys.pkv_data.booleanValue;
			}
			if (pSortLists.pkv_type == PKS_VT_BOOLEAN) {
				option.jeo_sortLists = pSortLists.pkv_data.booleanValue;
			}
			if (pIndentSize.pkv_type == PKS_VT_NUMBER) {
				option.jeo_indentSize = pIndentSize.pkv_data.intValue;
			}
		}
	}
	if (vInput.pkv_type == PKS_VT_MAP) {
		json_encodeMap(memory_getMap(vInput), &option);
	} else if (vInput.pkv_type == PKS_VT_OBJECT_ARRAY) {
		json_encodeArrayList(memory_getArrayList(vInput), &option);
	}
	char* pszResult = stringbuf_getString(option.jeo_outputBuffer);
	PKS_VALUE pResult = memory_createObject(pContext, PKS_VT_STRING, 0, pszResult);
	stringbuf_destroy(option.jeo_outputBuffer);
	return pResult;
}

static void macroc_assignJsonObject(void* pParentObject, char* pszKey, void* pValue, JSON_VALUE_TYPE nParentObjectType, JSON_VALUE_TYPE nValueType, void* pContext) {
	PKS_VALUE vParent = *(PKS_VALUE*)pParentObject;
	PKS_VALUE nValue;
	if (nValueType == jvt_string) {
		nValue = memory_createObject((EXECUTION_CONTEXT*)pContext, PKS_VT_STRING, 10, pValue);
	}
	else if (nValueType == jvt_primitive) {
		if (strcmp("true", pValue) == 0) {
			nValue = PKS_V_TRUE;
		}
		else if (strcmp("false", pValue) == 0) {
			nValue = PKS_V_TRUE;
		}
		else if (strcmp("null", pValue) == 0) {
			nValue = PKS_V_NIL;
		}
		else {
			if (strstr(pValue, ".") != 0) {
				double d;
				if (!sscanf(pValue, "%lf", &d)) {
					d = 0;
				}
				nValue = (PKS_VALUE){
					.pkv_type = PKS_VT_FLOAT,
					.pkv_data.doubleValue = d
				};
			}
			else {
				nValue = (PKS_VALUE){
					.pkv_type = PKS_VT_NUMBER,
					.pkv_data.longValue = string_convertToLong(pValue)
				};
			}
		}
	}
	else {
		nValue = *(PKS_VALUE*)pValue;
	}
	if (nParentObjectType == jvt_object) {
		memory_atPutObject(vParent, memory_createObject((EXECUTION_CONTEXT*)pContext, PKS_VT_STRING, 10, pszKey), 
			nValue);
	} else if (nParentObjectType == jvt_array) {
		memory_addObject(pContext, &vParent, nValue);
	}
}

static void macroc_startJsonObject(JSON_VALUE_TYPE nType, void* pResult, void* pContext) {
	*(PKS_VALUE*)pResult = memory_createObject((EXECUTION_CONTEXT *)pContext, nType == jvt_array ? PKS_VT_OBJECT_ARRAY : PKS_VT_MAP, 17, 0);
}

/*
 * Decode a PKS String object and return either an ArrayList or a Map with PKS MacroC values.
 */
PKS_VALUE macroc_jsonDecode(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	if (!macroc_expectArgumentTypes(1, (const PKS_VALUE_TYPE[]) { PKS_VT_STRING }, nArgs, pValues, "JsonDecode")) {
		return PKS_V_NIL;
	}
	PKS_VALUE vInput = pValues[0];
	const char* pszString = memory_accessString(vInput);
	if (pszString == 0) {
		return PKS_V_NIL;
	}
	PKS_VALUE vResult = PKS_V_NIL;
	json_parseStringWithCallback(pszString, macroc_startJsonObject, macroc_assignJsonObject, pContext, &vResult);
	return vResult;
}

/*
 * Returns the text for a given range from an editor. The text returned must be freed
 * by the caller.
 */
static char* macro_getTextForRangeInternal(WINFO* wp, RANGE_TYPE range) {
	PASTE  pbuf;
	MARK mstart = {
		.m_column = 0
	};
	MARK mend;
	if (range == RNG_BLOCK || range == RNG_BLOCK_LINES) {
		if (!ww_hasSelection(wp)) {
			return 0;
		}
		mstart = *wp->blstart;
		mend = *wp->blend;
		if (range == RNG_BLOCK_LINES && mend.m_column == 0) {
			mend.m_linePointer = mend.m_linePointer->prev;
			mend.m_column = mend.m_linePointer->len;
		}
	}
	else if (range == RNG_LINE) {
		LINE* lp = wp->caret.linePointer;
		mstart.m_linePointer = lp;
		mstart.m_line = mend.m_line = wp->caret.ln;
		mend.m_linePointer = lp;
		mend.m_column = lp->len;
	} else if (range == RNG_BLOCK_LINES) {
	} else if (range == RNG_GLOBAL) {
		FTABLE* fp = FTPOI(wp);
		mstart.m_linePointer = fp->firstl;
		mstart.m_line = 0;
		LINE* lpLast = fp->lastl->prev;
		mend.m_linePointer = lpLast;
		mend.m_line = fp->nlines-1;
		mend.m_column = lpLast->len;
	} else {
		return 0;
	}
	int ret = bl_cutOrCopyBlock(wp, &mstart, &mend, 0, &pbuf);
	if (ret) {
		PASTE* pp = bl_addrbyid(0, 0, PLT_CLIPBOARD);
		return bl_convertPasteBufferToText(0, 0, pp);
	}
	return 0;
}

/*
 * Returns the current editor from the argument list of a P-convention callable macroc function.
 */
static WINFO* macroc_getEditorParameter(PKS_VALUE* pValues, int nArgs, int*pFirstArg) {
	WINFO* wp = ww_getCurrentEditorWindow();
	*pFirstArg = 0;
	if (nArgs > 0 && pValues->pkv_type == PKS_VT_EDITOR_HANDLE) {
		wp = memory_handleForValue(*pValues);
		*pFirstArg = 1;
	}
	return wp;
}

/*--------------------------------------------------------------------------
 * macro_getTextForRange()
 * PKS Edit macro commad which gets the selected text and makes it available
 * to the macro interpreter. Currently restricted to the size of the _linebuf.
 * If no selection exists null is returned.
 */
PKS_VALUE macro_getTextForRange(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	int nArg = 0;
	WINFO* wp = macroc_getEditorParameter(pValues, nArgs, &nArg);
	if (wp == 0) {
		return PKS_V_NIL;
	}
	RANGE_TYPE range = RNG_BLOCK;
	if (nArgs > nArg) {
		range = pValues[nArg].pkv_data.longValue;
	}
	char* pszString = macro_getTextForRangeInternal(wp, range);
	if (pszString == 0) {
		return PKS_V_NIL;
	}
	PKS_VALUE nRet = memory_createObject(pContext, PKS_VT_STRING, 0, pszString);
	free(pszString);
	return nRet;
}

/*
 * Simple URL encoding mechanism to encode searched text as URL parameter.
 */
static void xref_urlEncode(char* pszDest, char* pszSource) {
	unsigned char c;

	while ((c = *pszSource++) != 0) {
		if (c == ' ' || c == '\t') {
			*pszDest++ = '+';
		}
		else if (c == '+') {
			*pszDest++ = '%';
			*pszDest++ = '2';
			*pszDest++ = 'B';
		}
		else if (c == '%') {
			*pszDest++ = '%';
			*pszDest++ = '2';
			*pszDest++ = '5';
		}
		else if (c > 128) {
			*pszDest++ = '%';
			sprintf(pszDest, "%02x", (int)c);
			pszDest += 2;
		}
		else {
			*pszDest++ = c;
		}
	}
	*pszDest = 0;
}

/*
 * Return the identifier under the caret.
 */
PKS_VALUE macroc_getSelectedIdentifier(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	char buffer[512];
	int nArg = 0;
	WINFO* wp = macroc_getEditorParameter(pValues, nArgs, &nArg);
	if (wp == 0) {
		return PKS_V_NIL;
	}
	xref_getSelectedIdentifier(wp, buffer, sizeof buffer, NULL);
	if (!*buffer) {
		return PKS_V_NIL;
	}
	return memory_createObject(pContext, PKS_VT_STRING, 0, buffer);
}

/*
 * Perform a google / bing / duckduck go / ... search for the current word or selection.
 */
long long macroc_findOnInternet(WINFO* wp, const char* pszEngine) {
	char buf[128];
	char command[512];

	if (wp == 0) {
		return 0;
	}
	xref_getSelectedIdentifier(wp, buf, sizeof buf, NULL);
	if (!*buf) {
		return 0;
	}
	char* pszCommand = config_getInternetSearchCommand(pszEngine);
	char* pszParam = strstr(pszCommand, "$1");
	if (pszParam == NULL) {
		error_showMessage("Configured internet search command has no placeholder $1.");
		return 0;
	}
	if (strlen(pszCommand) + strlen(buf) > sizeof(command)) {
		error_showMessage("Configured internet search command to long.");
		return 0;
	}
	int nOffs = (int)(pszParam - pszCommand);
	strncpy(command, pszCommand, nOffs);
	command[nOffs] = 0;
	xref_urlEncode(command + nOffs, buf);
	strcat(command, pszParam + 2);
	return xref_shellExecute(command);
}

/*
 * Return the current options selected for editing the passed editor.
 */
PKS_VALUE macroc_editorGetConfiguration(EXECUTION_CONTEXT* pContext, PKS_VALUE* pValues, int nArgs) {
	int nArg;
	WINFO* wp = macroc_getEditorParameter(pValues, nArgs, &nArg);
	if (wp == NULL) {
		return PKS_V_NIL;
	}
	PKS_VALUE_TYPE type = types_forName("EDIT_CONFIGURATION");
	if (type == PKS_VT_NIL) {
		interpreter_raiseError("Cannot find type definition of type EDIT_CONFIGURATION.");
		return PKS_V_NIL;
	}
	PKS_VALUE options = memory_createObject(pContext, type, types_getObjectSize(type), 0);
	memory_setStructMember(options, "eo_workingMode", (PKS_VALUE) {
		.pkv_type = types_forName("WORKING_MODE_FLAG"),
		.pkv_data.longValue = wp->workmode
	});
	memory_setStructMember(options, "eo_displayFlags", (PKS_VALUE) {
		.pkv_type = types_forName("DISPLAY_WINDOW_FLAGS"),
		.pkv_data.longValue = wp->dispmode
	});
	FTABLE* fp = FTPOI(wp);
	EDIT_CONFIGURATION* ep = fp->documentDescriptor;
	memory_setStructMember(options, "eo_tabSize", (PKS_VALUE) {
		.pkv_type = PKS_VT_NUMBER,
		.pkv_data.longValue = ep->tabsize
	});
	if (ep->grammar != 0) {
		const char* pGrammar = grammar_name(ep->grammar);
		memory_setStructMember(options, "eo_grammarName", memory_createObject(pContext, PKS_VT_STRING, 0, pGrammar));
	}
	return options;
}

/*
 * Can be used to test, whether the named editor has a selection.
 */
long long macroc_editorHasSelection(WINFO* wp) {
	return wp != 0 && ww_hasSelection(wp);
}

