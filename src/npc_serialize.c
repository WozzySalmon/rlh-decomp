/* npc_serialize 0x131d28: saves or loads a character: the actor base, the held-idle actor reference (+0x220), then ten words (+0x21c, 0x194, 0x198, 0x17c, 0x184, 0x180, 0x18c, 0x1f4, 0x20c, 0x210, 0x214), copied into its stat block, then the state. When loading, a character saved in state 0 or 3 with no health goes to state 0xb through npc_change_state. Returns the bytes used. */
#include "npc.h"
#include "save.h"

int npc_serialize(Actor *actor, int mode, char *buffer)
{
    Npc *npc = (Npc *)actor;
    char *p = buffer;
    NpcStats *stats;
    int state;

    p += serialize_actor_base(actor, p, mode);
    p += serialize_block((Actor **)&npc->hold_idle, p, mode);
    p += serialize_u32(&npc->arm_state, p, mode);
    p += serialize_u32(&npc->field_194, p, mode);
    p += serialize_u32(&npc->field_198, p, mode);
    p += serialize_u32(&npc->field_17c, p, mode);
    p += serialize_u32(&npc->field_184, p, mode);
    p += serialize_u32(&npc->field_180, p, mode);
    p += serialize_u32(&npc->route_goal, p, mode);
    p += serialize_u32(&npc->goal_node, p, mode);
    p += serialize_u32(&npc->field_20c, p, mode);
    p += serialize_u32(&npc->field_210, p, mode);
    p += serialize_u32(&npc->field_214, p, mode);
    stats = npc->stats;
    stats->near_range = npc->field_194;
    stats->far_range = npc->field_198;
    stats->field_02 = (unsigned short)npc->field_184;
    stats->start_health = (unsigned short)npc->field_180;
    state = npc->state;
    p += serialize_u32(&state, p, mode);
    if (mode & 2) {
        if (state == 0 || state == 3) {
            if (npc->health == 0) {
                NpcCommand command;

                command.state = 0xb;
                npc_change_state(actor, &command);
            }
        }
    }
    return p - buffer;
}
