/* actor_aim_at_target 0x196ae8: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 191 words, original
 * 191; both facing reads keep the vector's x in $f0 where the original has $f1 (the pattern of bfg_fire_shot and
 * bfg_eject_shell), and in the second one the two argument moves come before the y and z copies where the original
 * puts them after; one float store also comes after the call it precedes in the original; 2026-11-20: was a forced
 * match, its two register pins and two empty asms dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the flash block's float values were pinned to the
 * original's registers and its y store was kept ahead of the joint store.
 * Aims the actor at the target, or asks the target whether it can be aimed at and
 * shows a hit flash at it for the player. Written out from the disassembly; the fallback sums and the meaning of
 * the messages are inferred.
 */
#include "npc.h"
#include "gameplay.h"
#include "actor_update.h"
#include "burst.h"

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
        if (actor->attach) {
            axis = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
            x = axis->x;
        } else {
            axis = &actor->forward;
            x = axis->x;
        }
        dir.x = x;
        dir.y = axis->y;
        dir.z = axis->z;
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
        if (actor->attach) {
            axis = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
            x = axis->x;
        } else {
            axis = &actor->forward;
            x = axis->x;
        }
        to.x = x;
        to.y = axis->y;
        to.z = axis->z;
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
            at.y = y;
            colour[2] = 0x71;
            colour[1] = 0x4b;
            colour[0] = 0x11;
            colour[3] = 0xff;
            at.x = px;
            at.z = pz;
            joint.y = y;
            flash_add(0.25f, target, &at, colour);
        }
    }
}
