/* npc_serialize 0x131d28: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the stat block's
 * four values read off the kind's data-block base (char *d = ACTOR_DATA(actor), fields at +0x2c, +0x30, +0x1c,
 * +0x18) and the return subtracts a second local holding the buffer (start), so the buffer base lives in its own
 * saved register).
 * Saves or loads a character: the actor base, the held-idle actor reference (+0x220), then ten words (+0x21c,
 * 0x194, 0x198, 0x17c, 0x184, 0x180, 0x18c, 0x1f4, 0x20c, 0x210, 0x214), copied into its stat block, then the
 * state. When loading, a character saved in NPC_STATE_NONE or NPC_STATE_KNOCKDOWN with no health goes to
 * NPC_CMD_DIE through npc_change_state. Returns the bytes used. */
#include "npc.h"
#include "save.h"

int npc_serialize(Actor *actor, int mode, char *buffer)
{
    Npc *npc = (Npc *)actor;
    char *p = buffer;
    char *start = buffer;
    char *d = ACTOR_DATA(actor);   /* the data block: npc->near_range/far_range/armor_value/max_health are d+0x2c/0x30/0x1c/0x18 */
    NpcStats *stats;
    int state;

    p += serialize_actor_base(actor, p, mode);
    p += serialize_block((Actor **)&npc->hold_idle, p, mode);
    p += serialize_u32(&npc->arm_state, p, mode);
    p += serialize_u32(&npc->near_range, p, mode);
    p += serialize_u32(&npc->far_range, p, mode);
    p += serialize_u32(&npc->spawn_health, p, mode);
    p += serialize_u32(&npc->armor_value, p, mode);
    p += serialize_u32(&npc->max_health, p, mode);
    p += serialize_u32(&npc->route_goal, p, mode);
    p += serialize_u32(&npc->goal_node, p, mode);
    p += serialize_u32(&npc->voice_line_0, p, mode);
    p += serialize_u32(&npc->voice_line_1, p, mode);
    p += serialize_u32(&npc->voice_line_2, p, mode);
    stats = npc->stats;
    stats->near_range = ACTOR_FIELD(d, int, 0x2c);
    stats->far_range = ACTOR_FIELD(d, int, 0x30);
    stats->armor = (unsigned short)ACTOR_FIELD(d, int, 0x1c);
    stats->start_health = (unsigned short)ACTOR_FIELD(d, int, 0x18);
    state = npc->state;
    p += serialize_u32(&state, p, mode);
    if (mode & 2) {
        if (state == NPC_STATE_NONE || state == NPC_STATE_KNOCKDOWN) {
            if (npc->health == 0) {
                NpcCommand command;

                command.state = NPC_CMD_DIE;
                npc_change_state(actor, &command);
            }
        }
    }
    return p - start;
}
