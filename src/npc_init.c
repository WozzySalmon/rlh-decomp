/* npc_init 0x131b18: a character starts up: its model, then by its type the hooks (types 12 and 20 take player_build_input as pre-update and npc_update; 13 and 17 their own first-update functions and npc_delete_with_weapon) and flags, then the type's stats, state 4 and clip 1. */
#include "npc.h"

void npc_init(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    char *record = npc_type_stats(npc->kind);

    actor_change_model(actor, npc->model);
    if ((unsigned int)(npc->kind - 12) >= 2)
        actor->flags |= 0x10000000;
    switch (npc->kind) {
    case 13:
        actor->pre_update = player_build_input;
        actor->update = npc_arm_on_first_update_alt;
        actor->destroy = npc_delete_with_weapon;
        break;
    case 12:
    case 20:
        actor->pre_update = player_build_input;
        actor->update = npc_update;
        break;
    case 17:
        actor->update = npc_arm_on_first_update;
        actor->destroy = npc_delete_with_weapon;
        actor->flags2 |= 0x40;
        break;
    default:
        actor->update = npc_update;
        actor->flags2 |= 0x40;
        break;
    }
    if (record != 0)
        npc_init_stats(actor, record, (char *)&npc->model);
    npc->state = 4;
    npc->field_1c8 = 1.0f;
    actor_start_clip(actor, 1, 0x11);
    if (actor->type == 12)
        npc->voice = -1;
}
