/* weapon_shot_trail 0x146230: the visible trail of a shot from the muzzle (or `from`) to `end`, by the weapon's mode_flags: 0x100 a beam (made once, then moved) and a flash at the end, 0x400 a row of smoke streaks along the shot, otherwise (every third shot) a spark streak. Weapons with neither bit leave nothing. `point`, when given, is the hit position for the flash (inferred). */
#include "weapon.h"
#include "camera.h"
#include "fx.h"
#include "sound.h"
#include "system.h"

void explosion_spawn(float radius, float f13, float f14, RwV3d *pos, int a1, RwV3d *v1, RwV3d *v2,
                     unsigned int colour_a, unsigned int colour_b, RwV3d *v3, int t3, int s0) AT(0x1d6870);
void shot_smoke_streak(float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                       RwV3d *position, RwV3d *back, unsigned char *colour, RwV3d *scaled);   /* 0x1df3f8 */

/* The unit vector of *v on VU0, as the camera functions do (verified). */
static void normalize_vu0(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

/* The length of *v on VU0 (vsqrt), as the original does (verified). */
static float length_vu0(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r), "+m"(t) : : "$8");
    return r;
}

void weapon_shot_trail(Weapon *weapon, RwV3d *end, RwV3d *from, RwV3d *point)
{
    RwV3d muzzle, d;
    unsigned char col[4] __attribute__((aligned(4)));
    unsigned int flags = weapon->mode_flags;

    if (!(flags & 0x104))
        return;
    if (from) {
        muzzle = *from;
    } else {
        if (!weapon_muzzle_position(weapon, &muzzle))
            return;
        flags = weapon->mode_flags;
    }
    col[0] = weapon->tint >> 16;
    col[1] = weapon->tint >> 8;
    col[2] = weapon->tint;
    col[3] = 0xff;

    if (flags & 0x100) {
        unsigned char col_a[4] __attribute__((aligned(4)));
        unsigned char col_b[4] __attribute__((aligned(4)));
        RwV3d step, dir, mid, tail, hit_copy, a, b;
        RwV3d beam_start, beam_end;

        col_a[0] = col_b[0] = col[0];
        col_a[1] = col_b[1] = col[1];
        col_a[2] = col_b[2] = col[2];
        col_a[3] = 0xff;
        col_b[3] = 0;
        if (weapon_beam_suspended) {
            RwV3d eye;

            camera_eye_position(&eye, &game_camera);
            muzzle.x = eye.x;
            muzzle.z = eye.z;
            muzzle.y = eye.y - 0.1f;
        }
        hit_copy = *end;
        dir.x = muzzle.x - end->x;
        dir.y = muzzle.y - end->y;
        dir.z = muzzle.z - end->z;
        normalize_vu0(&dir);
        step.x = dir.x * 0.1f;
        step.y = dir.y * 0.1f;
        step.z = dir.z * 0.1f;
        if (weapon->beam == 0 || weapon_beam_suspended != 0) {
            beam_start = muzzle;
            beam_end = hit_copy;
            weapon->beam = beam_create(&beam_start, &beam_end, *(unsigned int *)col_a, 1,
                                       0.025f, 0.025f, 0.05f, 0.2f, -255.0f) + 1;
        } else {
            beam_set_endpoints(weapon->beam - 1, &muzzle, end, 1);
        }
        if (point)
            dir = *point;
        mid = *end;
        tail = step;
        a = step;
        b = dir;
        explosion_spawn(0.5f, 1.0f, 1.0f, &mid, 3, &tail, &a,
                        *(unsigned int *)col_a, *(unsigned int *)col_b, &b, 0, 0);
        return;
    }
    if (flags & 0x400) {
        RwV3d two_n, neg, pos;
        float len;
        int count, i;

        d.x = end->x - muzzle.x;
        d.y = end->y - muzzle.y;
        d.z = end->z - muzzle.z;
        len = fpu_sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        count = (int)((len - 1.0f) / 2.0f);
        normalize_vu0(&d);
        two_n.x = d.x + d.x;
        two_n.y = d.y + d.y;
        two_n.z = d.z + d.z;
        neg.x = -two_n.x;
        neg.y = -two_n.y;
        neg.z = -two_n.z;
        pos.x = muzzle.x + two_n.x;
        pos.y = muzzle.y + two_n.y;
        pos.z = muzzle.z + two_n.z;
        col[3] = 0x80;
        for (i = 0; i < count; i++) {
            shot_smoke_streak(0.1f, 3.0f, (float)i * 0.1f, 1.5f, -42.666668f, 0.25f, 0.25f,
                              &pos, &neg, col, 0);
            pos.x += two_n.x;
            pos.y += two_n.y;
            pos.z += two_n.z;
        }
        return;
    }
    if (weapon->field_238 % 3 != 0)
        return;
    {
        float len;

        d.x = end->x - muzzle.x;
        d.y = end->y - muzzle.y;
        d.z = end->z - muzzle.z;
        len = length_vu0(&d) / 40.0f;
        d.x = d.x / len;
        d.y = d.y / len;
        d.z = d.z / len;
        impact_spark_streak_add(&muzzle, &d, col, 1, 0, len, 0.0f);
    }
}
