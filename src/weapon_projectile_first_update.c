/* weapon_projectile_first_update 0x14d758: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since
 * its frame is scoped 16-byte vectors moved by whole-vector inline helpers, each beam end goes to beam_create with
 * its width, and it is built as C++).
 * The set-up of a projectile on its first update (verified from the disassembly; roles inferred from the port's
 * notes). Type 114 paints its model's vertex colours with the doubled tint once per tint (and halves the velocity
 * with a blast); types 120 and 133 open a beam from the place back along the facing; flag 0x800 gives the model the
 * material effect, 0x4000 starts clip 104, and 0x1000 picks the tangent point of the homing target's circle nearer
 * the facing. */
#define BUILT_AS_CXX
#include "ammo.h"
#include "attach.h"
#include "fx.h"
#include "gameplay.h"
#include "model.h"
#include "maths.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f8d4, unsigned int ammo_last_tint);


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* o = a - b, worked out in a vector of its own. */
static __inline__ void set_sub(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d r;

    sub_vec3(&r, a, b);
    copy_vec3(o, &r);
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float min_float(float a, float b)
{
    return a < b ? a : b;
}

static __inline__ PaddedVec sub_of(RwV3d *a, RwV3d *b)
{
    PaddedVec r;

    sub_vec3(&r.v, a, b);
    return r;
}

void weapon_projectile_first_update(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;

    switch (r->type) {
    case 114: {
        unsigned int t = r->tint;

        if (t != ammo_last_tint) {
            int red = (t >> 16) & 0xff, green = (t & 0xff00) >> 8, blue = t & 0xff;
            void *geometry;
            int count;

            blue = blue > 126 ? 255 : blue * 2;
            green = green > 126 ? 255 : green * 2;
            red = red > 126 ? 255 : red * 2;
            if (a->anim) {
                if (model_mesh_arrays(a->anim->clump, &geometry, &count, 0, 0, 0, 0, 0, 0, 0)) {
                    unsigned char *colours;
                    int i;

                    RpGeometryLock(geometry, 8);
                    colours = (unsigned char *)((RpGeometry *)geometry)->preLitLum;
                    if (colours) {
                        for (i = 0; i < count; i++) {
                            colours[0] = blue;
                            colours[1] = green;
                            colours[2] = red;
                            colours += 4;
                        }
                    }
                    RpGeometryUnlock(geometry);
                }
            }
            ammo_last_tint = r->tint;
        }
        if (0.0f < r->f30) {
            float x = r->velocity.x * 0.5f;
            float y = r->velocity.y * 0.5f;
            float z = r->velocity.z * 0.5f;

            r->velocity.x = x;
            r->velocity.y = y;
            r->velocity.z = z;
        }
        break;
    }
    case 120:
    case 133: {
        PaddedVec from;
        PaddedVec to;
        float length = r->f58 < AMMO_WORD88(r) ? r->f58 : AMMO_WORD88(r);
        RwV3d *place = a->attach ? actor_target_position(a->attach) : &a->pos;
        RwV3d *start = &from.v;

        copy_vec3(start, place);
        {
            PaddedVec d;
            PaddedVec f;

            if (a->attach)
                copy_vec3(&f.v, &((RwMatrix *)path_point_position(a->attach))->at);
            else
                copy_vec3(&f.v, &a->forward);
            scale_vec3(&d.v, &f.v, length);
            sub_vec3(&to.v, start, &d.v);
        }
        {
            RwRGBA colour;
            PaddedVec p;
            PaddedVec q;

            colour.blue = r->tint;
            colour.green = (r->tint & 0xff00) >> 8;
            colour.red = r->tint >> 16;
            colour.alpha = 255;
            copy_vec3(&p.v, &from.v);
            copy_vec3(&q.v, &to.v);
            r->beam = beam_create(&p.v, r->f5c * 0.25f, &q.v, r->f5c * 0.25f, colour, r->f5c, 1, 0.2f, -255.0f) + 1;
        }
        break;
    }
    }

    if (r->flags & 0x800) {
        if (a->anim && a->anim->clump) {
            actor_fx_pipeline_set(a->anim->clump, r->f50, 0x80808080);
            *(void **)&a->fx_mode = (void *)2;   /* stored as a pointer: the original reads the flags before this store (verified order) */
        }
    }
    if (r->flags & 0x4000) {
        if (anim_clip_lookup(104, a->anim->group)) {
            actor_start_clip(a, 104, 2);
        }
    }
    if (!(r->flags & 0x1000))
        return;
    weapon_nearest_target(a);
    if (r->homing_target) {
        AMMO_ACTOR_0X270(a) = 0;
        {
            PaddedVec here;
            PaddedVec there;
            PaddedVec facing;
            PaddedVec left;
            PaddedVec right;
            PaddedVec to_left;
            PaddedVec to_right;
            char *rec;
            float left_dot;
            float right_dot;

            copy_vec3(&here.v, a->attach ? actor_target_position(a->attach) : &a->pos);
            copy_vec3(&there.v, r->homing_target->attach ? actor_target_position(r->homing_target->attach) : &r->homing_target->pos);
            if (a->attach)
                copy_vec3(&facing.v, &((RwMatrix *)path_point_position(a->attach))->at);
            else
                copy_vec3(&facing.v, &a->forward);
            rec = ACTOR_DATA(r->homing_target);
            tangent_points_to_circle_xz(&here.v, &there.v, &left.v, &right.v, *(float *)(rec + 0x14));
            set_sub(&to_left.v, &left.v, &here.v);
            vec3_normalize_inline(&to_left.v);
            set_sub(&to_right.v, &right.v, &here.v);
            vec3_normalize_inline(&to_right.v);
            left_dot = dot_vec3(&facing.v, &to_left.v);
            right_dot = dot_vec3(&facing.v, &to_right.v);
            if (right_dot < left_dot)
                copy_vec3(&AMMO_AIM_POINT(a), &left.v);
            else
                copy_vec3(&AMMO_AIM_POINT(a), &right.v);
            AMMO_AIM_POINT(a).y = there.v.y + (*(float *)(rec + 0x20) + *(float *)(rec + 0x1c)) * 0.5f;
        }
    } else {
        r->flags &= ~0x1000;
    }
}
