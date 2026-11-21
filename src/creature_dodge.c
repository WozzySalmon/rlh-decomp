/* creature_dodge 0x117430: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 74 words, original 74; the
 * first retry's success still sets ok in v1 where the original sets it in s2, and the scheduler puts the state
 * constant in the branch's delay slot instead of the return-value copy; 2026-11-20: was a forced match, its empty
 * asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the p selection's member copies are
 * base.x/y/z = p->x/y/z (lwc1/swc1, y in f1), the retry test assigns ok = 1 in its then arm and the function ends
 * with return ok after if (ok); an empty asm nudge keeps the state store out of the branch delay slot.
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
    {
        /* The returned value is set inside the success arm; zero on every other path. */
        int result = 0;

        distance = (rand_short() & 1) ? 3.5f : -3.5f;
        p = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        base.x = p->x;
        base.y = p->y;
        base.z = p->z;
        if (creature_dodge_space(creature, &base, distance)) {
            ok = 1;
        } else {
            distance = -distance;
            ok = creature_dodge_space(creature, &base, distance);
        }
        if (ok) {
            result = ok;
            creature->state = CREATURE_STATE_DODGE;
            creature->target = attacker;
            if (distance < 0.0f)
                actor_start_clip((Actor *)creature, 230, 18);
            else
                actor_start_clip((Actor *)creature, 231, 18);
        }
        return result;
    }
}
