/* boss57_slam_shake 0x108138: UNCHECKED (match_check.py: NO MATCH, 99 words differ, ours 105 words, original 109;
 * the first actor's position pointer is read through other registers where the original reaches it through v0, and
 * the floats and stack slots after it move (the pattern of npc_distance_at_least); the root and the squared
 * distance take other float registers; 2026-11-20: was a forced match, its three register pins dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: the distance's operands go into one aligned float[8]
 * through a pinned pointer, a/b and the eye/delta share frame slots through block scopes (the hit record sits in
 * a's slot), and the root and the squared x distance are pinned to the original's float registers.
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

/* The VU0 distance as scriptent_update_common.c inlines it (verified: the words are the original's there): one
 * 16-byte-aligned float[8], the operands copied in through a pinned pointer. */
static __inline__ float slam_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

void boss57_slam_shake(Actor *boss, RwV3d *slam, RwV3d *target_pos, float radius, float damage, float shake, float falloff)
{
    {
        RwV3d a, b;
        a.x = slam->x; a.y = slam->y; a.z = slam->z;
        b.x = target_pos->x; b.y = target_pos->y; b.z = target_pos->z;
        if (slam_distance(&a, &b) < radius) {
            /* the original's hit record sits in the slot a had (both 12 bytes, a is dead here), so the
             * frame is 128 bytes and the hit is at 0(sp); a local CreatureHit gets the slot v had instead. */
            CreatureHit *hit = (CreatureHit *)&a;
            hit->type = 12; hit->joint = 0; hit->damage = (int)(damage + 0.5f);
            actor_send_message(controlled_actor, boss, MSG_HIT, (int)hit, 0);
        }
    }
    {
        RwV3d delta, eye;
        float amount;
        /* the original's float registers for the falloff squared (f5, also the quotient), the 1.0 (f4)
         * and the squared x distance (f7); no call between each value's set and its last use. */
        float fo;
        float one;
        float dx2;
        camera_eye_position(&eye, &game_camera);
        delta.x = slam->x - eye.x; delta.y = slam->y - eye.y; delta.z = slam->z - eye.z;
        fo = falloff * falloff;
        one = 1.0f;
        dx2 = delta.x * delta.x;
        fo = (dx2 + delta.z * delta.z) / fo;
        amount = shake * (one - fo);
        if (amount > 0.0f)
            camera_shake(&game_camera, amount, 0.1f, 0.5f, 1.5000001f);
    }
}
