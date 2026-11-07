/* actor_pool_alloc 0x18af30: the first free slot of the armour pool (a slot is free while its +0x34 is zero), or 0 when all are taken. */
#include "actor_create.h"

ActorArmor *actor_pool_alloc(void)
{
    int i;

    for (i = 0; i < armor_pool_count; i++) {
        if (armor_pool[i].in_use == 0)
            return &armor_pool[i].armor;
    }
    return 0;
}
