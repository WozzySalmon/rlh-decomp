/* journal_rows_draw 0x179378: draws a chapter's rows from the first one
 * visible: each row's picture (or its number when the value has none)
 * and its title, 22 pixels apart, the `highlight` row bright and the
 * others dim. Runs through every node to the list's end (verified from the
 * disassembly; roles inferred). `scroll` is not used. */
#include "journal.h"
#include "bitmap.h"
#include "ui_draw.h"
#include "strings.h"
#include "system.h"
#include "container.h"

void journal_rows_draw(JournalNode *list, JournalNode *highlight, int *picture_rect, int *text_rect, int scroll, int picture_width, int picture_height)
{
    JournalNode *node = list;
    int number = 1;
    int row, offset;
    unsigned int skip;
    char text[64];

    if (!node)
        return;
    skip = journal_view.first_visible;
    if (skip) {
        do {
            skip = (skip - 1) & 0xffff;
            node = node->next;
            number++;
        } while (skip);
    }
    if (!node)
        return;
    for (row = 0; node; row++) {
        offset = row * 22;
        if (node == highlight)
            text_set_colour(journal_row_colour_bright);
        else
            text_set_colour(journal_row_colour_dim);
        if (bitmap_slots[node->value]) {   /* a texture in the value's slot: drawn as a picture */
            screen_rect_draw(node->value, picture_rect[0], text_rect[1] + offset, picture_rect[0] + picture_width, text_rect[1] + offset + picture_height, 0.0f, 0.0f, 1.0f, 1.0f, 0);
        } else {
            sprintf(text, "%d", number);
            number++;
            text_set_clip((short)text_rect[1], 170, (short)(text_rect[1] + text_rect[3]), 240);
            text_from_fb_x(184, (short)(text_rect[1] + offset));
            text_layout(text, 0, 0, 0, 0, 1.0f);
        }
        text_set_clip((short)text_rect[1], (short)text_rect[0], (short)(text_rect[1] + text_rect[3]), (short)(text_rect[0] + text_rect[2]));
        text_from_fb_x((short)text_rect[0], (short)(text_rect[1] + offset));
        text_layout(string_lookup(journal_titles, node->id), 0, 3, 1, 0, 1.0f);
        node = node->next;
    }
}
