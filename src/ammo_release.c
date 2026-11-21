/* ammo_release 0x14f448: UNCHECKED (match_check.py: NO MATCH, 116 words differ, ours 244 words, original 243; the
 * actor's data base and the container's data base still take s2 and s1 where the original has s1 and s2, the late
 * record pointer costs one extra word, and the matrix row copies are scheduled differently).
 * The forced match's notes: dropping the row pins to plain pointers (r1807) left
 * only the up row's z load one slot above its y store: hiding the z source pointer's base from the alias analysis
 * with a tied empty asm keeps the load behind the store, three extra asm references on up_dst keep its $4, and the
 * forward row's y is pinned to $f2 inside its copy inline.
 * The record base for the fx and beam tail is rebuilt from the actor in its own block: that keeps the
 * first half's record pointer (s2 here, s1 in the original) out of the tail's live range and took the
 * 183-word difference to 116 (2026-11-21). The remaining gap is the s1/s2 swap and the matrix row copies.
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

#define START_EFFECT(a, e, s, p, f, j) effect_start((a), (e), (p), (f), (s), (j))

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
    float y = src->y;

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
        RwV3d *pos_arg;
        int effect;
        float scale;
        float cond_scale;

        effect_stop(r->trail, 0);
        effect_stop(r->trail2, 0);
        {
            /* the original loads the container flag into $4, then builds its data base from the same high half
             * in a delay slot */
            void *container = effect_container;

            if (container) {
                char *data = ACTOR_DATA(container);

                switch (actor->type) {
            case 0x7b:
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                scale = 0.0f;
                effect = *(int *)(data + 0x18);
                pos_arg = pos;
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
                float zero = 0.0f;
                float one = 1.0f;
                /* The identity writes are in the original scheduler order. */
                m.m.right.z = zero; m.m.up.x = zero; m.m.at.z = one;
                m.m.up.y = one; m.m.right.x = one; m.m.at.y = zero;
                m.m.at.x = zero; m.m.up.z = zero; m.m.right.y = zero;
                copy_row_xy_x(&actor->right.x, &actor->right, &m.m.right, m.m.right.x);
                copy_row_z(&actor->right, &m.m.right);
                copy_row_xy_x(&actor->up.x, up_dst, up_src, m.m.up.x);
                {
                    RwV3d *zs = up_src;
                    copy_row_z(up_dst, zs);
                }
                copy_row_xy_y2(&actor->forward.x, fwd_dst, at_src, m.m.at.x);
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
    {
        AmmoRecord *late = (AmmoRecord *)ACTOR_DATA(actor);

        if (flags & 0x20000) {
            RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            RwV3d *at = actor->attach ? path_point_position(actor->attach) : &actor->right;
            int fx_b = late->fx_b;
            int fx_a = late->fx_a;
            float duration = late->fx_scale;

            special_fx_spawn(duration, fx_b, fx_a, pos, at, actor);
        }
        if ((int)actor == guided_projectile)
            guided_projectile = 0;
        if (late->beam)
            beam_release(late->beam - 1);
    }
    {
        Actor *child = actor->first_child;

        while (child) {
            actor_delete(child);
            child = child->next_child;
        }
    }
}
