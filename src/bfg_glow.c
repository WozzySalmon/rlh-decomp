/* bfg_glow 0x1059a0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the two effect blocks
 * share one frame_set_matrix call and the position row's component loads, products and stores use the original's
 * float registers).
 * Keeps the BFG's looping glow effects on its model bones: poses the model (the actor's matrix, or its attached
 * point's, through the model's joint matrix, set on the clump's frame), then keeps the glow effect (+0x90 of the data)
 * on bone 3, sized 0.1 + 0.6 x charge, starting it when it has none; and while the overcharge is above 0 keeps the
 * overcharge glow (+0x98) on bone 2, sized by the overcharge, else stops it (verified: disassembly; roles inferred).
 * Behaviour fix verified from the original's words: the effect matrix is built at sp+16 (over the pose and the
 * copy, both dead by then), not from the composed pose. `addiu s0,sp,16` at 0x105df4 and 0x105df8,
 * `frame_set_matrix` at 0x105e00, the bone-position copy at
 * 0x105e08..0x105e1c, `RwMatrixUpdate` at 0x105e20 and `effect_set_matrix` at 0x105e2c all use that pointer.
 * The compose follows include/joint_pose.h, staged here in this file so its other two users keep their code:
 * five 16-byte rotation temporaries are shared by three rows and six more hold the position row's stages.
 */
#include "bfg.h"
#include "item.h"
#include "joint_pose.h"
#include "light.h"
#include "attach.h"
#include "renderware.h"


