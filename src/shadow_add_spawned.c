/* shadow_add_spawned 0x153190: an actor of kind 5 to 7 with a shadow word
 * takes the first free spawned-shadow slot (75 to 99), recording its
 * shadow byte and the low half of its serial. */
#include "shadow.h"

void shadow_add_spawned(Actor *actor)
{
    ShadowCaster *caster = (ShadowCaster *)actor;
    int i;

    for (i = SHADOW_SPAWNED_FIRST; i < SHADOW_SLOTS; i++) {
        if ((unsigned int)(actor->kind - 5) <= 2 && caster->shadow != 0 && shadow_slots[i].actor == 0) {
            shadow_slots[i].actor = actor;
            shadow_slots[i].shadow = *(unsigned char *)&caster->shadow;
            shadow_slots[i].serial = actor->serial;
            return;
        }
    }
}
