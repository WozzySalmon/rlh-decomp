/* cheat_refill_armor 0x1acfe0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Cheat action: sets the controlled actor's armour charges (word +0x224, Player.armor_charges) to 10 and logs "Whoopee RefillArmorCheat" (verified from the words; the field's role inferred). */
#include "cheat.h"
#include "player.h"
#include "system.h"

void cheat_refill_armor(void)
{
    ((Player *)controlled_actor)->armor_charges = 10;
    debug_printf("Whoopee RefillArmorCheat\n");
}
