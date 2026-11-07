/* item_init 0x127508: an item starts up: its model is put on, its pickup size is the largest of
 * the model group's three extents, and its state is 2. */
#include "item.h"
#include "model.h"

int item_init(Actor *actor)
{
    Weapon *w = (Weapon *)actor;

    if (actor->model != w->model)
        actor_change_model(actor, w->model);
    if (w->model != 0) {
        RwBBox box;
        /* The extents sit at -0x20.. before the ModelGroup the clump is read from (verified addresses). */
        float *extent = (float *)((char *)&model_groups[actor->model] - 0x20);
        float size;

        model_helper_box_from_clump(model_groups[actor->model].clump, &box);
        size = extent[1];
        if (size < extent[0])
            size = extent[0];
        if (size < extent[2])
            size = extent[2];
        w->pickup_size = size;
    }
    ACTOR_STATE(actor) = 2;
    return 2;   /* v0 is left 2 by the state store; no caller is known to read it (inferred) */
}
