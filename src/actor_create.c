/* actor_create 0x18b988: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the up row is
 * selected into a pointer in both arms, so the else reads 20(base) off +0x60, the capped probe height is its own
 * local stored after the if/else, and the call goes through a function-pointer cast because pool.h declares
 * actor_pool_take(void) while the original passes the actor size, 0x2c0, in a0).
 * Makes an actor of a kind: refuses (or frees the kind's oldest) when the kind is full, initialises it, links it
 * into its kind list and the actor grid, finds its world section when none was given, sets the owner and a white
 * tint. */
#include "pool.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "grid.h"
#include "effect.h"
#include "path.h"

Actor *actor_create(int kind, int type, RwV3d *pos, RwMatrix *matrix, void *data, int owner, int a6)
{
    Actor *actor;
    char *d;

    if (kind_lists[kind].count == kind_limits[kind].max) {
        if (kind_limits[kind].mode == 1)
            return 0;
        if (kind_limits[kind].mode == 2)
            actor_free(kind_lists[kind].last);
    }
    /* pool.h declares actor_pool_take(void), but the original passes the actor size, 0x2c0, in a0. */
    actor = actor_init((Actor *)((void *(*)(int))actor_pool_take)(0x2c0), pos, matrix, data, kind, type);
    actor_list_push((ActorList *)&kind_lists[kind], actor);
    d = ACTOR_DATA(actor);
    actor_grid_insert_new(&actor_grid, actor);
    if (ACTOR_FIELD(d, int, 4) == -1 && kind != KIND_CAMERA) {
        RwV3d *base = &actor->pos;
        RwV3d *up;
        RwV3d probe;
        float y;
        float up_y;
        float cap;
        int look;

        if (actor->attach != 0)
            base = actor_target_position(actor->attach);
        probe.x = base->x;
        y = base->y;
        probe.y = y;
        probe.z = base->z;
        if (actor->attach != 0)
            up = (RwV3d *)path_point_position(actor->attach);
        else
            up = &actor->right;
        up_y = ((float *)up)[5];
        if (0.0f <= up_y)
            cap = y + 1.0f;
        else
            cap = y + -1.0f;
        probe.y = cap;
        look = 1;
        if (actor->kind == KIND_DOOR || actor->kind == KIND_IRIS_DOOR) {
            if (ACTOR_FIELD(d, int, 0x38) != -1)
                look = 0;
        }
        if (look)
            ACTOR_FIELD(d, int, 4) = world_section_at_fn(&probe, -1);
    }
    actor->owner = (Actor *)owner;
    actor->tint = 0xffffffff;
    return actor;
}
