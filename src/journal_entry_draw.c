/* journal_entry_draw 0x1792b8: draws the text of journal body `body` in
 * the rect {x, y, width, height}, moved up by `scroll` (verified from the
 * disassembly; the original ends in a tail call of text_layout). */
#include "journal.h"
#include "ui_draw.h"
#include "strings.h"

void journal_entry_draw(int body, int *rect, int scroll)
{
    text_set_clip((short)rect[1], (short)rect[0], (short)(rect[1] + rect[3]), (short)(rect[0] + rect[2]));
    text_set_colour(journal_row_colour_bright);
    text_from_fb_x((short)rect[0], (short)(rect[1] - scroll));
    text_layout(string_lookup(journal_bodies, body), 0, 3, 1, 0, 1.0f);
}
