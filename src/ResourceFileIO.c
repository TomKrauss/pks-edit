/*
 * ResourceFileIO.c
 *
 * Project: PKS Edit/Resource Compiler for Windows
 *
 * purpose: get and put resources to resource file
 *
 * 										created: 
 * 										last modified:
 *										author: Tom
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#include <windows.h>
#include "alloc.h"
#include <edtypes.h>
#include <stdio.h>
#include <tos.h>
#include "arraylist.h"
#include "pksmacro.h"
#include "pksmacrocvm.h"
#include "linkedlist.h"
#include "documentmodel.h"
#include "resource.h"
#include "edierror.h"
#include "stringutil.h"

extern MACRO 	*macro_getByIndex(int idx);

extern char	*_selectedMacro;

typedef struct tagMACRODATA  {
	char			cmdbyte;
	unsigned char	namelen;			// including 0byte
	unsigned char   namespaceIdx;		// The index of the associated namespace
	unsigned char	numberOfLocalVars;	// The number of local variables.
	unsigned char	returnType;			// Return type of a macro.
	unsigned short	commentlen;			// including 0byte
	int				macroScope;			// The scope of the macro.
	int				actionFlags;	// Logical condition on when the macro is enabled.
	int				bytecodeLength;
	unsigned char   name[2];
} MACRODATA;

/*------------------------------------------------------------
 * rsc_rdmacros()
 */
char *rsc_rdmacros(char *name, unsigned char *p, unsigned char *pend)
{
	int  		len;
	MACRODATA *pMacroData;
	unsigned char* pBufferStart;
	unsigned char* pComment;

	do {
		pMacroData = (MACRODATA*) p;
		pComment = &pMacroData->name[0] + pMacroData->namelen;
		pBufferStart  = pComment+ pMacroData->commentlen;
		len = pMacroData->bytecodeLength;
		p = &pBufferStart[len];
		if (p > pend)
			break;
		MACRO_PARAM param = {
			.mp_name = pMacroData->name,
			.mp_comment = pComment,
			.mp_buffer = pBufferStart,
			.mp_bytecodeLength = len,
			.mp_numberOfLocalVariables = pMacroData->numberOfLocalVars,
			.mp_scope = pMacroData->macroScope,
			.mp_actionFlags = pMacroData->actionFlags,
			.mp_returnType = pMacroData->returnType,
			.mp_namespaceIdx = pMacroData->namespaceIdx
		};
		if (pMacroData->cmdbyte == CMD_MACRO) {
			if (macro_insertNewMacro(&param) < 0) {
				return 0;
			}
		} else if (pMacroData->cmdbyte == CMD_NAMESPACE) {
			if (macro_defineNamespace(&param) < 0) {
				return 0;
			}
		}
	} while(p < pend);

	return (unsigned char *)pMacroData;
}

/*------------------------------------------------------------
 * rsc_wrmacros()
 * Write out the given macros to an offset, given the buffer of the macro byte
 * codes and the corresponding size and an optional name of a macro if only a single
 * macro should be saved.
 */
