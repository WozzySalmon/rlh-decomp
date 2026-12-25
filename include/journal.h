/* journal.h: the in-game menu's journal (entries in ten chapter lists, the
 * open entry, the view state at 0x30fc88). Offsets from the disassembly
 * (verified) unless marked; roles from the port's frontend-rules.md. */
#ifndef JOURNAL_H
#define JOURNAL_H
#include "rlh.h"
#include "state.h"

/* One entry of a chapter's list (0x1c bytes, a doubly linked list). */
typedef struct JournalNode {
    int value;                   /* +0x00 the 2nd argument of journal_add_entry plus 44: the entry's picture or number (inferred from the port's notes) */
    int id;                      /* +0x04 the title's id in the title table at 0x3bcd70 (verified) */
    short height;                /* +0x08 text_measure_height of the title wrapped to the entry box's width (verified) */
    char pad_0a[0x02];           /* +0x0a alignment */
    int kind;                    /* +0x0c 0 entry (opens), 1, 2 other kinds (verified use: Cross opens only kind 0) */
    int extra;                   /* +0x10 by kind: kind 0 the body's id (opened as open_entry), kind 1 and 2 other values (verified) */
    struct JournalNode *next;    /* +0x14 (verified) */
    struct JournalNode *prev;    /* +0x18 (verified) */
} JournalNode;

#define JOURNAL_LIST    1        /* sub-page: the entry list */
#define JOURNAL_ENTRY   2        /* sub-page: an open entry */
#define JOURNAL_GOALS   3        /* sub-page: the goals */

typedef struct JournalView {
    unsigned short chapter;      /* +0x00 the list shown (verified) */
    unsigned short list_scroll;  /* +0x02 the list's pixel offset, eased 20 an update toward list_scroll_target (verified) */
    unsigned short list_scroll_target;   /* +0x04 (verified) */
    /* The e-mail list's scroll (inferred): email_list_draw passes this
     * halfword to journal_rows_draw, where journal_list_draw passes
     * list_scroll. The original's only reference to +0x06 is that read; no
     * code stores to it apart from the whole view's 192-byte clears, and
     * +0x08 beside it is untouched, maybe its target, by the pair the two
     * other scrolls form (verified: Ghidra's xrefs). */
    char email_scroll[0x04];
    unsigned short entry_scroll; /* +0x0a the open entry's offset, eased 40 an update toward the target (verified) */
    unsigned short entry_scroll_target;  /* +0x0c (verified) */
    unsigned short first_visible;/* +0x0e the first row shown (verified) */
    unsigned short selected;     /* +0x10 the selected row (verified) */
    char pad_12[0x02];           /* +0x12 alignment */
    int unknown_14;              /* +0x14 saved and restored by journal_serialize; no other code touches it (verified) */
    int unknown_18;              /* +0x18 saved and restored by journal_serialize; no other code touches it (verified) */
    JournalNode *current;        /* +0x1c the selected entry; 0 none (verified) */
    JournalNode *current_by_chapter[10];   /* +0x20 each chapter's selected entry (verified: journal_set_current) */
    JournalNode *current_email;  /* +0x48 the first email, once there is one (verified: journal_add_email) */
    int open_entry;              /* +0x4c the body id of the open entry (verified; saved) */
    unsigned short counts[10];   /* +0x50 entries in each chapter's list (verified) */
    JournalNode *lists[10];      /* +0x64 each chapter's first node (verified) */
    JournalNode *email_list;     /* +0x8c first email node (verified: journal_add_email) */
    char unknown_90[0x24];       /* +0x90 nothing touches it but the 192-byte clears (verified: journal_reset,
                                  * journal_clear) */
    int substate;                /* +0xb4 JOURNAL_LIST, ENTRY or GOALS (verified) */
    int active;                  /* +0xb8 1 while screen 12 is up: screen12_enter sets it, screen12_exit clears it, screen12_draw draws only while it is set (verified); saved */
    int unknown_bc;              /* +0xbc saved and restored by journal_serialize; no other code touches it (verified) */
} JournalView;
extern JournalView journal_view AT(0x30fc88);

