/* screen_hit_flash_start 0x110050: starts the hit flash unless one is running. */
#include "hitflash.h"
#include "screen.h"

void screen_hit_flash_start(int colour, float strength)
{
    if (hit_flash.strength == 0.0f) {
        hit_flash.strength = strength;
        hit_flash.start_tick = (float)update_counter;
        hit_flash.colour = colour;
    }
}
