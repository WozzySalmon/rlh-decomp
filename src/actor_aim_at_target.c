/* actor_aim_at_target 0x196ae8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing
 * vector is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x
 * lands in $f1)).
 * Aims the actor at the target, or asks the target whether it can be aimed at and shows a hit flash at it for the
 * player. Written out from the disassembly; the fallback sums and the meaning of the messages are inferred. */
#include "npc.h"
#include "gameplay.h"
#include "actor_update.h"
#include "burst.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void actor_aim_at_target(Actor *actor, Actor *target, int upper)
{
    RwV3d dir, from, to, joint;
    unsigned char colour[4];
    RwV3d at;
    int reply;
    RwV3d *axis;
    RwV3d *position;
    float px;
    float pz;
    float py;
    float pz2;
    float h;
    float y;
    float x;

    if (upper) {
        if (actor->attach)
            copy_vec3(&dir, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&dir, &actor->forward);
        if (!target)
            return;
        actor_model_center(actor, &from);
        actor_model_center(target, &to);
        if (actor->kind == 5) {
            if (target->kind == 7)
                actor_send_message(target, actor, 0x7e, (int)&to, 0);
            actor_joint_world_position(actor, 0x433, &joint);
            from.x = joint.x;
            from.y = joint.y;
            from.z = joint.z;
        }
        if (!target) {
            to.x = joint.x = from.x + dir.x;
            to.y = joint.y = from.y + dir.y;
            to.z = joint.z = from.z + dir.z;
        }
        if (anim_aim_pose(actor->anim, &from, &dir, &to) == 0)
            actor->flags2 |= 0x4000000;
        else
            actor->flags2 &= ~0x4000000u;
    } else {
        if (!target || target == actor)
            return;
        reply = 0;
        actor_send_message(target, actor, 0x91, 0x8c, &reply);
        if (reply == 0)
            target = 0;
        if (actor->attach)
            copy_vec3(&to, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&to, &actor->forward);
        /* nudge: the one-statement block puts the call's argument moves after the y and z copies (12 words without) */
        actor_model_center(actor, &dir);
        if (target) {
            actor_model_center(target, &from);
        } else {
            from.x = joint.x = dir.x + to.x;
            from.y = joint.y = dir.y + to.y;
            from.z = joint.z = dir.z + to.z;
        }
        if (actor->kind == 5 && target && !(actor->flags & 0x200000)) {
            position = target->attach ? actor_target_position(target->attach) : &target->pos;
            px = position->x;
            joint.x = px;
            py = position->y;
            joint.y = py;
            pz2 = position->z;
            pz = pz2;
            joint.z = pz;
            h = target->height + 0.5f;
            y = py + h;
            colour[2] = 0x71;
            colour[1] = 0x4b;
            colour[0] = 0x11;
            colour[3] = 0xff;
            joint.y = y;
            at.x = px;
            at.z = pz;
            at.y = y;
            flash_add(0.25f, target, &at, colour);
        }
    }
}
