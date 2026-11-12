/* actor_take_damage 0x192eb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, armour has no initialiser (the original's t0 is unset without an armour record), and the type 0xb/0xd branch applies the damage and returns there, which is the original's health load after the call and its jump into the shared store).
 * Takes `amount` of hit points off the actor
 * and returns what was taken (0 when it can't be hurt). Types 0xb and 0xd
 * are spread over updates (actor_damage_share_per_update), 0xe and hits
 * from an actor attached to it are taken whole, the rest lose the
 * actor's armour (doubled by flag2 0x200) unless the hitter has flag 0x80
 * and the actor isn't type 0x19. The shared branch applies its own damage
 * and returns there: the original's arm loads the health right after the
 * call and jumps into the shared store. */
#include "attach.h"
#include "actor.h"

#define ACTOR_INVULNERABLE 0x1000000   /* inferred: no damage taken */
#define ACTOR2_NO_DAMAGE   0x4         /* inferred */
#define ACTOR2_DOUBLE_ARMOUR 0x200     /* inferred */


int actor_take_damage(Actor *actor, Actor *source, int amount, int type)
{
    int armour;       /* open: the original leaves it unset (its t0) when there is no armour record */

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
        ACTOR_HEALTH(actor) -= amount;
        return amount;
    } else if (!(source->flags & 0x80) || actor->type == 0x19) {
        amount = amount - armour;
        if (amount < 0)
            amount = 0;
    }
    ACTOR_HEALTH(actor) -= amount;
    return amount;
}
