/*
 * pkslocale.h
 *
 * Project: PKS Edit for Windows
 *
 * purpose: support for multiple languages in PKS Edit.
 *
 * 										created:
 * 										last modified:
 *										author: Tom
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#ifndef	_PKSLOCALE_H

typedef enum {
	lc_default = 0,
	lc_de = 1,
	lc_en = 2,
	lc_fr = 3
} PKSLOCALE;

/*
 * Last defined locale in the above enum + 1
 */
#define SUPPORTED_LANGUAGES_COUNT 4

#endif
