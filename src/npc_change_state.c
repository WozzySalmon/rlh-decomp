/* npc_change_state 0x1323e0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the switch's
 * cases are in the original's block order, the kind's data base is one $17 variable for the four data-block fields
 * while health and state go off the actor, and three empty asm nudges stop the cross-jumps the original does not
 * make).
 * Carries out a state command on a character: by the wanted state (command->state, 1..0x30) it starts the clip of that state and sets state (and sometimes state_return or arm_state). States: 1 and 0x10 / 0x26 raise or lower the gun (need a held item and an arm state), 0xb dies (health 0, clip 0x6c), 0xe names the actor to keep a distance from, 0xf unhides the held item, 0x14 tells everyone near (message 5), 0x1f / 0x22 / 0x27 / 0x28 hold a posed clip, the rest play a clip and go to state 0x12 / 0x1a / 4.
 * The switch's cases are in the original's block order, and the kind's own record (the data block at actor
 * +0x168, ACTOR_DATA) is one base while health, state and state_return are read off the actor: that split is
 * the original's.
 * Compiler nudges (each writes no instruction), each so the compiler does not merge what the original keeps
 * apart:
 *  - the data base is pinned to $17 (callee-saved, it lives across the calls in the cases); with a plain
 *    local the allocator gave it $16 and the actor $17, the reverse of the original's;
 *  - cases 0x1a and 0x24: without the empty asm the compiler cross-jumps their call (and its mode argument)
 *    into case 0x20's block, which the original keeps separate;
 *  - in the posed case the clip-done test's join is retargeted to the earlier "npc->state = 0" block without
 *    the empty asm, and the original branches to its own copy.
 */
#include "npc.h"
#include "actor_update.h"


void npc_change_state(Actor *actor, NpcCommand *command)
{
    Npc *npc = (Npc *)actor;
    /* the data block: weapon is d+0x74, arm_state d+0xb4, variant_hold d+0x70, step_radius d+0x68 */
    register char *d asm("$17") = ACTOR_DATA(actor);   /* nudge: pinned so the data base is $17 and the actor $16, as the original's */
    Actor *hold;
    int state;

    switch (command->state) {
    case 0xb:
        npc->health = 0;
        actor_start_clip(actor, 0x6c, 0x812);
        actor->flags |= 0x1000000;
        body_use_joint_sphere(actor);
        state = 3;
        break;
    case 0x11:
        npc_start_clip_unless_playing(actor, 1, 0x11);
        state = 4;
        break;
    case 0x13:
        npc_start_clip_unless_playing(actor, 0xde, 0x11);
        state = 0x1a;
        break;
    case 1:
        if (*(Actor **)(d + 0x74) == 0)
            return;
        if (*(int *)(d + 0xb4) != 0)
            return;
        {
            NpcClipEntry *entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);

            if (entry != 0)
                actor_start_clip(actor, entry->clip, 2);
        }
        state = 1;
        break;
    case 0x10:
        if (*(Actor **)(d + 0x74) == 0)
            return;
        if (*(int *)(d + 0xb4) != 0)
            return;
        *(int *)(d + 0xb4) = 2;
        npc->state = 0x15;
        return;
    case 0xf:
    {
        Actor *weapon = *(Actor **)(d + 0x74);

        if (weapon != 0)
            weapon->flags &= ~8;
        return;
    }
    case 0x26:
        if (*(Actor **)(d + 0x74) == 0)
            return;
        if (*(int *)(d + 0xb4) != 3)
            return;
        *(int *)(d + 0xb4) = 1;
        npc->state = 0x15;
        return;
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
        asm volatile("" ::: "memory");   /* nudge: keeps the clip-done join on its own copy of the state store */
        npc->state = 0;
        return;
    }
    case 0x1a:
        actor_start_clip(actor, 0x13, 1);
        asm volatile("" ::: "memory");   /* nudge: the original keeps this call out of case 0x20's block */
        state = 0x1a;
        break;
    case 0x24:
        actor_start_clip(actor, 0x25, 1);
        asm volatile("" ::: "memory");   /* nudge: as case 0x1a */
        state = 0x1a;
        break;
    case 0xd:
        actor_start_clip(actor, 0x22, 2);
        state = 0x12;
        break;
    case 0xe:
        if (command->actor_index == -1) {
            *(int *)(d + 0x70) = 0;
            return;
        }
        if (!(0.0f < command->radius)) {
            *(int *)(d + 0x70) = 0;
            return;
        }
        hold = actor_by_decl_index(command->actor_index);
        *(int *)(d + 0x70) = (int)hold;
        if (hold != 0) {
            if (ACTOR_HEALTH(hold) > 0) {
                *(float *)(d + 0x68) = command->radius;
                return;
            }
            *(int *)(d + 0x70) = 0;
            return;
        }
        *(int *)(d + 0x70) = 0;
        return;
    case 0x14:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case 0x20:
        actor_start_clip(actor, 0xe0, 1);
        state = 0x1a;
        break;
    case 0x21:
        actor_start_clip(actor, 0xe2, 2);
        state = 0x12;
        break;
    case 0x2f:
        actor_start_clip(actor, 0xe0, 0x11);
        npc->state = 0x12;
        npc->state_return = 4;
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
