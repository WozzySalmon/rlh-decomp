/* screen42_input 0x141e60: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * screen 42 input: plays the queued voice-over lines one after another, pops the screen when they finish, and a
 * confirm or cancel press stops the line and pops (inferred). */
#include "screen.h"
#include "sound.h"

OWN(0x40f820, int *item_screen_record);   /* item.h's: the next queued voice-over id (a zero-ended list), 0 none */
OWN(0x40f824, int screen42_voice);   /* the playing voice-over's handle, 0 none (inferred) */

void screen42_input(void)
{
    if (screen42_voice != 0) {
        if (voice_over_is_playing(screen42_voice) == 0)
            screen42_voice = 0;
    }
    if (item_screen_record != 0 && screen42_voice == 0) {
        if (*item_screen_record != 0) {
            screen42_voice = voice_over_play(*item_screen_record, 0, 0);
            item_screen_record = item_screen_record + 1;
        } else {
            item_screen_record = 0;
        }
    }
    if (screen42_voice == 0)
        screen_pop();
    if (pad_pressed & 0x860) {
        voice_over_stop(screen42_voice);
        screen_pop();
    }
}
