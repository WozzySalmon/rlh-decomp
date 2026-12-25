/* ammo_release 0x14f448: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the identity matrix
 * and its copy into the actor's rows are written plainly, the copy in an inline helper).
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

static __inline__ void vector_copy(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* An actor's three rows from a matrix. */
static __inline__ void actor_set_rows(Actor *actor, RwMatrix *m)
{
    vector_copy(&actor->right, &m->right);
    vector_copy(&actor->up, &m->up);
    vector_copy(&actor->forward, &m->at);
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
                float scale = r->blast_radius > 0.0f ? 2.0f : 1.0f;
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
                RwV3d *pos;

                m = *src;
                m.m.right.x = m.m.up.y = m.m.at.z = 1.0f;
                m.m.right.y = m.m.right.z = m.m.up.x = m.m.up.z = m.m.at.x = m.m.at.y = 0.0f;
                actor_set_rows(actor, &m.m);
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
