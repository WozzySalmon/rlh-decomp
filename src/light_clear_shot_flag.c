/* light_clear_shot_flag 0x152170: Clears the word at 0x40f964 (light.h: ambient_colour_locked) (verified). */
#include "light.h"
#include "player.h"

void light_clear_shot_flag(void)
{
    ambient_colour_locked = 0;
}