long rsc_wrmacros(int fd,long offset, void* pMacroName)
{
	size_t 		offs,i;
	size_t		total;
	size_t		maxbytes;
	char* buf;
	MACRO  	*mp;
	MACRODATA *pMacroData;
	unsigned char *datap,*comment;
	ARRAY_LIST* pMacrosAndNamespaces;

	offs = 0;
	total = 0;
	maxbytes = 128000;
	buf = calloc(1, maxbytes);
	if (buf == NULL) {
		return -1;
	}
	pMacrosAndNamespaces = macro_getNamespacesAndMacros();
	size_t nMax = (size_t) arraylist_size(pMacrosAndNamespaces);

	for (i = 0; i < nMax; i++) {
		mp = arraylist_get(pMacrosAndNamespaces, (int)i);
		if (pMacroName == 0 || strcmp(pMacroName, MAC_NAME(mp)) == 0) {
			size_t nCommentlen = mp->mc_comment ? (size_t)strlen(mp->mc_comment) + 1 : 0;
			if (nCommentlen > 65535) {
				total = -1;
				goto done;
			}
			size_t nMacroSize = sizeof(MACRODATA) + mp->mc_bytecodeLength + nCommentlen;
			size_t nNewOffs = offs + nMacroSize;
			if (nNewOffs >= maxbytes) {
				total += offs;
				size_t nFlush = offs;
				offs = 0;
				if (nFlush == 0 || nMacroSize >= maxbytes || ft_flushBuffer((int)fd, buf, (int)nFlush, (int)offs) < 1) {
					total = -1;
					goto done;
				}
			}
			pMacroData = (MACRODATA *) &buf[offs];
			pMacroData->cmdbyte = mp->mc_isNamespace ? CMD_NAMESPACE : CMD_MACRO;
			pMacroData->namelen = (unsigned char)strlen(MAC_NAME(mp))+1;
			pMacroData->commentlen = (unsigned short) nCommentlen;
			pMacroData->namespaceIdx = mp->mc_namespaceIdx;
			pMacroData->returnType = mp->mc_returnType;
			pMacroData->macroScope = mp->mc_scope;
			pMacroData->actionFlags = mp->mc_actionFlags;
			pMacroData->numberOfLocalVars = mp->mc_numberOfLocalVars;
			strcpy(pMacroData->name, mp->mc_name);
			comment = &pMacroData->name[pMacroData->namelen];
			if (mp->mc_comment) {
				strcpy(comment, mp->mc_comment);
			}
			datap = comment+pMacroData->commentlen;
			pMacroData->bytecodeLength = mp->mc_bytecodeLength;
			memmove(datap, mp->mc_bytecodes, mp->mc_bytecodeLength);
			offs += (mp->mc_bytecodeLength + (size_t)(datap-(unsigned char *)pMacroData));
		}
	}
	total += offs;
	if (ft_flushBuffer(fd, buf, (int)offs, 0) < 1) {
		total = -1;
	}
done: 
	free(buf);
	arraylist_destroy(pMacrosAndNamespaces);
	return (long)total;
}

/*--------------------------------------------------------------------------
 * rsc_loadheader()
 */
int rsc_loadheader(int fd, RSCHEADER *hp)
{
	Fseek(0L,fd,SEEK_SET);

	if (Fread(fd,sizeof *hp,hp) != sizeof *hp) {
		return -1;
	}

	if (hp->rs_version != RS_VERSION || 
	    hp->rs_nentities > MAX_ENTITIES) {
		return -2;
	}
	return 1;
}

/*--------------------------------------------------------------------------
 * rsc_finditem()
 */
int rsc_finditem(int startitem, char *itemtyp, char *itemname, RSCHEADER *hp)
{
	int 		i;
	ENTITY	*ep;

	for (i = startitem; ; i++) {
		if (i >= (int)hp->rs_nentities) {
			return -1;
		}
		ep = &hp->rs_ent[i];
		if (strcmp(itemtyp,ep->en_typ) == 0 &&
		    (itemname == 0 || strcmp(ep->en_name,itemname) == 0)) {
			return i;
		}
	}
}

/*--------------------------------------------------------------------------
 * rsc_seektoitem()
 */
int rsc_seektoitem(int fd, int startitem, char *itemtyp, char *itemname, RSCHEADER *hp)
{
	int  i;

	if ((i = rsc_finditem(startitem,itemtyp,itemname,hp)) >= 0) {
		Fseek(hp->rs_ent[i].en_offset,fd,SEEK_SET);
		return i;
	}
	return -3;
}

/*--------------------------------------------------------------------------
 * rsc_find()
 */
int rsc_find(int fd, char *itemtyp, char *itemname, RSCHEADER *hp)
{
	int	i;

	if ((i = rsc_loadheader(fd,hp)) < 0)
		return i;

	return rsc_seektoitem(fd, 0, itemtyp, itemname, hp);
}

/*--------------------------------------------------------------------------
 * rsc_put()
 */
