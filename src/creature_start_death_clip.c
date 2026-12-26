/* creature_start_death_clip 0x116198: Clears the cached attack and picks the death clip from the death table (108 by
 * default). */
#include "creature.h"

int creature_start_death_clip(Creature *creature)
{
    creature->attack_cache = 0;
    return creature_table_clip_or_default(creature, creature_death_clips, CLIP_DIE);
}
