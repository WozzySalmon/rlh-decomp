/* cheat_play_credits 0x1ad288: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Cheat action: logs "Whoopee Play Credits Movie" and plays fmv/Ch0/PROCRDTS.pss, the credits (verified; the 1 is movie_play's second argument). */
#include "cheat.h"
#include "screen.h"
#include "system.h"

void cheat_play_credits(void)
{
    debug_printf("Whoopee Play Credits Movie\n");
    movie_play("fmv/Ch0/PROCRDTS.pss", 1);
}
