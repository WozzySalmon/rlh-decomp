/* goal_list_draw 0x1797d0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the signed
 * division's sign fixup is written as an explicit test against a pinned -1 in a1 and its boolean is kept in v1 by
 * a no-op asm, giving the original's slt and movn registers).
 * Draws the goals page: from the first shown row (journal_goals_first_row) up to row 29, each row whose bit 2n of
 * the goals bit-pairs (journal_goals) is set, as the chapter's goal text n (string_lookup of the current game
 * state's table) in one of two colours by bit 2n+1, at the clip box (60, 175) to (300, 595) (verified from the
 * disassembly; the bit roles are inferred). */
#include "journal.h"
#include "ui_draw.h"
#include "strings.h"
#include "text.h"

OWN(0x40ff84, int journal_goals_first_row);   /* the first goals row shown (verified use) */
OWN(0x40ffa8, unsigned char goal_colour_open[4]);   /* the colour of a goal whose bit 2n+1 is clear (inferred; the bytes are open) */
OWN(0x40ffb0, unsigned char goal_colour_done[4]);   /* the colour of a goal whose bit 2n+1 is set (inferred; the bytes are open) */

void goal_list_draw(void)
{
    register int minus_one asm("$5");   /* nudge: the signed test's -1 belongs in a1 in the original */
    register int nonnegative asm("$3");   /* nudge: the test's result belongs in v1 */
    int i;
    unsigned char *colour;
    unsigned char *open_colour = goal_colour_open;

    text_set_clip(60, 175, 300, 595);
    text_from_fb_x(175, 60);
    for (i = journal_goals_first_row; i < 30; i++) {
        int shift = i * 2;
        register int index asm("$2");   /* nudge: keep the index in v0 and the word in v1, as the original does */
        int word;
        int t;

        minus_one = -1;
        nonnegative = (minus_one < i);
        t = (nonnegative ? i : i + 15);
        asm volatile("" : : "r"(nonnegative));   /* nudge: keep the test in v1 until after the select; emits no instruction */
        index = t >> 4;
        word = journal_goals[index];
        if ((word >> shift) & 1) {
            colour = goal_colour_done;
            if (((word >> (shift + 1)) & 1) == 0)
                colour = open_colour;
            text_set_colour(colour);
            text_layout(string_lookup(goal_text_tables[game_state_table[game_state].journal_chapter], i), 0, 3, 1, 0, 1.0f);
        }
    }
}
