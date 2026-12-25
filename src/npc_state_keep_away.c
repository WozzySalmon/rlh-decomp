/* npc_state_keep_away 0x135540: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since each arm
 * writes ACTOR_STATE and the cross-jumping joins the three stores into the original's one, the timer and no-target
 * arms return without a value, and the do block keeps the li ahead of the timer's clear).
 * Keep-away state (verified: disassembly; roles inferred from the port's note). While flags2 bit 0x100000
 * is set, a timer (data +0xc8) counts up a frame at a time; after 3 seconds the character goes idle
 * (actor_start_idle), the timer is cleared and the state is NPC_STATE_CROUCH. Otherwise, with flags2 bit
 * 0x20000 clear, the timer counts down to 0.
 * With no target, or a target with flag 1 or 0x1000000, the state is NPC_STATE_IDLE. Else it moves away
 * from the target's position (actor_keep_away) to max(10, the unsigned word at data +0x2c as a float),
 * and sets NPC_STATE_IDLE once that answers nonzero. The header says int, but the original returns
 * nothing meaningful, so its returns carry no value and the last arm falls off the end. */
#include "npc.h"

int npc_state_keep_away(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    Actor *target = ((Npc *)actor)->target;
    float range;
    RwV3d point;
    RwV3d *p;
    int next_state;

    if (actor->flags2 & 0x100000) {
        DATA_OWNER(Npc, d)->stuck_timer += FRAME_TIME;
        if (DATA_OWNER(Npc, d)->stuck_timer > 3.0f) {
            actor_start_idle(actor);
            do { next_state = NPC_STATE_CROUCH; } while (0);   /* keeps the li before the timer's clear in the code, as the
                                                   original has them */
            DATA_OWNER(Npc, d)->stuck_timer = 0.0f;
            ACTOR_STATE(actor) = next_state;
            return;
        }
    } else if (!(actor->flags2 & 0x20000) && DATA_OWNER(Npc, d)->stuck_timer > 0.0f) {
        DATA_OWNER(Npc, d)->stuck_timer -= FRAME_TIME;
    }
    if (target == 0 || (target->flags & 0x1000001)) {
        next_state = NPC_STATE_IDLE;
        ACTOR_STATE(actor) = next_state;
        return;
    }
    range = (float)(unsigned int)DATA_OWNER(Npc, d)->near_range;
    if (range < 10.0f)
        range = 10.0f;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    point.x = p->x;
    point.y = p->y;
    point.z = p->z;
    if (actor_keep_away(actor, &point, range)) {
        next_state = NPC_STATE_IDLE;
        ACTOR_STATE(actor) = next_state;
    }
}
