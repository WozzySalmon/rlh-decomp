/* voice_over_tick 0x155d18: byte for byte the original's (match_check.py: MATCH, 2026-11-12, its own gp-relative
 * globals declared OWN (own_fix.py)).
 * Once the current voice-over's sound handle no
 * longer reports playing, stops the voice-over (verified). */
#include "sound.h"
OWN(0x40f9bc, int voice_over_handle);   /* reached gp-relative in the original (own_fix.py) */

void voice_over_tick(void)
{
    if (voice_over_handle != 0 && sound_handle_status(voice_over_handle) == 0)
        voice_over_stop(voice_over_handle);
}
