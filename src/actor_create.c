/* actor_create 0x18b988: makes an actor of a kind: refuses (or frees the kind's oldest) when the kind is full, initialises it, links it into its kind list and the actor grid, finds its world section when none was given, sets the owner and a white tint. */
#include "actor_create.h"
#include "grid.h"
#include "effect.h"
#include "path.h"

Actor *actor_create(int kind, int type, RwV3d *pos, RwMatrix *matrix, void *data, int owner, int a6)
{
    Actor *actor;

    if (kind_lists[kind].count == kind_limits[kind].max) {
        if (kind_limits[kind].mode == 1)
            return 0;
        if (kind_limits[kind].mode == 2)
            actor_free(kind_lists[kind].last);
    }
    actor = (Actor *)actor_pool_take();
    actor_init(actor, pos, matrix, data, kind, type);
    actor_list_push((ActorList *)&kind_lists[kind], actor);
    actor_grid_insert_new(&actor_grid, actor);
    if (ACTOR_WORLD_SECTION(actor) == -1 && kind != 0xb) {
        RwV3d *base = &actor->pos;
        RwV3d probe;
        float up_y;
        int look = 1;

        if (actor->attach != 0)
            base = actor_target_position(actor->attach);
        probe.x = base->x;
        probe.y = base->y;
        probe.z = base->z;
        if (actor->attach != 0)
            up_y = ((float *)path_point_position(actor->attach))[5];
        else
            up_y = ((float *)&actor->right)[5];
        if (0.0f <= up_y)
            probe.y = probe.y + 1.0f;
        else
            probe.y = probe.y + -1.0f;
        if (actor->kind == 9 || actor->kind == 0x36) {
            if (ACTOR_DOOR_STATE(actor) != -1)
                look = 0;
        }
        if (look)
            ACTOR_WORLD_SECTION(actor) = world_section_at_fn(&probe, -1);
    }
    actor->owner = (Actor *)owner;
    actor->tint = 0xffffffff;
    return actor;
}
