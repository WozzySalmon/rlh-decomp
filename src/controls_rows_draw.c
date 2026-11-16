/* controls_rows_draw 0x16e590: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Draws the control-scheme
 * screen's 14 rows: for each row it puts the text cursor at the row's x, y; clips to a box 40 high and 210 wide (300 for rows 8, 10
 * and 11); fills a 24-byte line with spaces, copies the row's prefix (controls_row_prefixes) and appends the name of the row's action
 * under the current control scheme (controls_scheme_actions[scheme][row] looked up with string_lookup in controls_action_names), and
 * lays it out at scale 0.85 (verified from the words; roles inferred).
 * The write forms the original used, which the words show (verified): the default width is assigned first and the 300 case overwrites
 * it; the pad byte is the port struct's unknown_1c0 byte read as unsigned char (a plain char would make the load `lb`; verified:
 * with unsigned char in input.h the words match too); the blank fill counts up from 0 to 24 (the compiler turns it into the
 * decrementing pointer loop the original has); and `row` is stepped inside the body, so the loop-core's back edge is a plain
 * compare at the bottom. */
#include "ui_draw.h"
#include "screen.h"
#include "hud.h"
#include "text.h"
#include "strings.h"
#include "system.h"
#include "pad_input.h"
#include "input.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */

void controls_rows_draw(void)
{
    Rgba colour = *(Rgba *)hud_ammo_colour;
    char line[24];

    int row;
    int i;

    ui_camera_begin(0, 0, 0, 1, 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    for (row = 0; row < 14; ) {
        int right;

        text_from_fb_x((short)controls_rows[row].x, (short)controls_rows[row].y);
        right = controls_rows[row].x + 210;
        if (row == 8 || row == 10 || row == 11)
            right = controls_rows[row].x + 300;
        text_set_clip((short)controls_rows[row].y, (short)controls_rows[row].x, (short)(controls_rows[row].y + 40), (short)right);
        for (i = 0; i < 24; i++)
            line[i] = ' ';
        strcpy(line, controls_row_prefixes[row]);
        strcat(line, string_lookup(controls_action_names, controls_scheme_actions[(unsigned char)pad_ports[0].unknown_1c0[0]][row]));
        row++;
        text_layout(line, 0, 0, 1, 0, 0.85f);
    }
    hud_end();
}
