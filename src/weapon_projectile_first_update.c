/* weapon_projectile_first_update 0x14d758: the set-up of a projectile on
 * its first update (verified from the disassembly; roles inferred from the
 * port's notes). Type 114 paints its model's vertex colours with the
 * doubled tint once per tint (and halves the velocity with a blast);
 * types 120 and 133 open a beam from the place back along the facing;
 * flag 0x800 gives the model the material effect, 0x4000 starts clip 104,
 * and 0x1000 picks the tangent point of the homing target's circle nearer
 * the facing. */
#include "ammo.h"
#include "attach.h"
#include "fx.h"
#include "gameplay.h"
#include "model.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f8d4, unsigned int ammo_last_tint);


#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* Stays here: only lays out this function's 16-byte stack slots (a vector and a word each). */
typedef struct Slot { RwV3d v; float pad; } Slot;

/* normalise a slot in place on VU0 (as ammo_init does) */
#define NORMALISE(s) \
    __asm__ __volatile__( \
        "lqc2 $vf5, %0\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, %0" \
        : "=m"(s) : "0"(s))

void weapon_projectile_first_update(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;
    Slot S[10] __attribute__((aligned(16)));   /* 16-byte slots; the original's locals start 16 bytes up */
    RwV3d *p;
    float f20;
    unsigned int flags;
    int type = r->type;

    if (type == 114) {
        unsigned int t = r->tint;

        if (t != ammo_last_tint) {
            unsigned int red = (t >> 16) & 0xff, green = (t & 0xff00) >> 8, blue = t & 0xff;
            int s4 = 255, s3 = 255, s1 = 255;
            void *geometry;
            int count;

            if (!(126 < blue)) s4 = blue << 1;
            if (!(126 < green)) s3 = green << 1;
            if (!(126 < red)) s1 = red << 1;
            if (a->anim) {
                if (model_mesh_arrays(a->anim->clump, &geometry, &count, 0, 0, 0, 0, 0, 0, 0)) {
                    unsigned char *colours;
                    int i;

                    RpGeometryLock(geometry, 8);
                    colours = (unsigned char *)((RpGeometry *)geometry)->preLitLum;
                    if (colours && count > 0) {
                        for (i = 0; i < count; i++) {
                            colours[0] = s4;
                            colours[1] = s3;
                            colours[2] = s1;
                            colours += 4;
                        }
                    }
                    RpGeometryUnlock(geometry);
                }
            }
            ammo_last_tint = r->tint;
        }
        if (0.0f < r->f30) {
            r->velocity.x = r->velocity.x * 0.5f;
            r->velocity.y = r->velocity.y * 0.5f;
            r->velocity.z = r->velocity.z * 0.5f;
        }
    } else if (type == 120 || type == 133) {
        float length = AMMO_WORD88(r);

        f20 = r->f58 < length ? r->f58 : length;
        p = POSITION(a);
        S[1].v = *p;
        if (a->attach)
            p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
        else
            p = &a->forward;
        S[4].v = *p;
        S[3].v.x = f20 * S[4].v.x;
        S[3].v.y = f20 * S[4].v.y;
        S[3].v.z = f20 * S[4].v.z;
        S[2].v.x = S[1].v.x - S[3].v.x;
        S[2].v.y = S[1].v.y - S[3].v.y;
        S[2].v.z = S[1].v.z - S[3].v.z;
        {
            unsigned char *c = (unsigned char *)&S[3];

            c[2] = r->tint & 0xff;
            c[1] = (r->tint >> 8) & 0xff;
            c[0] = r->tint >> 16;
            c[3] = 255;
        }
        S[4].v = S[1].v;
        S[5].v = S[2].v;
        r->beam = beam_create(&S[4].v, &S[5].v, *(unsigned int *)&S[3], 1,
                              r->f5c * 0.25f, r->f5c * 0.25f, r->f5c, 0.20000000298023224f, -255.0f) + 1;
    }

    flags = r->flags;
    if (flags & 0x800) {
        if (a->anim && a->anim->clump) {
            actor_fx_pipeline_set(a->anim->clump, r->f50, 0x80808080);
            a->fx_mode = 2;
            flags = r->flags;
        }
    }
    if (flags & 0x4000) {
        if (anim_clip_lookup(104, a->anim->group)) {
            actor_start_clip(a, 104, 2);
            flags = r->flags;
        }
    }
    if (!(flags & 0x1000))
        return;
    weapon_nearest_target(a);
    if (!r->homing_target) {
        r->flags &= ~0x1000;
        return;
    }
    AMMO_ACTOR_0X270(a) = 0;
    {
        Actor *t = r->homing_target;
        char *rec;
        float d_a, d_b;

        p = POSITION(a);
        S[0].v = *p;
        p = t->attach ? actor_target_position(t->attach) : &t->pos;
        S[1].v = *p;
        if (a->attach)
            p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
        else
            p = &a->forward;
        S[2].v = *p;
        rec = (char *)r->homing_target + 0x168;
        tangent_points_to_circle_xz(&S[0].v, &S[1].v, &S[3].v, &S[4].v, *(float *)(rec + 0x14));
        S[8].v.x = S[3].v.x - S[0].v.x;
        S[8].v.y = S[3].v.y - S[0].v.y;
        S[8].v.z = S[3].v.z - S[0].v.z;
        S[6].v = S[8].v;
        NORMALISE(S[8]);
        S[6].v = S[8].v;
        S[8].v.x = S[4].v.x - S[0].v.x;
        S[8].v.y = S[4].v.y - S[0].v.y;
        S[8].v.z = S[4].v.z - S[0].v.z;
        S[7].v = S[8].v;
        NORMALISE(S[8]);
        S[7].v = S[8].v;
        d_a = S[2].v.x * S[8].v.x + S[2].v.y * S[8].v.y + S[2].v.z * S[8].v.z;
        d_b = S[2].v.x * S[6].v.x + S[2].v.y * S[6].v.y + S[2].v.z * S[6].v.z;
        if (d_a < d_b)
            AMMO_AIM_POINT(a) = S[3].v;
        else
            AMMO_AIM_POINT(a) = S[4].v;
        AMMO_AIM_POINT(a).y = S[1].v.y + (*(float *)(rec + 0x20) + *(float *)(rec + 0x1c)) * 0.5f;
    }
}
