/* cheat_refill_health 0x1ad000: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Cheat action: sets the controlled actor's health (short +0x26c) to 300 and logs "Whoopee RefillHealth" (verified from the words). */
#include "cheat.h"
#include "player.h"
#include "system.h"

void cheat_refill_health(void)
{
    ((Player *)controlled_actor)->health = 300;
    debug_printf("Whoopee RefillHealth\n");
}
