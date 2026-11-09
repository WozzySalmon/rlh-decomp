/* voice_line_alive 0x155d78: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The sound handle's status: nonzero while a voice line is still alive (verified: tail of a call). */
#include "sound.h"

int voice_line_alive(int handle)
{
    return sound_handle_status(handle);
}
