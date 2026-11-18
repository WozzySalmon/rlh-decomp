/* boss57_state_message 0x109678: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Boss 0x57's creature message 0x47 whose
 * data word +0x0c is 0x11 clears boss57_state_flag; returns 1 if handled,
 * else 0 (verified). */
#include "creature_update.h"
#include "player.h"

int boss57_state_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply)
{
    if (message == MSG_CHANGE_STATE && ((PlayerCommand *)data)->state == 0x11) {
        boss57_state_flag = 0;
        return 1;
    }
    return 0;
}