int rsc_put(int fd, char *itemtyp, char *itemname, int replace, 
		  long (*wrfunc)(int ,long ,void* pParam), void* pParam)
{
	long 		size;
	long		offset = 0;
	int  		nItem = 0;
	int			ret = 1;
	RSCHEADER	h;
	ENTITY *	ep;

	if ((nItem = rsc_find(fd, itemtyp, itemname, &h)) < 0) {
		nItem = h.rs_nentities++;
		offset = Fseek(0L,fd,SEEK_END);
	} else if (!replace) {
		return 0;
	} else {
		/* not really a replace ............... */
	}

	if (offset < 0 || (size = (*wrfunc)(fd, offset, pParam)) < 0) {
		return 0;
	}

	ep = &h.rs_ent[nItem];
	strcpy(ep->en_typ,itemtyp);
	if (itemname)
		strcpy(ep->en_name,itemname);
	else
		ep->en_name[0] = 0;
	ep->en_offset = (unsigned short) offset;
	ep->en_size = (unsigned short) size;
	h.rs_size += size;

	Fseek(0L,fd,SEEK_SET);

	if (Fwrite(fd,sizeof h,&h) < 0) {
		ret = 0;
	}

	return ret;
}

/*--------------------------------------------------------------------------
 * rsc_create()
 */
int rsc_create(char *fname, int trunc)
{
	int		fd;
	RSCHEADER	h;

	if (!trunc) {
		if ((fd = Fopen(fname,OF_READWRITE)) > 0)
			return fd;
	}
	if ((fd = Fcreate(fname,0)) < 0)
		return fd;

	memset(&h,0,sizeof h);

	h.rs_version = RS_VERSION;
	h.rs_nentities = 0;
	h.rs_size = h.rs_hdrsize = sizeof h;
	if (Fwrite(fd,sizeof h,&h) < 0) {
		Fclose(fd);
		return -1;
	}
	return fd;
}

/*--------------------------------------------------------------------------
 * rsc_open()
 */
RSCFILE *rsc_open(char *fn, int mode) {
	int 		fd;
	RSCHEADER	hdr;
	RSCFILE	*rp;

	if (mode != RSC_O_READ)
		return 0;
	if ((fd = Fopen(fn,0)) == HFILE_ERROR) {
		err_openFailed(fn);
		return 0;
	}

	if (rsc_loadheader(fd, &hdr) < 0) {
		Fclose(fd);
		return 0;
	}

	if ((rp = (RSCFILE *)malloc(sizeof *rp)) == 0 ||
	    (rp->rf_hdr = (RSCHEADER *)malloc(sizeof *rp->rf_hdr)) == 0) {
		if (rp != 0) {
			free(rp);
		}
		Fclose(fd);
		return 0;
	}
	memmove(rp->rf_hdr,&hdr,sizeof hdr);
	rp->rf_mode = mode;
	rp->rf_fd = fd;

	return rp;
}

/*--------------------------------------------------------------------------
 * rsc_close()
 */
int rsc_close(RSCFILE *rp)
{
	int ret = Fclose(rp->rf_fd);

	free(rp->rf_hdr);
	free(rp);
	return ret;
}

/*--------------------------------------------------------------------------
 * rsc_load()
 * load a resource with indicated type
 * if an item type may have several sub_items(itemname), setting
 * itemname to (char*)0 indicates: enumerate loading for all
 * subtypes
 */
int rsc_load(RSCFILE *rp, char *itemtyp, char *itemname, char *(*cnvfunc)())
{
	char	*p;
	ENTITY	*ep;
	int		nItem;
	int		ret = 0;

	nItem = 0;

	while((nItem = rsc_seektoitem(rp->rf_fd, nItem, itemtyp, itemname, rp->rf_hdr)) >= 0) {
		ep = &rp->rf_hdr->rs_ent[nItem];
		if ((p = malloc(ep->en_size)) == 0) {
			return 0;
		}

		if (Fread(rp->rf_fd,ep->en_size,p) == ep->en_size) {
			ret = (*cnvfunc)(ep->en_name,p,p+ep->en_size) ? 1 : 0;
		} else {
			ret = 0;
		}

		free(p);
		if (!ret || itemname)
			break;

		nItem++;
	}

	return ret;
}

