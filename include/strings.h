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

/* The game's text tables. strings_table_init 0x1d95b0, the start-up code of the file that defines them, fills each entry
 * with strings_res + a fixed offset; it runs while strings_res is still 0, so an entry holds the text's plain offset in
 * strings.res, which string_lookup adds to strings_res once the file is loaded (verified from both functions' words).
 * More of them in journal.h, screen.h, automap.h, container.h, ui_draw.h, player.h and script_actions.h. goal_texts_slotN:
 * the goal text table in slot N of goal_text_tables (0x30fbf8; verified: the slots hold these addresses). The other names
 * say what the texts at those offsets are (verified by reading them in strings.res; what draws them is open where no src
 * file names the table). */
extern char *goal_texts_slot2[] AT(0x3bcbf0);
extern char *goal_texts_slot3[] AT(0x3bcc08);
extern char *goal_texts_slot4[] AT(0x3bcc38);
extern char *goal_texts_slot5[] AT(0x3bcc68);
extern char *goal_texts_slot6[] AT(0x3bcca8);
extern char *goal_texts_slot7[] AT(0x3bccc0);
extern char *goal_texts_slot8[] AT(0x3bcce0);
extern char *goal_texts_slot9[] AT(0x3bcd30);
extern char *item_descriptions[] AT(0x3bd688);        /* by item type - 109 (inv_info_draw, verified) */
extern char *system_texts[] AT(0x3bd9c8);             /* "You Received:", the save and load screens' lines, "Checkpoint Reached" */
extern char *audio_setting_names[] AT(0x3bda88);      /* stereo, mono, surround, volume */
extern char *button_prompt_texts[] AT(0x3bda98);      /* yes, no, retry, cancel, continue, more, each with its button */
extern char *inventory_texts[] AT(0x3bdab8);          /* the inventory's headings and button lines */
extern char *cct_option_names[] AT(0x3bdaf8);         /* ventilation, elevator, robot, security field, exit (a CCT's choices: inferred) */
extern char *inventory_tab_names[] AT(0x3bdb10);      /* automap, inventory, journal, between two button pictures */
extern char *item_combine_texts[] AT(0x3bdb28);
extern char *journal_texts[] AT(0x3bdb50);            /* the journal's headings and button lines */
extern char *automap_texts[] AT(0x3bdb70);            /* "Location unknown." and the automap's button lines */
extern char *controller_card_texts[] AT(0x3bdb80);    /* the controller and memory card messages */
extern char *main_menu_texts[] AT(0x3bdc10);          /* new game, load game, options, and the menu's button lines */
void strings_table_init(void);                    /* 0x1d95b0: the compiler's own function (STATIC_INIT, rlh.h) */

void strings_chapter_offsets(void);               /* 0x1de408 */
void strings_load(void);                          /* 0x1de4f0 (tail-calls strings_chapter_offsets) */
void strings_level_table_clear(void);             /* 0x1df3e0: memsets the smoke streak slots (smoke_streak.h) to 0 */

/* The level's text records (strings_free_level 0x1de620 frees them from the last of level_text_count down): 52 bytes
 * each at 0x3bdc50 (size verified from the stride; count at 0x410780, which decal_draw also reads: role open). */
typedef struct LevelTextRecord {
    int draw_flag_0;             /* +0x00 decal_draw draws the record only when this and draw_flag_4 are nonzero (verified; roles open) */
    int draw_flag_4;             /* +0x04 see draw_flag_0 (verified) */
    signed char alpha_1;         /* +0x08 pushed to the GS ALPHA_1 register before the record's lines (verified; the second push of overlay_alpha_1 follows at once) */
    char unknown_09[3];          /* +0x09 open: no src file reads or writes it */
    int vertex_count;            /* +0x0c how many vertices buffer holds (verified: decal_draw's rw_im3d_transform count) */
    int index_count;             /* +0x10 how many indices indices holds (verified: decal_draw's rw_im3d_render_lines count) */
    void **raster_slot;          /* +0x14 points at the raster decal_draw binds (verified) */
    void *image;                 /* +0x18 the image decal_draw uploads to the texture cache when the raster asks for it (verified; format open) */
    void *buffer;                /* +0x1c a tracked allocation (the Im3DVertex array decal_draw draws); freed and cleared by strings_free_level (verified) */
    short *indices;              /* +0x20 the line indices (verified: decal_draw passes it to rw_im3d_render_lines) */
    RwV3d sphere_centre;         /* +0x24 the sphere decal_draw culls the record by (verified: passed to RwCameraFrustumTestSphere as a RwSphere) */
    float sphere_radius;         /* +0x30 its radius (verified) */
} LevelTextRecord;               /* 0x34 bytes */
extern LevelTextRecord level_text_records[] AT(0x3bdc50);
extern char *strings_file_buffer AT(0x410774);    /* strings_load's buffer for the string file (31259 bytes, layer 2, 64-aligned): the same block as strings_res (verified) */
#endif
