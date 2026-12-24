/* bfg_glow 0x1059a0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since it uses
 * actor_joint_world_position's vector helpers, and the effects' vectors sit in blocks of their own, and it is built
 * as C++).
 * The two effect blocks share one frame_set_matrix call (verified: the words). Keeps the BFG's looping glow effects
 * on its model bones: poses the model (the actor's matrix, or its attached point's, through the model's joint
 * matrix, set on the clump's frame), then keeps the glow effect (+0x90 of the data) on bone 3, sized 0.1 + 0.6 x
 * charge, starting it when it has none; and while the overcharge is above 0 keeps the overcharge glow (+0x98) on
 * bone 2, sized by the overcharge, else stops it (verified: disassembly; roles inferred). */
#define BUILT_AS_CXX
#include "bfg.h"
#include "item.h"
#include "joint_pose.h"
#include "light.h"
#include "attach.h"
#include "renderware.h"


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    float x = k * v->x, y = k * v->y, z = k * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x, y = a->y + b->y, z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void v3_rotate(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_copy(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void v3_transform(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_add(&sum3, &sum2, &m->pos);
    v3_copy(o, &sum3);
}

/* r = the rows of a through b: three turned rows and the moved position row. */
static __inline__ void pose_compose(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    { v3_rotate(&r->right, &a->right, b); }
    { v3_rotate(&r->up, &a->up, b); }
    { v3_rotate(&r->at, &a->at, b); }
    { v3_transform(&r->pos, &a->pos, b); }
}

/* The same, then RenderWare's update of the matrix's flags. */
static __inline__ void compose_and_update(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    pose_compose(r, a, b);
    RwMatrixUpdate(r);
}

/* A matrix copied 64 bits at a time (verified: the copy's ld and sd). */
typedef struct { long words[8]; } __attribute__((aligned(16))) AlignedMatrix;

void bfg_glow(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (effect_container) {
        void *frame;

        {
            RwMatrix pose;
            AlignedMatrix place;
            RwMatrix turned;

            place = *(AlignedMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right);
            matrix_copy(&turned, (RwMatrix *)&place);
            if (actor->model != 0) {
                compose_and_update(&pose, (RwMatrix *)(model_records + actor->model)->frame, &turned);
            } else {
                frame_copy_matrix(&pose, &turned);
            }
            {
                void *clump = actor->anim->clump;

                RwFrameTransform(((void **)clump)[1], &pose, 0);
                anim_reset_skins(clump);
            }
        }
        frame = anim_find_frame_by_id(actor->anim, 3);
        if (frame) {
            PaddedVec at;

            frame_world_position(frame, &at.v);
            if (d->glow_effect == -1) {
                d->glow_effect = effect_start(actor, effect_container->bfg_glow_effect, &at.v, 0, 0.1f, 0);
            } else {
                int handle = d->glow_effect;
                RwMatrix m;

                frame_set_matrix((RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right), &m);
                m.pos = at.v;
                RwMatrixUpdate(&m);
                effect_set_matrix(handle, &m);
                effect_set_scale(handle, d->charge * 0.6f + 0.1f);
            }
        }
        if (d->overcharge > 0.0f) {
            frame = anim_find_frame_by_id(actor->anim, 2);
            if (frame) {
                PaddedVec at;

                frame_world_position(frame, &at.v);
                if (d->overcharge_effect == -1) {
                    if (effect_container)
                        d->overcharge_effect = effect_start(actor, effect_container->bfg_glow_effect, &at.v, 0, 0.1f, 0);
                } else {
                    int handle = d->overcharge_effect;
                    RwMatrix m;

                    frame_set_matrix((RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right), &m);
                    m.pos = at.v;
                    RwMatrixUpdate(&m);
                    effect_set_matrix(handle, &m);
                    effect_set_scale(handle, d->overcharge);
                }
            }
        } else if (d->overcharge_effect >= 0) {
            effect_stop(d->overcharge_effect, 1);
            d->overcharge_effect = -1;
        }
    }
}
