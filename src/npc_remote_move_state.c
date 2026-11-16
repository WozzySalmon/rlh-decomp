/* npc_remote_move_state 0x131ef8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A remote-controlled character's move state from the stick bits (0x10 left: state 0xf, 0x20 right: 0x10; 8: 0x1f,
 * 6: 0x2a, 4: 0x25), and when a turn and a move bit are both set it turns by the type's turn rate. */
#include "npc.h"
#include "player.h"


void npc_remote_move_state(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    float turn = 0.0f;

    if (bits & 0x10) {
        npc->state = 0xf;
        turn = npc->stats->turn_rate;
    } else if (bits & 0x20) {
        npc->state = 0x10;
        turn = -npc->stats->turn_rate;
    }
    if (bits & 8)
        npc->state = 0x1f;
    else if ((bits & 6) == 6)
        npc->state = 0x2a;
    else if (bits & 4)
        npc->state = 0x25;
    if (turn != 0.0f && (bits & 0xe))
        actor_rotate_y(actor, (int)(turn * 2048.0f / 360.0f));
}
