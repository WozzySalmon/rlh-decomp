/* creature_dodge 0x117430: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 74 words, original 74; the
 * attacker and ok swap s1 and s2, and ok is the first test's result where the original sets it to 1 after a
 * nonzero result (written that way, ok = 1 in the if, it is 27 words off: the scheduler then moves the state
 * store); 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the p selection's member copies are base.x/y/z = p->x/y/z (lwc1/swc1, y in f1), the retry test
 * assigns ok = 1 in its then arm and the function ends with return ok after if (ok); an empty asm nudge keeps the
 * state store out of the branch delay slot.
 * If the model group has clip 230, tries a sidestep of 3.5 units to a random
 * side, then the other; on success enters CREATURE_STATE_DODGE, targets `attacker`
 * and plays clip 230 (the -3.5 side) or 231 (mode 18). Returns whether it
 * dodged. */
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
    base.x = p->x;
    base.y = p->y;
    base.z = p->z;
    ok = creature_dodge_space(creature, &base, distance);
    if (!ok) {
        distance = -distance;
        ok = creature_dodge_space(creature, &base, distance);
    }
    if (ok) {
        creature->state = CREATURE_STATE_DODGE;
        creature->target = attacker;
        if (distance < 0.0f)
            actor_start_clip((Actor *)creature, 230, 18);
        else
            actor_start_clip((Actor *)creature, 231, 18);
    }
    return ok;
}
