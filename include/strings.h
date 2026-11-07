/* strings.h: the per-chapter offsets string_lookup 0x1de578 adds to an
 * item-name index (ids from 0x88 up). Each is a word, named by the lowest id
 * it applies to; what writes them is unknown (open). Addresses verified. */
#ifndef STRINGS_H
#define STRINGS_H
#include "rlh.h"

extern int string_offset_from_88 AT(0x4112c8);    /* ids 0x88 to 0xd5 */
extern int string_offset_from_d6 AT(0x4112cc);    /* ids 0xd6 to 0xfd */
extern int string_offset_from_fe AT(0x4112d4);    /* ids 0xfe to 0x104 */
extern int string_offset_from_105 AT(0x4112d8);   /* ids 0x105 to 0x109 */
extern int string_offset_from_10a AT(0x4112dc);   /* ids 0x10a to 0x11e */
extern int string_offset_from_11f AT(0x4112e0);   /* ids 0x11f to 0x134 */
extern int string_offset_from_135 AT(0x4112e4);   /* ids 0x135 up */
char *string_lookup(void *table, int id);          /* 0x1de578 */

#endif
