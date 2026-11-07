/* creature_get_up_clip 0x116300: the creature's get-up clip; 0 for none. */
#include "creature.h"

int creature_get_up_clip(Creature *creature)
{
    return creature_table_clip_or_default(creature, creature_get_up_clips, 0);
}