extern int journal_goals[2] AT(0x40ffc0);           /* the goals, two bits each (goal n: bits 2n and 2n+1; verified: goal_fire), 30 goals; 8 bytes: the original reaches it as a global of 8 bytes or less (verified: journal_reset, screen12_cb7). journal_serialize saves the 30 words from here (verified), past its end (open: what the other 28 are) */
extern int journal_stick_fresh AT(0x40ffb4);        /* 1: the stick may step the list now (verified use) */
extern int journal_stick_frames AT(0x40ffb8);       /* updates the stick has been held since the last step; a step repeats at 5 (verified) */
extern int journal_stick_y AT(0x34fedc);            /* the right stick's vertical axis, signed (inferred from the port's notes) */
extern char *journal_titles[] AT(0x3bcd70);          /* the offset table string_lookup reads entry titles from (verified use) */

extern char journal_email_block[100] AT(0x30fc20);   /* cleared by journal_clear; role open */
void journal_clear(void);   /* 0x17a8d8 */
void journal_set_current(JournalNode *node, int chapter);   /* 0x179298 */
void journal_goals_input(void);                             /* 0x179d58 */
void journal_list_input(void);                              /* 0x179b38 */
void journal_scroll_step(void);                             /* 0x179a78 */
void journal_page_input(void);   /* 0x179e40 */
void journal_add_record(JournalNode **list, int kind, int value_base, int id, int kind1_extra, int kind2_extra, int kind0_extra, int *rect);   /* 0x17a0f0 */
void journal_add_entry(int kind, int value, int id, int kind1_extra, int kind2_extra, int kind0_extra);   /* 0x17a2d8 */
int journal_serialize(char *buffer, int mode);   /* 0x17a498 */
/* The journal's draw colours (RGBA bytes, verified bytes at each address). */
extern unsigned char journal_row_colour_dim[4] AT(0x40ff88);      /* 128, 128, 128, 128: the rows other than the selected one */
extern unsigned char journal_row_colour_bright[4] AT(0x40ff90);   /* 255, 255, 255, 255: the selected row and the open entry's text */
extern unsigned char journal_heading_colour[4] AT_ABS(0x40ffa0);      /* 64, 64, 128, 255: the list's two headings */
extern char *journal_bodies[] AT(0x3bce88);          /* the offset table string_lookup reads an open entry's text from (verified use) */

void journal_entry_draw(int body, int *rect, int scroll);   /* 0x1792b8: the entry's text in the rect {x, y, width, height}, scrolled up by `scroll` */
void journal_rows_draw(JournalNode *list, JournalNode *highlight, int *picture_rect, int *text_rect, int scroll, int picture_width, int picture_height);   /* 0x179378 (scroll is unused) */
void journal_entry_view_draw(void);   /* 0x1795b8 */
void journal_list_draw(void);         /* 0x179610 */
void goal_list_draw(void);            /* 0x1797d0 */
extern char *journal_help_text AT(0x40fc34);   /* the pointer to the journal's help line "Journal: U/D/L/R - move, X - vie..." that screen12_enter and screen12_exit pass the banner panel (verified use) */
extern void *goal_text_tables[] AT(0x30fbf8);   /* each chapter's string_lookup table for its goal texts, by the game state's journal_chapter (verified use: goal_list_draw; the count is open) */
void email_list_draw(void);           /* 0x179758 */
void journal_reset(void);             /* 0x17a440 */
void screen12_cb7(void);              /* 0x17a858 */
void screen12_draw(void);             /* 0x1798f0 */
void screen12_input(void);            /* 0x179e98 */
void screen12_enter(void);            /* 0x179f18 */
void screen12_exit(void);             /* 0x179f58 */
void journal_page_draw(void);         /* 0x179a20 */
#endif
