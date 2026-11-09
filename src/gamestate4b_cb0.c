/* gamestate4b_cb0 0x100348: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Enter of game state 0x4b: plays the movie "fmv/dm_intro.pss" (movie_play flag 1), then requests game state 0x4a
 * (verified: disassembly; level_requested is the word at 0x41048c). The original's movie_play returns a value
 * (the 74 went to v1, not v0, only when the call is typed as returning int; inferred), but include/screen.h
 * declares it void and must not change, so the call goes through a cast. */
#include "intro.h"

void gamestate4b_cb0(void)
{
    int result = ((int (*)(const char *, int))movie_play)(intro_movie_c, 1);   /* result unused */

    level_requested = 74;
}
