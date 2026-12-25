/* goal_list_draw 0x1797d0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, once compiled by the
 * game's own compiler, SN Systems' build, with the bit written as the remainder: 1 << (n % 32), built as C++).
 * Draws the goals page: from the first shown row (journal_goals_first_row) up to row 29, each row whose bit 2n of
 * the goals bit-pairs (journal_goals) is set, as the chapter's goal text n (string_lookup of the current game
 * state's table) in one of two colours by bit 2n+1, at the clip box (60, 175) to (300, 595) (verified from the
 * disassembly; the bit roles are inferred). */
#define BUILT_AS_CXX
#include "journal.h"
#include "ui_draw.h"
#include "strings.h"
#include "text.h"

OWN(0x40ff84, int journal_goals_first_row);   /* the first goals row shown (verified use) */
OWN(0x40ffa8, unsigned char goal_colour_open[4]);   /* the colour of a goal whose bit 2n+1 is clear (inferred; the bytes are open) */
OWN(0x40ffb0, unsigned char goal_colour_done[4]);   /* the colour of a goal whose bit 2n+1 is set (inferred; the bytes are open) */

/* The two bits of goal n. */
#define GOAL_SHOWN(n) (journal_goals[(n) / 16] & (1 << ((n) * 2 % 32)))
#define GOAL_DONE(n) (journal_goals[(n) / 16] & (1 << (((n) * 2 + 1) % 32)))

void goal_list_draw(void)
{
    int i;
    unsigned char *open_colour = goal_colour_open;

    text_set_clip(60, 175, 300, 595);
    text_from_fb_x(175, 60);
    for (i = journal_goals_first_row; i < 30; i++) {
        if (GOAL_SHOWN(i)) {
            text_set_colour(GOAL_DONE(i) ? goal_colour_done : open_colour);
            text_layout(string_lookup(goal_text_tables[game_state_table[game_state].journal_chapter], i), 0, 3, 1, 0, 1.0f);
        }
    }
}
