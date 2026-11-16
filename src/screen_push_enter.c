/* screen_push_enter 0x16ef78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Pushes a screen with its exit/enter calls; a nonzero second argument pauses the sounds but the ambience
 * (verified). */
#include "screen.h"
#include "sound.h"
OWN(0x40fc7c, unsigned char screen_count);   /* reached gp-relative in the original (own_fix.py) */
OWN(0x40fc80, int screen_top);   /* reached gp-relative in the original (own_fix.py) */


void screen_push_enter(int screen, int a1)
{
    screen_run_exit();
    screen_top = screen;
    screen_stack[screen_count] = screen;
    screen_count++;
    screen_run_enter();
    if (a1)
        sound_pause_except_ambience(1);
}
