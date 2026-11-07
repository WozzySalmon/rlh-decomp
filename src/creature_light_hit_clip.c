/* creature_light_hit_clip 0x1161c8: a light-hit reaction clip; 0 for none. */
#include "creature.h"

int creature_light_hit_clip(Creature *creature)
{
    return creature_table_clip_or_default(creature, creature_light_hit_clips, 0);
}
