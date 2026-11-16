/* keypad_view_init 0x17a930: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/keypad_view_init.c)).
 * Sets the keypad model's matrix: scale 1, z -0.44 (verified). */
#include "keypad.h"

void keypad_view_init(void)
{
    float v;

    v = 1.0f;   /* nudge: the values through a variable, for the original's order */
    keypad.matrix.at.z = v;
    v = 0.44f;
    keypad.matrix.pos.z = -v;
    keypad.matrix.up.y = 1.0f;
    keypad.matrix.right.x = 1.0f;
}
