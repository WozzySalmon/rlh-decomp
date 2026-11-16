/* journal_entry_draw 0x1792b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * journal_row_colour_bright is this file's own gp-relative data (OWN), so its address is one addiu from gp rather
 * than lui+addiu).
 * Draws the text of journal body `body` in the rect {x, y, width, height}, moved up by `scroll` (verified
 * from the disassembly; the original ends in a tail call of text_layout). */
#include "journal.h"
#include "ui_draw.h"
#include "strings.h"

OWN(0x40ff90, unsigned char journal_row_colour_bright[4]);   /* journal.h names it; the original reaches it gp-relative, so it is this file's own */

void journal_entry_draw(int body, int *rect, int scroll)
{
    text_set_clip((short)rect[1], (short)rect[0], (short)(rect[1] + rect[3]), (short)(rect[0] + rect[2]));
    text_set_colour(journal_row_colour_bright);
    text_from_fb_x((short)rect[0], (short)(rect[1] - scroll));
    text_layout(string_lookup(journal_bodies, body), 0, 3, 1, 0, 1.0f);
}
