/* ring_fx_draw 0x1d1a50: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written; the slot index
 * and a separate mask bit that is shifted each pass).
 * Draws each active ring effect: for the four slots (from 0x3bbd30, 0x160 bytes apart), the one whose bit of the
 * mask is set is drawn with ring_fx_draw_quads (verified from the words; the effect is never enabled in the retail
 * game, per the port's notes). */
#include "screenfx.h"

OWN(0x410678, int ring_fx_mask);   /* reached gp-relative in the original (own_fix.py) */

void ring_fx_draw(void)
{
    int i, bit;

    bit = 1;
    for (i = 0; i < 4; i++) {
        if (ring_fx_mask & bit)
            ring_fx_draw_quads(&ring_fx_slots[i]);
        bit <<= 1;
    }
}
