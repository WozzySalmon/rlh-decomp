/* frontend_debug_text_draw 0x16a098: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Draws the debug list, when the fonts are loaded (font_table): nine rows (the entry
 * under the cursor and four either side; a row with no entry draws a blank), the selected one in a pulsing grey, then the version
 * text at the top (verified from the words; roles inferred). */
#include "ui_draw.h"
#include "text.h"
#include "screen.h"
#include "system.h"
#include "container.h"

typedef struct DebugMenuList { int *ids; int count; } DebugMenuList;

OWN(0x40fc54, int debug_menu_pulse);        /* the pulse the selected row's grey follows (its sign flips, abs is used); also drives the list's x */
OWN(0x40fc60, int debug_menu_cursor);
OWN(0x40fc64, int debug_menu_page);
OWN(0x40fc70, DebugMenuList debug_menu_lists[1]);   /* the page's ids (gp-relative view); the counts are read through debug_menu_counts */

typedef struct { unsigned char c[4]; } Rgba;

void frontend_debug_text_draw(void)
{
    Rgba colour;
    unsigned char work[4];
    char line[512];   /* 512 bytes (verified: the saved registers sit 544 bytes up) */
    int selected;
    int row;
    int index;
    int id;
    int pulse;
    int shade;
    unsigned char *wp;

    if (font_table == 0)
        return;
    font_current = 1;
    text_set_clip(260, 10, 426, 630);
    text_from_fb_x(10, (short)(debug_menu_pulse + 238));
    if (debug_menu_page != 69)
        selected = debug_menu_lists[debug_menu_page].ids[debug_menu_cursor];
    else
        selected = debug_menu_cursor;
    for (row = -4; row < 5; row++) {
        index = debug_menu_cursor + row;
        if (index >= 0 && index < debug_menu_counts[debug_menu_page].count) {
            if (debug_menu_page != 69)
                id = debug_menu_lists[debug_menu_page].ids[index];
            else
                id = index;
            if (id != selected) {
                colour = *(Rgba *)debug_menu_colour;
                text_set_colour(colour.c);
            } else {
                wp = work;    /* memset through a pointer: on the array itself GCC stores the zero inline, the game calls memset */
                memset(wp, 0, 4);
                pulse = debug_menu_pulse < 0 ? -debug_menu_pulse : debug_menu_pulse;
                shade = ~(pulse * 5);
                work[3] = work[2] = work[1] = work[0] = shade;
                colour = *(Rgba *)work;
                text_set_colour(colour.c);
            }
            sprintf(line, debug_row_format, debug_menu_names[index]);
            text_layout(line, 0, 4, 1, 1.0f, 0);
        } else {
            text_layout(debug_blank_text, 0, 0, 1, 1.0f, 0);
        }
    }
    text_set_clip(20, 20, 40, 400);
    text_layout(version_text, 1, 0, 1, 1.0f, 0);
}
