/* cheat_play_movies 0x1ad258: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Cheat action: logs "Whoopee Play Breaking Benjamins Movie" and plays fmv/Ch0/PROBB.pss (verified; the 1 is movie_play's second argument). */
#include "cheat.h"
#include "screen.h"
#include "system.h"

void cheat_play_movies(void)
{
    debug_printf("Whoopee Play Breaking Benjamins Movie\n");
    movie_play("fmv/Ch0/PROBB.pss", 1);
}
