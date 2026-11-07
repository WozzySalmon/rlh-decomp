/* actor_is_weapon 0x1b3eb8: the actor exists and its kind (+0x20) is 0xc, a weapon. */
#include "weapon.h"

int actor_is_weapon(void *actor)
{
    return actor != 0 && ((Actor *)actor)->kind == 0xc;
}
