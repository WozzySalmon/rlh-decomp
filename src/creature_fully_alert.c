/* creature_fully_alert 0x117a40: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether creature_alert_level is 2.0. */
#include "creature.h"

int creature_fully_alert(Creature *creature)
{
    return creature_alert_level(creature) == 2.0f;
}
