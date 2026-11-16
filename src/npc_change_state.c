/* npc_change_state 0x1323e0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the switch's
 * cases are in the original's block order, the kind's data base is one $17 variable for the four data-block fields
 * while health and state go off the actor, and three empty asm nudges stop the cross-jumps the original does not
 * make).
 * Carries out a state command: NpcCommand.state holds one of npc.h's NPC_CMD_* values, and the case for it starts
 * that command's clip and sets the state (and sometimes state_return or arm_state). NPC_CMD_WEAPON_POSE and
 * NPC_CMD_WEAPON_DRAW / NPC_CMD_WEAPON_PUT_AWAY raise or lower the gun (they need a held item and an arm state),
 * NPC_CMD_DIE kills (health 0, clip 0x6c), NPC_CMD_KEEP_DISTANCE names the actor to keep a distance from,
 * NPC_CMD_ITEM_UNHIDE unhides the held item, NPC_CMD_SHOUT tells everyone near (message 5),
 * NPC_CMD_POSE_105 / _182 / _104 / _106 hold a posed clip, and the rest play a clip and go to
 * NPC_STATE_ONE_SHOT, NPC_STATE_HOLD_POSE or NPC_STATE_IDLE.
 * The switch's cases are in the original's block order, and the kind's own record (the data block at actor
 * +0x168, ACTOR_DATA) is one base while health, state and state_return are read off the actor: that split is
 * the original's.
 * Compiler nudges (each writes no instruction), each so the compiler does not merge what the original keeps
 * apart:
 *  - the data base is pinned to $17 (callee-saved, it lives across the calls in the cases); with a plain
 *    local the allocator gave it $16 and the actor $17, the reverse of the original's;
 *  - NPC_CMD_LAY_DOWN and NPC_CMD_SIT: without the empty asm the compiler cross-jumps their call (and its
 *    mode argument)
 *    into NPC_CMD_POSE_224's block, which the original keeps separate;
 *  - in the posed case the clip-done test's join is retargeted to the earlier NPC_STATE_NONE store without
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
    case NPC_CMD_DIE:
        npc->health = 0;
        actor_start_clip(actor, 0x6c, 0x812);
        actor->flags |= 0x1000000;
        body_use_joint_sphere(actor);
        state = NPC_STATE_KNOCKDOWN;
        break;
    case NPC_CMD_IDLE:
        npc_start_clip_unless_playing(actor, 1, 0x11);
        state = NPC_STATE_IDLE;
        break;
    case NPC_CMD_UNFURL:
        npc_start_clip_unless_playing(actor, 0xde, 0x11);
        state = NPC_STATE_HOLD_POSE;
        break;
    case NPC_CMD_WEAPON_POSE:
        if (*(Actor **)(d + 0x74) == 0)
            return;
        if (*(int *)(d + 0xb4) != 0)
            return;
        {
            NpcClipEntry *entry = npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 1);

            if (entry != 0)
                actor_start_clip(actor, entry->clip, 2);
        }
        state = NPC_STATE_WEAPON_POSE;
        break;
    case NPC_CMD_WEAPON_DRAW:
        if (*(Actor **)(d + 0x74) == 0)
            return;
        if (*(int *)(d + 0xb4) != 0)
            return;
        *(int *)(d + 0xb4) = 2;
        npc->state = NPC_STATE_ARM_WEAPON;
        return;
    case NPC_CMD_ITEM_UNHIDE:
    {
        Actor *weapon = *(Actor **)(d + 0x74);

        if (weapon != 0)
            weapon->flags &= ~8;
        return;
    }
    case NPC_CMD_WEAPON_PUT_AWAY:
        if (*(Actor **)(d + 0x74) == 0)
            return;
        if (*(int *)(d + 0xb4) != 3)
            return;
        *(int *)(d + 0xb4) = 1;
        npc->state = NPC_STATE_ARM_WEAPON;
        return;
    case NPC_CMD_POSE_105:
    case NPC_CMD_POSE_182:
    case NPC_CMD_POSE_104:
    case NPC_CMD_POSE_106:
    {
        int clip = npc_posed_state_clip(command->state);
        int current = actor->anim->clip;

        if (current != clip) {
            actor_start_clip(actor, clip, 0x802);
            npc->state = NPC_STATE_NONE;
            return;
        }
        if (actor_clip_done(actor))
            actor_start_clip(actor, current, 0x42);
        asm volatile("" ::: "memory");   /* nudge: keeps the clip-done join on its own copy of the state store */
        npc->state = NPC_STATE_NONE;
        return;
    }
    case NPC_CMD_LAY_DOWN:
        actor_start_clip(actor, 0x13, 1);
        asm volatile("" ::: "memory");   /* nudge: the original keeps this call out of NPC_CMD_POSE_224's block */
        state = NPC_STATE_HOLD_POSE;
        break;
    case NPC_CMD_SIT:
        actor_start_clip(actor, 0x25, 1);
        asm volatile("" ::: "memory");   /* nudge: as NPC_CMD_LAY_DOWN */
        state = NPC_STATE_HOLD_POSE;
        break;
    case NPC_CMD_GET_UP:
        actor_start_clip(actor, 0x22, 2);
        state = NPC_STATE_ONE_SHOT;
        break;
    case NPC_CMD_KEEP_DISTANCE:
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
    case NPC_CMD_SHOUT:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case NPC_CMD_POSE_224:
        actor_start_clip(actor, 0xe0, 1);
        state = NPC_STATE_HOLD_POSE;
        break;
    case NPC_CMD_POSE_226:
        actor_start_clip(actor, 0xe2, 2);
        state = NPC_STATE_ONE_SHOT;
        break;
    case NPC_CMD_POSE_224_BLEND:
        actor_start_clip(actor, 0xe0, 0x11);
        npc->state = NPC_STATE_ONE_SHOT;
        npc->state_return = NPC_STATE_IDLE;
        return;
    case NPC_CMD_POSE_226_BLEND:
        actor_start_clip(actor, 0xe2, 0x12);
        state = NPC_STATE_ONE_SHOT;
        break;
    default:
        return;
    }
    npc->state = state;
}
