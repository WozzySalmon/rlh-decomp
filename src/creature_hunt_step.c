/* creature_hunt_step 0x119528: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since both fields
 * are reached from the data block at +0x168 as the original works from it, the chase body is the if's then-arm
 * with the not-chasing return after it, and the rate keeps the second formation_speed call in the then-arm).
 * One step of a hunting creature: the chase check, then (still chasing) clear the route node, set AI flag 1, scale the clip rate by the formation speed (at most 1.0) when in a formation, and close in on the target at 1.5; 0 when it is not chasing, else actor_close_in_on_target's result (verified from the disassembly).
 * The fields are reached from the creature's data block at +0x168, as the original works from it (verified: its
 * addiu s1,s0,360 and the lw 200(s1)/208(s1) that follow): the creature's +0x230 formation_index is the block's
 * +0xc8 and its +0x238 ai_flags the block's +0xd0. The chase body is the if's then-arm and the "not chasing"
 * return is after it, so the original branches past the body to that return with 0 in the delay slot (verified:
 * its beq v0,zero to the epilogue), and the rate's then-arm holds the second formation_speed call, which the
 * original keeps inline with the branch-likely over the 1.0f arm. */
#include "creature.h"
#include "creature_update.h"

#define D(type, off) (*(type *)(data + (off)))

int creature_hunt_step(Creature *creature)
{
    Actor *target = creature->target;
    char *data = (char *)creature + 0x168;   /* the original works from the data block's address */

    if (creature_chase_check(creature)) {
        creature->route_node = 0;
        D(unsigned int, 0xd0) |= 1;          /* ai_flags, the creature's +0x238 */
        if (D(int, 0xc8) >= 0) {             /* formation_index, the creature's +0x230 */
            if (formation_speed(creature) <= 1.0f)
                creature->anim->rate = formation_speed(creature);
            else
                creature->anim->rate = 1.0f;
        }
        return actor_close_in_on_target((Actor *)creature, target, 1.5f, 0.0f, 2);
    }
    return 0;
}
