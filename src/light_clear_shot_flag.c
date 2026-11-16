/* light_clear_shot_flag 0x152170: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the word at 0x40f964 (light.h: ambient_colour_locked) (verified). */
#include "light.h"
#include "player.h"

void light_clear_shot_flag(void)
{
    ambient_colour_locked = 0;
}
