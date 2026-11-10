/* creature_play_alert_clip 0x117290: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts `clip` (mode 18) and enters
 * AI state 0x8000002. */
#include "creature.h"

void creature_play_alert_clip(Creature *creature, int clip)
{
    actor_start_clip((Actor *)creature, clip, 18);
    creature->state = 0x8000002;
}
