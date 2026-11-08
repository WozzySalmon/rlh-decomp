/* checkpoint_notice_draw 0x16ec40: the checkpoint notice: a string of the string table in a text box (clip 408,0 to 448,640), its
 * alpha scaled down over the last 30 updates of the countdown at 0x4105c0, which it then steps (verified from the disassembly). */
#include "ui_draw.h"
#include "script_actions.h"

void checkpoint_notice_draw(void)
{
    unsigned char colour[4];

    text_colour(colour, 0);
    if (checkpoint_timer < 30)
        colour[3] = colour[3] * checkpoint_timer / 30;
    font_current = 0;
    text_set_colour(colour);
    text_set_clip(408, 0, 448, 640);
    text_layout(strings_res + 0x6aaa, 1, 4, 1, 1.0f, 0);
    checkpoint_timer = checkpoint_timer - 1;
    if (checkpoint_timer < 0)
        checkpoint_timer = 0;
}
