/* screen36_draw 0x17b1d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the group's clump is
 * read through model_records, the offset the original's code shows).
 * Draws the message box (shared by screens 0x24
 * and 0x25): runs its draw callback if it has one, the box model (group
 * 323), then, while the box is active, its text in the clip x 285-538
 * and the prompt: "More" while text remains, else the Yes / No prompt
 * for a box that asks, else "Continue" (verified from the disassembly;
 * the strings are STRINGS.RES offsets 0x6c3c, 0x6be1 and 0x6c2e). */
#include "ui_draw.h"
#include "hud.h"
#include "message_box.h"

void screen36_draw(void)
{
    unsigned char colour[4];

    ui_camera_begin(0, 0, 0, 1, 1);
    if (message_box.fourth) {
        ((void (*)(int))message_box.fourth)(1);
        view_clear_depth();
    }
    ui_model_render(&message_box.matrix, model_records[323].clump, 0);
    if (message_box.first_copy) {
        if (message_box.next_page) {
            message_box.next_page = 0;
            message_box.first = message_box.first_copy;
        }
    }
    if (message_box.active) {
        text_colour(colour, 0);
        text_set_clip(138, 285, 290, 538);
        text_set_colour(colour);
        message_box.first_copy = (int)text_layout((char *)message_box.first, 1, 3, 1, 0, 1.0f);
        text_set_clip(295, 285, 315, 538);
        if (*(char *)message_box.first_copy != 0)
            text_layout(strings_res + 0x6c3c, 1, 4, 1, 0, 1.0f);
        else if (message_box.second)
            text_layout(strings_res + 0x6be1, 1, 4, 1, 0, 1.0f);
        else
            text_layout(strings_res + 0x6c2e, 1, 4, 1, 0, 1.0f);
    }
    hud_end();
}
