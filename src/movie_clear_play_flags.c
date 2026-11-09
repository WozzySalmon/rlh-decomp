/* movie_clear_play_flags 0x1579b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * clears the movie player's two playing flags: the vsync handler's enable word
 * (movie_vsync_enabled, this file's own) and the missed-frame count (verified: disassembly). */
#include "movie.h"

OWN(0x40f9c8, int movie_vsync_enabled);

void movie_clear_play_flags(void)
{
    movie_vsync_enabled = 0;
    movie_missed_frames = 0;
}
