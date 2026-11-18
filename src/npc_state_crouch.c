/* npc_state_crouch 0x1356d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Crouch state (verified: disassembly; roles inferred from the port's note): plays clip 134 (mode 17)
 * unless it is playing, counts data +0xc8 up by a frame, and after 3 seconds sets NPC_STATE_IDLE;
 * otherwise turns toward the target (actor_turn_toward_point, a tail call). The header declares an int
 * result but the original returns nothing meaningful (whatever is in v0), so the C falls off the end. */
#include "npc.h"

int npc_state_crouch(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    Actor *target;

    if (actor->anim->clip != 134)
        actor_start_clip(actor, 134, 17);
    DATA_OWNER(Npc, d)->stuck_timer += FRAME_TIME;
    if (DATA_OWNER(Npc, d)->stuck_timer > 3.0f) {
        ACTOR_STATE(actor) = NPC_STATE_IDLE;
    } else {
        target = ((Npc *)actor)->target;
        if (target)
            actor_turn_toward_point(actor, target->attach ? actor_target_position(target->attach) : &target->pos, 1);
    }
}
