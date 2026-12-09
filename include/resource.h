/*
 * resource.h
 *
 * Project: PKS Edit for Windows
 *
 * purpose: definition of macro file structure
 *
 * 										created: 
 * 										last modified:
 *										author: Tom
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

# ifndef RESOURCE_H

#define	MAX_ENTITIES			16
#define	RS_VERSION				0x00000902L
#define RSC_NAMELEN				10

typedef struct tagRSCTABLE  {
	struct		tagRSCTABLE *rt_next;
	char		rt_name[RSC_NAMELEN];
	int			rt_size;
	void		*rt_data;
	void 	*rt_end;
} RSCTABLE;

typedef struct tagENTITY {
	char		en_typ[RSC_NAMELEN];	/* type name: currently always MACROS, ... */
	char		en_name[RSC_NAMELEN];	/* currently unused */
	size_t		en_offset;				/* offset of the data in the resource file */ 
	size_t		en_size;				/* size of the data in the resource file */
} ENTITY;

/*------------------------------------------------------------
 * The resource file header structure. PKS Edit resource files support the storage of multiple resource types in a single file. 
 * Each resource type is identified by a 10 character type name. Each resource type may have multiple named entities, 
 * each identified by a 10 character name. Currently, the only resource type supported is "MACROS" which contains all 
 * macro definitions and their associated byte codes.
 */ 
typedef struct tagRSCHEADER {
	long 		rs_version;
	size_t		rs_size;
	unsigned	rs_hdrsize;
	unsigned	rs_nentities;
	ENTITY	rs_ent[MAX_ENTITIES];
} RSCHEADER;

#define	RSC_O_READ		0
#define	RSC_O_CREAT		1
#define	RSC_O_UPDATE		2

typedef struct tagRSCFILE {
	int		rf_fd;
	int		rf_mode;
	RSCHEADER	*rf_hdr;
} RSCFILE;

extern RSCFILE*	rsc_open(char *fn, int mode);
extern int 		rsc_close(RSCFILE *rp);
extern int 		rsc_load(RSCFILE *rp, char *itemtyp, char *(*cnvfunc)());
extern int		rsc_create(char* fname, int trunc);

/*------------------------------------------------------------
 * rsc_wrmacros()
 * Write out the given macros to an offset, given the buffer of the macro byte
 * codes and the corresponding size and an optional name of a macro if only a single
 * macro should be saved.
 */
extern long rsc_wrmacros(int fd, long offset, void* pMacroName);

extern int rsc_put(int fd, char* itemtyp, int replace,
	long (*wrfunc)(int, long, void* pParam), void* pParam);

/*--------------------------------------------------------------------------
 * ft_flushBuffer()
 * Flush a resource file buffer writing out the number of specified bytes and
 * moving the ramainder of the unflushed data to the beginning of the buffer.
 * Return -2, if the disk is full, 1 upon success and 0 for other failures.
 */
extern int ft_flushBuffer(int fd, char* buffer, int size, int rest);

#define	RESOURCE_H
# endif


