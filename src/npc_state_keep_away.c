/* npc_state_keep_away 0x135540: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change decomp-permuter found (its comment in the code)).
 * Keep-away state (verified: disassembly; roles inferred from the port's note). While flags2 bit 0x100000 is set a timer (data
 * +0xc8) counts up a frame at a time and after 3 seconds the character goes idle (actor_start_idle), the timer is cleared and the
 * state is 2; otherwise (flags2 bit 0x20000 clear) the timer counts down to 0. With no target, or a target with flag 1 or
 * 0x1000000, the state is 4. Else it moves away from the target's position (actor_keep_away) to max(10, the unsigned word at data
 * +0x2c as a float) and sets state 4 once that answers nonzero. The header says int, but the original returns nothing meaningful, so
 * the C falls off the end. */
#include "npc.h"

int npc_state_keep_away(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    Actor *target = *(Actor **)((char *)actor + 0x27c);
    float range;
    RwV3d point;
    RwV3d *p;
    int next_state;

    if (actor->flags2 & 0x100000) {
        *(float *)(d + 200) += FRAME_TIME;
        if (*(float *)(d + 200) > 3.0f) {
            actor_start_idle(actor);
            do { next_state = 2; } while (0);   /* the block puts the li before the timer's clear, as the
                                                   original has them (decomp-permuter, 2026-11-10) */
            *(int *)(d + 200) = 0;
            goto set_state;
        }
    } else if (!(actor->flags2 & 0x20000) && *(float *)(d + 200) > 0.0f) {
        *(float *)(d + 200) -= FRAME_TIME;
    }
    if (target == 0 || (target->flags & 0x1000001)) {
        next_state = 4;
        goto set_state;
    }
    range = (float)*(unsigned int *)(d + 0x2c);
    if (range < 10.0f)
        range = 10.0f;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    point.x = p->x;
    point.y = p->y;
    point.z = p->z;
    if (actor_keep_away(actor, &point, range)) {
        next_state = 4;
set_state:
        ACTOR_STATE(actor) = next_state;
    }
}
