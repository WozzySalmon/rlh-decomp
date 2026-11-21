/* npc_change_state 0x1323e0: UNCHECKED (match_check.py: NO MATCH, 93 words differ, ours 188 words, original 195;
 * the original keeps separate actor_start_clip call blocks for NPC_CMD_SIT, _POSE_224, _GET_UP and _POSE_226 and a
 * shared state store at the end, while ours cross-jumps those calls into earlier blocks (7 words shorter)).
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
 */
#include "npc.h"
#include "actor_update.h"


void npc_change_state(Actor *actor, NpcCommand *command)
{
    Npc *npc = (Npc *)actor;
    /* the data block: weapon is d+0x74, arm_state d+0xb4, variant_hold d+0x70, step_radius d+0x68 */
    char *d = ACTOR_DATA(actor);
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
        npc->state = NPC_STATE_NONE;
        return;
    }
    case NPC_CMD_LAY_DOWN:
        actor_start_clip(actor, 0x13, 1);
        npc->state = NPC_STATE_HOLD_POSE;
        return;
    case NPC_CMD_SIT:
        actor_start_clip(actor, 0x25, 1);
        npc->state = NPC_STATE_HOLD_POSE;
        return;
    case NPC_CMD_GET_UP:
        actor_start_clip(actor, 0x22, 2);
        npc->state = NPC_STATE_ONE_SHOT;
        return;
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
        npc->state = NPC_STATE_HOLD_POSE;
        return;
    case NPC_CMD_POSE_226:
        actor_start_clip(actor, 0xe2, 2);
        npc->state = NPC_STATE_ONE_SHOT;
        return;
    case NPC_CMD_POSE_224_BLEND:
        actor_start_clip(actor, 0xe0, 0x11);
        npc->state = NPC_STATE_ONE_SHOT;
        npc->state_return = NPC_STATE_IDLE;
        return;
    case NPC_CMD_POSE_226_BLEND:
        actor_start_clip(actor, 0xe2, 0x12);
        npc->state = NPC_STATE_ONE_SHOT;
        return;
    default:
        return;
    }
    npc->state = state;
}
