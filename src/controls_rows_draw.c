/* controls_rows_draw 0x16e590: UNCHECKED (match_check.py: NO MATCH, 74 words differ, ours 130 words, original 130; the original keeps a second register copy of the line buffer's address (s5) and re-derives the pad and string-table addresses inside the loop instead of hoisting them, and its register numbers follow; no source form tried gave that). draws the control-scheme screen's 14 rows For each of the 14 rows: puts the text cursor at the row's x, y; clips to a box 40 high and 210 wide (300 for rows 8, 10 and 11); fills a 24-byte
 * line with spaces, copies the row's prefix (controls_row_prefixes) and appends the name of the row's action under the current control scheme
 * (controls_scheme_actions[scheme][row] looked up with string_lookup in controls_action_names), and lays it out at scale 0.85 (verified from the words;
 * roles inferred). The loop counter is a short in this closest attempt (fewest differing words). */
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
    char *text = line;
    int row;
    short i;

    ui_camera_begin(0, 0, 0, 1, 1);
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    for (row = 0; row < 14; ) {
        int right;

        text_from_fb_x((short)controls_rows[row].x, (short)controls_rows[row].y);
        if (row == 8 || row == 10 || row == 11)
            right = controls_rows[row].x + 300;
        else
            right = controls_rows[row].x + 210;
        text_set_clip((short)controls_rows[row].y, (short)controls_rows[row].x, (short)(controls_rows[row].y + 40), (short)right);
        for (i = 23; i >= 0; i--)
            line[i] = ' ';
        strcpy(text, controls_row_prefixes[row]);
        strcat(text, string_lookup(controls_action_names, controls_scheme_actions[((unsigned char *)pad_ports)[448]][row]));
        row++;
        text_layout(text, 0, 0, 1, 0.85f, 0);
    }
    hud_end();
}
