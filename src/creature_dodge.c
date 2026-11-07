/* creature_dodge 0x117430: if the model group has clip 230, tries a sidestep
 * of 3.5 units to a random side, then the other; on success enters state
 * 0x98000000, targets `attacker` and plays clip 230 (the -3.5 side) or 231
 * (mode 18). Returns whether it dodged. */
#include "creature.h"
#include "rand.h"

int creature_dodge(Creature *creature, Actor *attacker)
{
    RwV3d base, *p;
    float distance;
    int ok;

    if (!anim_clip_lookup(230, creature->anim->group))
        return 0;
    distance = (rand_short() & 1) ? 3.5f : -3.5f;
    p = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
    base = *p;
    ok = creature_dodge_space(creature, &base, distance);
    if (!ok) {
        distance = -distance;
        ok = creature_dodge_space(creature, &base, distance);
    }
    if (!ok)
        return ok;
    creature->state = 0x98000000;
    creature->target = attacker;
    if (distance < 0.0f)
        actor_start_clip((Actor *)creature, 230, 18);
    else
        actor_start_clip((Actor *)creature, 231, 18);
    return ok;
}
