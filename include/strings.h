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

/* strings_table_init 0x1d95b0 fills these tables (and the ones above, journal.h, screen.h and others name by their
 * starts) with string pointers: strings_res plus a fixed offset per entry. Each is an array of char * (verified from
 * the stores); the sizes are open. goal_texts_slotN: the goal text table in slot N of goal_text_tables (0x30fbf8;
 * verified: the slots hold these addresses). The string_table_ ones are used by string_lookup (inferred), meaning open. */
extern char *goal_texts_slot2[] AT(0x3bcbf0);
extern char *goal_texts_slot3[] AT(0x3bcc08);
extern char *goal_texts_slot4[] AT(0x3bcc38);
extern char *goal_texts_slot5[] AT(0x3bcc68);
extern char *goal_texts_slot6[] AT(0x3bcca8);
extern char *goal_texts_slot7[] AT(0x3bccc0);
extern char *goal_texts_slot8[] AT(0x3bcce0);
extern char *goal_texts_slot9[] AT(0x3bcd30);
extern char *string_table_3bd688[] AT(0x3bd688);
extern char *string_table_3bdab8[] AT(0x3bdab8);
extern char *string_table_3bdaf8[] AT(0x3bdaf8);
extern char *string_table_3bdb10[] AT(0x3bdb10);
extern char *string_table_3bdb28[] AT(0x3bdb28);
extern char *string_table_3bdb50[] AT(0x3bdb50);
void strings_table_init(void);                    /* 0x1d95b0 */

void strings_chapter_offsets(void);               /* 0x1de408 */
void strings_load(void);                          /* 0x1de4f0 (tail-calls strings_chapter_offsets) */
void strings_level_table_clear(void);             /* 0x1df3e0: memsets the smoke streak slots (smoke_streak.h) to 0 */

/* The level's text records (strings_free_level 0x1de620 frees them from the last of level_text_count down): 52 bytes
 * each at 0x3bdc50 (size verified from the stride; count at 0x410780, which decal_draw also reads: role open). */
typedef struct LevelTextRecord {
    char unknown_00[0x1c];       /* +0x00 open */
    void *buffer;                /* +0x1c a tracked allocation; freed and cleared by strings_free_level (verified) */
    char unknown_20[0x14];       /* +0x20 open */
} LevelTextRecord;               /* 0x34 bytes */
extern LevelTextRecord level_text_records[] AT(0x3bdc50);
extern char *strings_file_buffer AT(0x410774);    /* strings_load's buffer for the string file (31259 bytes, layer 2, 64-aligned): the same block as strings_res (verified) */
#endif
