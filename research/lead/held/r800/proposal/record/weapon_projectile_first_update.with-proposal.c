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

OWN(0x40f8d4, unsigned int ammo_last_tint);


#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* Stays here: only lays out this function's 16-byte stack slots (a vector and a word each). */
typedef struct Slot { RwV3d v; float pad; } Slot;

/* Normalise `vec` in the aligned scratch `slot` on VU0, as ammo_homing_move does: the copy in goes through
 * two views of the scratch pointer (x through slot, y and z through t), which is what the original's stores and
 * its first store folded to the stack look like. */
static inline void unit_vector(RwV3d *vec, RwV3d *slot)
{
    RwV3d *t = slot;

    __asm__("" : "=&r"(t) : "0"(t));   /* nudge: the address in a register, as the original's stores and lqc2 use */
    slot->x = vec->x;
    t->y = vec->y;
    t->z = vec->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(t) : "memory");
    vec->x = slot->x;
    vec->y = t->y;
    vec->z = t->z;
}

void weapon_projectile_first_update(Actor *a)
{
    register AmmoRecord *r asm("$16") = &((Ammo *)a)->r;   /* nudge: the original keeps the record in s0 */
    Slot S[5] __attribute__((aligned(16)));   /* the first five 16-byte slots; the original's locals start 16 bytes up */
    RwRGBA colour;                        /* its 4 bytes sit in a slot of their own, 16 bytes up from S[4] */
    Slot N[3] __attribute__((aligned(16)));   /* the two normalise scratch vectors and one more */
    RwV3d *p;
    float f20;
    unsigned int flags;
    int type = r->type;

    switch (type) {
    case 114: {
        unsigned int t = r->tint;

        if (t != ammo_last_tint) {
            int red = (t >> 16) & 0xff, green = (t & 0xff00) >> 8, blue = t & 0xff;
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
                    colours = *(unsigned char **)((char *)geometry + 0x30);
                    if (colours) {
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
        break;
    }
    case 120:
    case 133: {
        float length = AMMO_WORD88(r);
        RwV3d *q;

        f20 = r->f58 < length ? r->f58 : length;
        p = POSITION(a);
        q = &S[0].v;
        q->x = p->x;
        q->y = p->y;
        q->z = p->z;
        if (a->attach)
            p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
        else
            p = &a->forward;
        S[3].v.x = p->x;
        S[3].v.y = p->y;
        S[3].v.z = p->z;
        S[2].v.x = f20 * S[3].v.x;
        S[2].v.y = f20 * S[3].v.y;
        S[2].v.z = f20 * S[3].v.z;
        S[1].v.x = q->x - S[2].v.x;
        S[1].v.y = q->y - S[2].v.y;
        S[1].v.z = q->z - S[2].v.z;
        ((unsigned char *)&S[2])[2] = ((unsigned char *)&r->tint)[0];
        ((unsigned char *)&S[2])[1] = ((unsigned char *)&r->tint)[1];
        ((unsigned char *)&S[2])[0] = r->tint >> 16;
        ((unsigned char *)&S[2])[3] = 255;
        colour = *(RwRGBA *)&S[2];
        S[3].v.x = q->x;
        S[3].v.y = q->y;
        S[3].v.z = q->z;
        S[4].v.x = S[1].v.x;
        S[4].v.y = S[1].v.y;
        S[4].v.z = S[1].v.z;
        r->beam = beam_create(&S[3].v, &S[4].v, colour, 1,
                              r->f5c * 0.25f, r->f5c * 0.25f, r->f5c, 0.20000000298023224f, -255.0f) + 1;
        break;
    }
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
    if (r->homing_target) {
        char *rec;
        float d_a, d_b;
        RwV3d *q;

        AMMO_ACTOR_0X270(a) = 0;
        p = POSITION(a);
        q = &S[0].v;
        q->x = p->x;
        q->y = p->y;
        q->z = p->z;
        p = r->homing_target->attach ? actor_target_position(r->homing_target->attach) : &r->homing_target->pos;
        S[1].v.x = p->x;
        S[1].v.y = p->y;
        S[1].v.z = p->z;
        if (a->attach)
            p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
        else
            p = &a->forward;
        S[2].v.x = p->x;
        S[2].v.y = p->y;
        S[2].v.z = p->z;
        rec = (char *)r->homing_target + 0x168;
        tangent_points_to_circle_xz(&S[0].v, &S[1].v, &S[3].v, &S[4].v, *(float *)(rec + 0x14));
        N[2].v.x = S[3].v.x - q->x;
        N[2].v.y = S[3].v.y - q->y;
        N[2].v.z = S[3].v.z - q->z;
        N[0].v.x = N[2].v.x;
        N[0].v.y = N[2].v.y;
        N[0].v.z = N[2].v.z;
        unit_vector(&N[0].v, &N[2].v);
        N[2].v.x = S[4].v.x - q->x;
        N[2].v.y = S[4].v.y - q->y;
        N[2].v.z = S[4].v.z - q->z;
        N[1].v.x = N[2].v.x;
        N[1].v.y = N[2].v.y;
        N[1].v.z = N[2].v.z;
        unit_vector(&N[1].v, &N[2].v);
        d_a = S[2].v.x * N[2].v.x + S[2].v.y * N[2].v.y + S[2].v.z * N[2].v.z;
        d_b = S[2].v.x * N[0].v.x + S[2].v.y * N[0].v.y + S[2].v.z * N[0].v.z;
        if (d_a < d_b) {
            q = &AMMO_AIM_POINT(a);
            q->x = S[3].v.x;
            q->y = S[3].v.y;
            q->z = S[3].v.z;
        } else {
            q = &AMMO_AIM_POINT(a);
            q->x = S[4].v.x;
            q->y = S[4].v.y;
            q->z = S[4].v.z;
        }
        AMMO_AIM_POINT(a).y = S[1].v.y + (*(float *)(rec + 0x1c) + *(float *)(rec + 0x20)) * 0.5f;
    } else {
        r->flags &= ~0x1000;
    }
}
