/* boss_hit_message 0x10c5d0: the hit handler of an invulnerable boss
 * (stage and reply unused). While Creature.boss_phase is 0: message 10
 * (a CreatureHit) finds the struck joint's world position (0x447 when the
 * hit names none; the creature's own message 126 answers when the joint is
 * missing), and sprays 3 impact sparks there (life 8, speed 2.0, gravity
 * 4.905) along the unit direction from that point to the sender, reflected
 * about its negation; returns 1. Message 110 stores 0 in the data word
 * (damage 0) and returns 1. Anything else, or a nonzero phase: 0
 * (verified). */
#include "creature_update.h"
#include "camera_actor.h"
#include "fx.h"

int boss_hit_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply)
{
    RwV3d joint_pos, dir, away, *p;
    int joint;

    if (message == 10) {
        if (creature->boss_phase != 0)
            return 0;
        joint = ((CreatureHit *)data)->joint;
        if (joint == 0)
            joint = 0x447;
        if (!actor_joint_world_position((Actor *)creature, joint, &joint_pos))
            actor_send_message((Actor *)creature, sender, 126, (int)&joint_pos, 0);
        p = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        dir.x = p->x - joint_pos.x;
        dir.y = p->y - joint_pos.y;
        dir.z = p->z - joint_pos.z;
        camera_vu0_normalize(&dir);
        away.x = -dir.x;
        away.y = -dir.y;
        away.z = -dir.z;
        impact_sparks(&joint_pos, 3, 8, 0, &dir, &away, 0, 2.0f, 4.905f);
        return 1;
    }
    if (message == 110) {
        if (creature->boss_phase != 0)
            return 0;
        *(int *)data = 0;
        return 1;
    }
    return 0;
}
