/* boss57_slam_shake 0x108138: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the
 * distance and the camera's squared flat distance are one variable, d, and the squared distance is the result of a
 * small inline whose locals reuse the frame's slots; 15 words differed before).
 * 2026-11-20: was a forced match, its pins dropped by the owner's rule of 2026-11-19.
 * Boss 0x57's ground slam at `slam`. If
 * `target_pos` is within `radius` of it (3D), the controlled actor takes a
 * hit (message 10: damage + 0.5 truncated, type 12, joint 0) from the boss.
 * Then the camera shakes by `shake` scaled by 1 - d^2 / falloff^2, d the
 * ground-plane distance from the slam to the eye, when that is above 0
 * (verified). */
#include "creature.h"
#include "camera.h"
#include "sound.h"
#include "creature_update.h"

/* The VU0 distance between two points, through copies of both and two 16-byte blocks (u_long128) filled through
 * one float pointer to the first: the second point goes in at p[4], which is the block vb, as GCC places it right
 * after va (verified: our words up to the distance's result are the original's, the stores at +16 to +24 and the
 * second lqc2 from the same slot included). */
static __inline__ float point_distance(RwV3d *pa, RwV3d *pb)
{
    RwV3d a, b;
    u_long128 va, vb;
    float *p;
    float r;

    a.x = pa->x; a.y = pa->y; a.z = pa->z;
    b.x = pb->x; b.y = pb->y; b.z = pb->z;
    p = (float *)&va;
    p[0] = a.x; p[1] = a.y; p[2] = a.z;
    p[4] = b.x; p[5] = b.y; p[6] = b.z;
    VU0_DISTANCE_T8_ASM(r, p, (float *)&vb);
    return r;
}

/* Sends `to` a hit (message 10) of the given type, joint and damage. */
static __inline__ void send_hit(Actor *to, Actor *from, int type, int joint, int damage)
{
    CreatureHit hit;

    hit.type = type;
    hit.joint = joint;
    hit.damage = damage;
    actor_send_message(to, from, MSG_HIT, (int)&hit, 0);
}

/* The square of the flat (x, z) distance from the game camera's eye to `point`. */
static __inline__ float eye_flat_distance2(RwV3d *point)
{
    RwV3d delta, eye;

    camera_eye_position(&eye, &game_camera);
    delta.x = point->x - eye.x; delta.y = point->y - eye.y; delta.z = point->z - eye.z;
    return delta.x * delta.x + delta.z * delta.z;
}

void boss57_slam_shake(Actor *boss, RwV3d *slam, RwV3d *target_pos, float radius, float damage, float shake, float falloff)
{
    float d;
    float amount;

    d = point_distance(slam, target_pos);
    if (d < radius)
        send_hit(controlled_actor, boss, 12, 0, (int)(damage + 0.5f));
    d = eye_flat_distance2(slam);
    amount = shake * (1.0f - d / (falloff * falloff));
    if (amount > 0.0f)
        camera_shake(&game_camera, amount, 0.1f, 0.5f, 1.5000001f);
}
