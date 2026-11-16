/* npc_remote_move_state 0x131ef8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A remote-controlled character's move state from the stick bits (0x10 left: NPC_STATE_TURN_IN_PLACE,
 * 0x20 right: NPC_STATE_TURN_BACK; 8: NPC_STATE_BACK_STEP, 6: NPC_STATE_RUN, 4: NPC_STATE_WALK), and
 * when a turn and a move bit are both set it turns by the type's turn rate. */
#include "npc.h"
#include "player.h"


void npc_remote_move_state(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    float turn = 0.0f;

    if (bits & 0x10) {
        npc->state = NPC_STATE_TURN_IN_PLACE;
        turn = npc->stats->turn_rate;
    } else if (bits & 0x20) {
        npc->state = NPC_STATE_TURN_BACK;
        turn = -npc->stats->turn_rate;
    }
    if (bits & 8)
        npc->state = NPC_STATE_BACK_STEP;
    else if ((bits & 6) == 6)
        npc->state = NPC_STATE_RUN;
    else if (bits & 4)
        npc->state = NPC_STATE_WALK;
    if (turn != 0.0f && (bits & 0xe))
        actor_rotate_y(actor, (int)(turn * 2048.0f / 360.0f));
}
