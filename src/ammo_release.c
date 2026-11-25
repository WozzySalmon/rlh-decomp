/* ammo_release 0x14f448: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 243 words, original 243; only
 * the up/forward z and forward x float register names differ (+0x2b8..+0x2dc)).
 * A projectile is released. If it has flag 0x8000 it stops its two effects and, by type (0x6e, 0x71, 0x75, 0x76,
 * 0x7b, 0x7d, 0x7e, 0x83), starts an effect from the effect container's table at its position; with flag 0x20000
 * it spawns a special fx; it clears the controlled-projectile global if it is that one, releases its beam and
 * deletes its children. */
#include "ammo.h"
#include "attach.h"
#include "item.h"
#include "player.h"
#include "system.h"
#include "effect.h"
#include "fx.h"

#define START_EFFECT(a, e, s, p, f, j) effect_start((a), (e), (p), (f), (s), (j))

/* The 64 bytes of a matrix, 8-aligned, so its copy is ld/sd pairs. */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

/* The x goes through the caller's own address, y through the row pointer. */
static __inline__ void copy_row_xy_x(float *xd, RwV3d *dst, RwV3d *src, float x)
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

    if (r->flags & 0x8000) {
        effect_stop(r->trail, 0);
        effect_stop(r->trail2, 0);
        if (effect_container) {
            char *data = ACTOR_DATA(effect_container);

            switch (actor->type) {
            case 0x7b: {
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x18), 0.0f, pos, 0, 0);
                break;
            }
            case 0x7d: {
                float scale = r->f2c > 0.0f ? 2.0f : 1.0f;
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x3c), scale, pos, 0, 0);
                break;
            }
            case 0x7e: {
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x44), 5.0f, pos, 0, 0);
                break;
            }
            case 0x83: {
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x28), 4.0f, pos, 0, 0);
                break;
            }
            case 0x6e: {
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x58), 0.0f, pos, 0, 0);
                break;
            }
            case 0x75: {
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x64), 0.0f, pos, 0, 0);
                break;
            }
            case 0x76: {
                RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x58), 0.5f, pos, 0, 0);
                break;
            }
            case 0x71: {
                AlignedMatrix m;
                AlignedMatrix *src = actor->attach ? (AlignedMatrix *)path_point_position(actor->attach)
                                                   : (AlignedMatrix *)&actor->right;
                RwV3d *up_dst = &actor->up;
                RwV3d *up_src = &m.m.up;
                RwV3d *fwd_dst = &actor->forward;
                RwV3d *at_src = &m.m.at;
                RwV3d *pos;
                float zero = 0.0f;
                float one = 1.0f;
                float t;

                m = *src;
                /* The identity writes are in the original scheduler order. */
                m.m.right.z = zero; m.m.up.x = zero; m.m.at.z = one;
                m.m.up.y = one; m.m.right.x = one; m.m.at.y = zero;
                m.m.at.x = zero; m.m.up.z = zero; m.m.right.y = zero;
                copy_row_xy_x(&actor->right.x, &actor->right, &m.m.right, m.m.right.x);
                copy_row_z(&actor->right, &m.m.right);
                /* nudge: reusing one float temporary keeps each z load behind the y store
                 * and keeps the row destination pointers in a0 and a2. */
                up_dst->x = m.m.up.x;
                t = up_src->y; up_dst->y = t;
                t = up_src->z; up_dst->z = t;
                fwd_dst->x = m.m.at.x;
                t = at_src->y; fwd_dst->y = t;
                t = at_src->z; fwd_dst->z = t;
                pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                START_EFFECT(actor, *(int *)(data + 0x6c), 0.5f, pos, 0, 0);
                break;
            }
            }
        } else {
            debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
        }
    }
    if (r->flags & 0x20000) {
        RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        RwV3d *at = actor->attach ? path_point_position(actor->attach) : &actor->right;

        special_fx_spawn(r->fx_b, r->fx_a, pos, at, actor, r->fx_scale);
    }
    if ((int)actor == guided_projectile)
        guided_projectile = 0;
    if (r->beam)
        beam_release(r->beam - 1);
    {
        Actor *child = actor->first_child;

        while (child) {
            actor_delete(child);
            child = child->next_child;
        }
    }
}
