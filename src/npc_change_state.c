/* npc_change_state 0x1323e0: carries out a state command on a character: by the wanted state (command->state, 1..0x30) it starts the clip of that state and sets state (and sometimes state_return or arm_state). States: 1 and 0x10 / 0x26 raise or lower the gun (need a held item and an arm state), 0xb dies (health 0, clip 0x6c), 0xe names the actor to keep a distance from, 0xf unhides the held item, 0x14 tells everyone near (message 5), 0x1f / 0x22 / 0x27 / 0x28 hold a posed clip, the rest play a clip and go to state 0x12 / 0x1a / 4. */
#include "npc.h"
#include "actor_update.h"

int actor_clip_done(Actor *actor);

void npc_change_state(Actor *actor, NpcCommand *command)
{
    Npc *npc = (Npc *)actor;
    int state;

    switch (command->state) {
    case 1:
        if (npc->weapon == 0)
            return;
        if (npc->arm_state != 0)
            return;
        {
            NpcClipEntry *entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);

            if (entry != 0)
                actor_start_clip(actor, entry->clip, 2);
        }
        state = 1;
        break;
    case 0xb:
        npc->health = 0;
        actor_start_clip(actor, 0x6c, 0x812);
        actor->flags |= 0x1000000;
        body_use_joint_sphere(actor);
        state = 3;
        break;
    case 0xd:
        actor_start_clip(actor, 0x22, 2);
        state = 0x12;
        break;
    case 0xe:
        if (command->actor_index == -1) {
            npc->variant_hold = 0;
            return;
        }
        if (!(0.0f < command->radius)) {
            npc->variant_hold = 0;
            return;
        }
        npc->variant_hold = (int)actor_by_decl_index(command->actor_index);
        if (npc->variant_hold == 0) {
            npc->variant_hold = 0;
            return;
        }
        if (ACTOR_HEALTH((Actor *)npc->variant_hold) <= 0) {
            npc->variant_hold = 0;
            return;
        }
        npc->step_radius = command->radius;
        return;
    case 0xf:
        if (npc->weapon != 0)
            npc->weapon->flags &= ~8;
        return;
    case 0x10:
        if (npc->weapon == 0)
            return;
        if (npc->arm_state != 0)
            return;
        npc->arm_state = 2;
        npc->state = 0x15;
        return;
    case 0x26:
        if (npc->weapon == 0)
            return;
        if (npc->arm_state != 3)
            return;
        npc->arm_state = 1;
        npc->state = 0x15;
        return;
    case 0x11:
        npc_start_clip_unless_playing(actor, 1, 0x11);
        state = 4;
        break;
    case 0x13:
        npc_start_clip_unless_playing(actor, 0xde, 0x11);
        state = 0x1a;
        break;
    case 0x14:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case 0x1a:
        actor_start_clip(actor, 0x13, 1);
        state = 0x1a;
        break;
    case 0x1f:
    case 0x22:
    case 0x27:
    case 0x28:
    {
        int clip = npc_posed_state_clip(command->state);
        int current = actor->anim->clip;

        if (current != clip) {
            actor_start_clip(actor, clip, 0x802);
            npc->state = 0;
            return;
        }
        if (actor_clip_done(actor))
            actor_start_clip(actor, current, 0x42);
        npc->state = 0;
        return;
    }
    case 0x20:
        actor_start_clip(actor, 0xe0, 1);
        state = 0x1a;
        break;
    case 0x21:
        actor_start_clip(actor, 0xe2, 2);
        state = 0x12;
        break;
    case 0x24:
        actor_start_clip(actor, 0x25, 1);
        state = 0x1a;
        break;
    case 0x2f:
        actor_start_clip(actor, 0xe0, 0x11);
        npc->state_return = 4;
        npc->state = 0x12;
        return;
    case 0x30:
        actor_start_clip(actor, 0xe2, 0x12);
        state = 0x12;
        break;
    default:
        return;
    }
    npc->state = state;
}
