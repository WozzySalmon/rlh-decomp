/* creature_start_hit_clip 0x1161f0: A hit-reaction clip from the hit table for the creature's type and group; 0 for
 * none. */
#include "creature.h"

int creature_start_hit_clip(Creature *creature)
{
    return creature_table_clip_or_default(creature, creature_hit_clips, 0);
}
