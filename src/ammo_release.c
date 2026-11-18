/* ammo_release 0x14f448: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since dropping the row pins to plain pointers (r1807) left only the up row's z load one slot above its y store: hiding the z source pointer's base from the alias analysis with a tied empty asm keeps the load behind the store, three extra asm references on up_dst keep its $4, and the forward row's y is pinned to $f2 inside its copy inline).
 * A projectile is released. If it has flag 0x8000
 * it stops its two effects and, by type (0x6e, 0x71, 0x75, 0x76, 0x7b,
 * 0x7d, 0x7e, 0x83), starts an effect from the effect container's table
 * at its position; with flag 0x20000 it spawns a special fx; it clears the
 * controlled-projectile global if it is that one, releases its beam and
 * deletes its children. */
#include "ammo.h"
#include "attach.h"
#include "item.h"
#include "player.h"
#include "system.h"
#include "effect.h"
#include "fx.h"

/* A word of the effect container's record (the effect ids ammo_release
 * starts; the container actor at +0x168 + offset; verified offsets). */
#define CONTAINER_WORD(off) (*(int *)(ACTOR_DATA(effect_container) + (off)))

#define START_EFFECT(a, e, s, p, f, j) effect_start((a), (e), (s), (p), (f), (j))

/* The 64 bytes of a matrix, 8-aligned, so its copy is ld/sd pairs. */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

/* Copy one matrix row as the original does: all loads, then all stores. */
static __inline__ void copy_row(RwV3d *dst, RwV3d *src)
{
    float x = src->x, y = src->y, z = src->z;

    dst->x = x; dst->y = y; dst->z = z;
}
/* The x goes through the caller's own address, y through the row pointer. */
static __inline__ void copy_row_xy_x(float *xd, RwV3d *dst, RwV3d *src, float x)
{
    float y = src->y;

    *xd = x; dst->y = y;
}
/* The forward row's y, which the original keeps in $f2. */
static __inline__ void copy_row_xy_y2(float *xd, RwV3d *dst, RwV3d *src, float x)
{
    /* nudge: the original reads and writes this y in $f2. */
    register float y asm("$f2") = src->y;

    *xd = x; dst->y = y;
}
static __inline__ void copy_row_z(RwV3d *dst, RwV3d *src)
{
    dst->z = src->z;
}

void ammo_release(Actor *actor)
{
    AmmoRecord *r = (AmmoRecord *)ACTOR_DATA(actor);
    unsigned int flags = r->flags;

    if (flags & 0x8000) {
        RwV3d *pos;
        /* nudge: the original moves the position into $6 per arm. */
        register RwV3d *pos_arg asm("$6");
        int effect;
        /* nudge: the original forms each arm scale in $f12. */
        register float scale asm("$f12");
        /* nudge: the conditional scale lives in $f20, as in the original. */
        register float cond_scale asm("$f20");

        effect_stop(r->trail, 0);
        effect_stop(r->trail2, 0);
        {
            /* nudge: the original loads the container flag into $4, then
             * builds its data base from the same high half in a delay slot. */
            register void *container asm("$4") = effect_container;

            if (container) {
                /* nudge: the original keeps the container data base in $18. */
                register char *data asm("$18") = ACTOR_DATA(container);

                switch (actor->type) {
            case 0x7b:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                scale = 0.0f;
                effect = *(int *)(data + 0x18);
                pos_arg = pos;
                /* nudge: keep the position copy ahead of the scale in the tail. */
                {
                    RwV3d *arg = pos;
                    asm("" : "=r"(arg) : "0"(arg));
                    pos = arg;
                }
            emit:
                START_EFFECT(actor, effect, scale, pos_arg, 0, 0);
                break;
            case 0x7d: {
                cond_scale = r->f2c > 0.0f ? 2.0f : 1.0f;

                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x3c);
                pos_arg = pos;
                scale = cond_scale;
                goto emit;
            }
            case 0x7e:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x44);
                scale = 5.0f;
                pos_arg = pos;
                goto emit;
            case 0x83:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x28);
                scale = 4.0f;
                pos_arg = pos;
                goto emit;
            case 0x6e:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x58);
                scale = 0.0f;
                pos_arg = pos;
                goto emit;
            case 0x75:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x64);
                scale = 0.0f;
                pos_arg = pos;
                goto emit;
            case 0x76:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x58);
                scale = 0.5f;
                /* nudge: keep this scale block apart from the 0x71 scale block. */
                asm volatile("" ::: "memory");
                pos_arg = pos;
                goto emit;
            case 0x71: {
                AlignedMatrix m;
                AlignedMatrix *src = actor->attach ? (AlignedMatrix *)path_point_position(actor->attach)
                                                   : (AlignedMatrix *)&actor->right;

                /* The four row addresses the original keeps in $4..$7. */
                RwV3d *up_dst;
                RwV3d *up_src;
                RwV3d *fwd_dst;
                RwV3d *at_src;
                m = *src;
                up_dst = &actor->up;
                up_src = &m.m.up;
                fwd_dst = &actor->forward;
                at_src = &m.m.at;
                {
                /* nudge: the identity constants occupy $f0 and $f1. */
                register float zero asm("$f1") = 0.0f;
                register float one asm("$f0") = 1.0f;
                /* The identity writes are in the original scheduler order. */
                m.m.right.z = zero; m.m.up.x = zero; m.m.at.z = one;
                m.m.up.y = one; m.m.right.x = one; m.m.at.y = zero;
                m.m.at.x = zero; m.m.up.z = zero; m.m.right.y = zero;
                copy_row_xy_x(&actor->right.x, &actor->right, &m.m.right, m.m.right.x);
                copy_row_z(&actor->right, &m.m.right);
                copy_row_xy_x(&actor->up.x, up_dst, up_src, m.m.up.x);
                {
                    RwV3d *zs = up_src;
                    /* nudge: hide the z source's base so the scheduler keeps
                     * the z load after the y store, as the original has them. */
                    asm("" : "=r"(zs) : "0"(zs));
                    copy_row_z(up_dst, zs);
                }
                copy_row_xy_y2(&actor->forward.x, fwd_dst, at_src, m.m.at.x);
                /* nudge: three more references to up_dst raise it above up_src
                 * in local-alloc, so it keeps $4 and up_src $5, as the original. */
                asm volatile("" : : "r"(up_dst), "r"(up_dst), "r"(up_dst));
                copy_row_z(fwd_dst, at_src);
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                effect = *(int *)(data + 0x6c);
                scale = 0.5f;
                pos_arg = pos;
                goto emit;
                }
            }
            }
            } else {
                debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
            }
        }
        flags = r->flags;
    }
    if (flags & 0x20000) {
        RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        RwV3d *at = actor->attach ? path_point_position(actor->attach) : &actor->right;
        int fx_b = r->fx_b;
        int fx_a = r->fx_a;
        float duration = r->fx_scale;
        /* nudge: the position and at copies go before the scale load. */
        asm("" : "=r"(pos) : "0"(pos));
        asm("" : "=r"(at) : "0"(at));
        /* nudge: raise the priority of the integer argument loads. */
        asm("" : "=r"(fx_b) : "0"(fx_b));
        asm("" : "=r"(fx_a) : "0"(fx_a));

        special_fx_spawn(duration, fx_b, fx_a, pos, at, actor);
    }
    if ((int)actor == guided_projectile)
        guided_projectile = 0;
    if (r->beam)
        beam_release(r->beam - 1);
    {
        /* nudge: the original reuses $16 for the child pointer. */
        register Actor *child asm("$16") = actor->first_child;

        while (child) {
            actor_delete(child);
            child = child->next_child;
        }
    }
}
