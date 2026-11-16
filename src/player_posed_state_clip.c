/* player_posed_state_clip 0x139208: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the 0x1f case
 * as `if (state == 0x1f) return 0x69; else return 1;` is the if-converted `movn`, which shares the 0x22 case's
 * return).
 * The clip of a posed state: 0x27 -> 0x68, 0x28 -> 0x6a,
 * 0x22 -> 0xb6, 0x1f -> 0x69, else 1. */
#include "player.h"

int player_posed_state_clip(int state)
{
    if (state == 0x27)
        return 0x68;
    if (state == 0x28)
        return 0x6a;
    if (state == 0x22)
        return 0xb6;
    if (state == 0x1f)
        return 0x69;
    else
        return 1;
}
