/* light_set_shot_flag 0x152160: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets the word at 0x40f964, which light.h names ambient_colour_locked (verified: the store; the "shot" name is
 * the export's, the word is one and the same). */
#include "light.h"
#include "player.h"

void light_set_shot_flag(void)
{
    ambient_colour_locked = 1;
}
