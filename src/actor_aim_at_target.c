/* actor_aim_at_target 0x196ae8: with `upper` set, aims the actor's upper body at the target (anim_aim_pose; flags2
 * bit 0x4000000 is set when the aim is out of reach, else cleared); with it clear, asks the target (message 0x91)
 * whether it can be aimed at and, for the player, shows a hit flash at it. Read from the disassembly; the meanings
 * are inferred. */
#include "npc.h"
#include "actor_kind.h"
#include "gameplay.h"
#include "actor_update.h"
#include "burst.h"

void actor_aim_at_target(Actor *actor, Actor *target, int upper)
{
    RwV3d dir, from, to, joint, centre;
    RwV3d *axis;
    int reply;

    if (upper) {
        axis = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
        dir = *axis;
        if (!target)
            return;
        actor_model_center(actor, &from);
        actor_model_center(target, &to);
        if (actor->kind == KIND_PLAYER) {
            if (target->kind == KIND_CREATURE)
                actor_send_message(target, actor, MSG_AIM_POINT, (int)&to, 0);
            actor_joint_world_position(actor, 0x433, &joint);
            from = joint;
        }
        if (anim_aim_pose(actor->anim, &from, &dir, &to) == 0)
            actor->flags2 |= 0x4000000;
        else
            actor->flags2 &= ~0x4000000u;
    } else {
        unsigned char colour[4];
        RwV3d *position;
        RwV3d at;

        if (!target || target == actor)
            return;
        reply = 0;
        actor_send_message(target, actor, MSG_IN_VIEW, 0x8c, &reply);
        if (reply == 0)
            target = 0;
        axis = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 0x20) : &actor->forward;
        dir = *axis;
        actor_model_center(actor, &centre);
        if (target)
            actor_model_center(target, &from);
        if (actor->kind == KIND_PLAYER && target && !(actor->flags & 0x200000)) {
            position = target->attach ? actor_target_position(target->attach) : &target->pos;
            colour[0] = 0x11;
            colour[1] = 0x4b;
            colour[2] = 0x71;
            colour[3] = 0xff;
            at.x = position->x;
            at.y = position->y + (target->height + 0.5f);
            at.z = position->z;
            flash_add(0.25f, target, &at, colour);
        }
    }
}
