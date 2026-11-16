/* voice_over_is_playing 0x155d50: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The sound handle's status (nonzero while playing; inferred). */
#include "sound.h"

int voice_over_is_playing(int handle)
{
    return sound_handle_status(handle);
}