static __inline__ void bfg_scaled_copy(RwV3d *d, RwV3d *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void bfg_vec_sum(RwV3d *d, RwV3d *a, RwV3d *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void bfg_pos_s1(RwV3d *d, RwV3d *s, float kk)
{
    register float k asm("$f0");  /* nudge: the last two position rows use f0 as their scalar */
    /* nudge: the pinned component registers are the original's for this row. */
    register float zc asm("$f1");
    register float xc asm("$f3");
    register float yc asm("$f8");
    k = kk;
    xc = s->x;
    yc = s->y;
    zc = s->z;
    d->x = k * xc;
    d->y = k * yc;
    d->z = k * zc;
}

static __inline__ void bfg_pos_s2(RwV3d *d, RwV3d *s, float kk)
{
    register float k asm("$f0");  /* nudge: the last two position rows use f0 as their scalar */
    register float xc asm("$f6");
    register float zc asm("$f7");
    register float yc asm("$f9");
    k = kk;
    xc = s->x;
    yc = s->y;
    zc = s->z;
    d->x = k * xc;
    d->y = k * yc;
    d->z = k * zc;
}

static __inline__ void bfg_pos_a0(RwV3d *d, RwV3d *a, RwV3d *b)
{
    d->z = a->z + b->z;
    d->x = a->x + b->x;
    d->y = a->y + b->y;
}

static __inline__ void bfg_pos_a1(RwV3d *d, RwV3d *a, RwV3d *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

/* The staged compose of joint_pose.h, written here so the other files keep their words. */
static __inline__ void bfg_compose(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    RwV3d res, sum, t0, t1, t2;
    RwV3d pres, psum2, psum, p0, p1, p2;
    RwV3d *r0 = &r->right;
    RwV3d *r1 = &r->up;
    RwV3d *r2 = &r->at;
    RwV3d *r3 = &r->pos;
    RwV3d *ar0 = &a->right;
    RwV3d *ar1 = &a->up;
    RwV3d *ar2 = &a->at;
    RwV3d *ar3 = &a->pos;
    /* nudge: the first position row's products and scalars keep the original's float registers. */
    register float prx asm("$f4");
    register float pry asm("$f5");
    register float prz asm("$f0");
    register float k1 asm("$f2");
    register float k2 asm("$f0");
    bfg_scaled_copy(&t0, &b->right, ar0->x);
    bfg_scaled_copy(&t1, &b->up, ar0->y);
    bfg_vec_sum(&sum, &t0, &t1);
    bfg_scaled_copy(&t2, &b->at, ar0->z);
    bfg_vec_sum(&res, &sum, &t2);
    r0->x = res.x;
    r0->y = res.y;
    r0->z = res.z;

    bfg_scaled_copy(&t0, &b->right, ar1->x);
    bfg_scaled_copy(&t1, &b->up, ar1->y);
    bfg_vec_sum(&sum, &t0, &t1);
    bfg_scaled_copy(&t2, &b->at, ar1->z);
    bfg_vec_sum(&res, &sum, &t2);
    r1->x = res.x;
    r1->y = res.y;
    r1->z = res.z;

    bfg_scaled_copy(&t0, &b->right, ar2->x);
    bfg_scaled_copy(&t1, &b->up, ar2->y);
    bfg_vec_sum(&sum, &t0, &t1);
    bfg_scaled_copy(&t2, &b->at, ar2->z);
    bfg_vec_sum(&res, &sum, &t2);
    r2->x = res.x;
    r2->y = res.y;
    r2->z = res.z;

    k1 = ar3->x;
    prx = b->right.x;
    pry = b->right.y;
    prz = b->right.z;
    prx = k1 * prx;
    p0.x = prx;
    pry = k1 * pry;
    p0.y = pry;
    {
        float pz = k1 * prz;
        p0.z = pz;
    }
    k2 = ar3->y;
    bfg_pos_s1(&p1, &b->up, k2);
    bfg_pos_a0(&psum, &p0, &p1);
    k2 = ar3->z;
    bfg_pos_s2(&p2, &b->at, k2);
    bfg_pos_a1(&psum2, &psum, &p2);
    pres.x = psum2.x + b->pos.x;
    pres.y = psum2.y + b->pos.y;
    pres.z = psum2.z + b->pos.z;
    r3->x = pres.x;
    r3->y = pres.y;
    r3->z = pres.z;
}

void bfg_glow(Actor *actor)
{
    BfgData *d = BFG(actor);
    /* The pose and the effect's matrix share the frame's first 128 bytes with the copy of the source matrix, as the original's do (verified: the
     * effect matrix at sp+16, the bone position at sp+0, words 0x105df4..0x105e2c): the effect blocks run after
     * the pose's and the copy's last use. */
    union {
        struct { RwMatrix pose; BfgAlignedMatrix copy; } first;
        struct { RwV3d pos; float pad; RwMatrix mat; } effect;
    } u;
    RwMatrix matrix;
    BfgAlignedMatrix *src;
    void *frame;
    void *clump;
    int handle;

    if (effect_container) {
        if (actor->attach)
            src = (BfgAlignedMatrix *)path_point_position(actor->attach);
        else
            src = (BfgAlignedMatrix *)&actor->right;
        u.first.copy = *src;
        matrix_copy(&matrix, &u.first.copy.matrix);
        if (actor->model) {
            bfg_compose(&u.first.pose, (RwMatrix *)model_boxes[actor->model].joint_matrix, &matrix);
            RwMatrixUpdate(&u.first.pose);
        } else {
            frame_copy_matrix(&u.first.pose, &matrix);
        }
        clump = actor->anim->clump;
        RwFrameTransform(((void **)clump)[1], &u.first.pose, 0);
        anim_reset_skins(clump);
        frame = anim_find_frame_by_id(actor->anim, 3);
        if (frame) {
            frame_world_position(frame, &u.effect.pos);
            handle = d->glow_effect;
            if (handle == -1) {
                d->glow_effect = effect_start(actor, effect_container->bfg_glow_effect, 0.1f, &u.effect.pos, 0, 0);
            } else {
                RwMatrix *source;
                RwMatrix *mat;

                if (actor->attach) {
                    source = (RwMatrix *)path_point_position(actor->attach);
                    mat = &u.effect.mat;
                } else {
                    source = (RwMatrix *)&actor->right;
                    mat = &u.effect.mat;
                }
                frame_set_matrix(source, mat);
                u.effect.mat.pos = u.effect.pos;
                RwMatrixUpdate(mat);
                effect_set_matrix(handle, mat);
                effect_set_scale(handle, d->charge * 0.6f + 0.1f);
            }
        }
        if (d->overcharge > 0.0f) {
            frame = anim_find_frame_by_id(actor->anim, 2);
            if (frame) {
                frame_world_position(frame, &u.effect.pos);
                handle = d->overcharge_effect;
                if (handle == -1) {
                    if (effect_container)
                        d->overcharge_effect = effect_start(actor, effect_container->bfg_glow_effect, 0.1f, &u.effect.pos, 0, 0);
                } else {
                    RwMatrix *source;
                    RwMatrix *mat;

                    if (actor->attach) {
                        source = (RwMatrix *)path_point_position(actor->attach);
                        mat = &u.effect.mat;
                    } else {
                        source = (RwMatrix *)&actor->right;
                        mat = &u.effect.mat;
                    }
                    frame_set_matrix(source, mat);
                    u.effect.mat.pos = u.effect.pos;
                    RwMatrixUpdate(mat);
                    effect_set_matrix(handle, mat);
                    effect_set_scale(handle, d->overcharge);
                }
            }
        } else if (d->overcharge_effect >= 0) {
            effect_stop(d->overcharge_effect, 1);
            d->overcharge_effect = -1;
        }
    }
}
