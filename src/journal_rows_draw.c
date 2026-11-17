/* journal_rows_draw 0x179378: byte for byte the original's (match_check.py: MATCH, 2026-11-17, pinning the four loop values freed s5/s6 for the two table bases and putting row initialization in the second null test put the zero in its delay slot without hoisting the float constants).
 * Draws a chapter's rows from the first one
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

OWN(0x40ff88, unsigned char journal_row_colour_dim[4]);
OWN(0x40ff90, unsigned char journal_row_colour_bright[4]);

void journal_rows_draw(JournalNode *list, JournalNode *highlight, int *picture_rect, int *text_rect, int scroll, int picture_width, int picture_height)
{
    unsigned int skip;
    char text[16];
    /* nudge: pinning the four loop values leaves s5/s6 for the two table
     * bases and puts the two loop-only parameters in their spill slots */
    register JournalNode *node asm("$17") = list;
    register int number asm("$19") = 1;
    register int row asm("$20");
    int offset;
    register int *tr asm("$16") = text_rect;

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
    /* the comma keeps row's zero in this test's delay slot; a separate
     * statement here makes the compiler hoist the two float constants */
    if ((row = 0, !node))
        return;
    while (node) {
        offset = row++ * 22;
        if (node == highlight)
            text_set_colour(journal_row_colour_bright);
        else
            text_set_colour(journal_row_colour_dim);
        if (bitmap_slots[node->value]) {   /* a texture in the value's slot: drawn as a picture */
            screen_rect_draw(node->value, picture_rect[0], tr[1] + offset, picture_rect[0] + picture_width, tr[1] + offset + picture_height, 0.0f, 0.0f, 1.0f, 1.0f, 0);
        } else {
            sprintf(text, "%d", number);
            number++;
            text_set_clip((short)tr[1], 170, (short)(tr[1] + tr[3]), 240);
            text_from_fb_x(184, (short)(tr[1] + offset));
            text_layout(text, 0, 0, 0, 0, 1.0f);
        }
        text_set_clip((short)tr[1], (short)tr[0], (short)(tr[1] + tr[3]), (short)(tr[0] + tr[2]));
        text_from_fb_x((short)tr[0], (short)(tr[1] + offset));
        text_layout(string_lookup(journal_titles, node->id), 0, 3, 1, 0, 1.0f);
        node = node->next;
    }
}
