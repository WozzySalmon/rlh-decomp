/* boss_hit_message 0x10c5d0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the VU0 unit
 * vector works in place on an aligned temporary (as weapon_fire_shot), a switch on the message with the 110 case
 * written as if (phase == 0) {...} return 0, and the three differences held in locals before they are stored).
 * The hit handler of an invulnerable boss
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

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

int boss_hit_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply)
{
    RwV3d joint_pos, dir, *p;
    RwV3d n __attribute__((aligned(16)));   /* the VU0 temporary, then the negated direction */
    RwV3d *pn;
    int joint;
    float dx, dy, dz;
    char *d = ACTOR_DATA(creature);

    switch (message) {
    case MSG_HIT:
        if (*(int *)(d + 240) != 0)
            return 0;
        joint = ((CreatureHit *)data)->joint;
        if (joint == 0)
            joint = 0x447;
        if (!actor_joint_world_position((Actor *)creature, joint, &joint_pos))
            actor_send_message((Actor *)creature, sender, MSG_AIM_POINT, (int)&joint_pos, 0);
        p = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        dx = p->x - joint_pos.x;
        dy = p->y - joint_pos.y;
        dz = p->z - joint_pos.z;
        dir.x = dx;
        dir.y = dy;
        dir.z = dz;
        n.x = dir.x;
        pn = &n;
        pn->y = dir.y;
        pn->z = dir.z;
        unit_vector(pn);
        dir.x = n.x;
        dir.y = pn->y;
        dir.z = pn->z;
        n.x = -dir.x;
        n.y = -dir.y;
        n.z = -dir.z;
        impact_sparks(&joint_pos, 3, 8, 0, &dir, &n, 0, 2.0f, 4.905f);
        return 1;
    case MSG_CAN_TURN:
        if (*(int *)(d + 240) == 0) {
            *(int *)data = 0;
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}
