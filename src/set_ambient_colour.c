/* set_ambient_colour 0x152178: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since both words
 * are this file's own (OWN, one gp-relative instruction each) and the colour stores are written in the order that
 * gives the original's stream).
 * Stores the global ambient colour and the refresh flag, unless the colour is locked (verified).
 * Both words are this file's own, reached with one gp-relative instruction each (light.h names them). The original's
 * stream stores room [0], [2], [1]; this compiler's scheduler swaps the last two stores of such a run, so the source
 * writes [0], [1], [2] to get it (inferred: these words). */
#include "light.h"

OWN(0x40f960, int light_refresh_flag);
OWN(0x40f964, int ambient_colour_locked);

void set_ambient_colour(int refresh, float red, float green, float blue)
{
    if (ambient_colour_locked == 0) {
        light_refresh_flag = refresh;
        room_ambient_colour[0] = red;
        room_ambient_colour[1] = green;
        room_ambient_colour[2] = blue;
    }
}
