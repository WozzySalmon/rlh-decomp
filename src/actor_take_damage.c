/* actor_take_damage 0x192eb0: takes `amount` of hit points off the actor
 * and returns what was taken (0 when it can't be hurt). Types 0xb and 0xd
 * are spread over updates (actor_damage_share_per_update), 0xe and hits
 * from an actor attached to it are taken whole, the rest lose the
 * actor's armour (doubled by flag2 0x200) unless the hitter has flag 0x80
 * and the actor isn't type 0x19. */
#include "attach.h"

#define ACTOR_INVULNERABLE 0x1000000   /* inferred: no damage taken */
#define ACTOR2_NO_DAMAGE   0x4         /* inferred */
#define ACTOR2_DOUBLE_ARMOUR 0x200     /* inferred */

int actor_damage_share_per_update(int amount);   /* 0x192df0 */

int actor_take_damage(Actor *actor, Actor *source, int amount, int type)
{
    int armour = 0;   /* open: the original leaves it unset when there is no armour record */

    if (actor->flags & ACTOR_INVULNERABLE)
        return 0;
    if (actor->flags2 & ACTOR2_NO_DAMAGE)
        return 0;
    if (ACTOR_ARMOR(actor) != 0)
        armour = ACTOR_ARMOR(actor)->armor;
    if (actor->flags2 & ACTOR2_DOUBLE_ARMOUR)
        armour = armour * 2;

    if (source->attach != 0 && ((Attach *)source->attach)->parent == actor) {
        /* taken whole */
    } else if (type == 0xe) {
        /* taken whole */
    } else if (type == 0xd || type == 0xb) {
        amount = actor_damage_share_per_update(amount);
    } else if (!(source->flags & 0x80) || actor->type == 0x19) {
        amount = amount - armour;
        if (amount < 0)
            amount = 0;
    }
    ACTOR_HEALTH(actor) -= amount;
    return amount;
}
