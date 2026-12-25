/* item_init 0x127508: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the box's size is one
 * whole-vector subtraction and the largest side two conditional expressions).
 * An item starts up: its model is put on, its pickup size is the largest of the model group's three extents, and its
 * state is 2. It returns nothing: the 2 left in v0 is the register of the state store (verified: as void the extra
 * word goes; the callers don't read v0). */
#include "item.h"
#include "model.h"

/* The kind's own data block, with the word the original stores through actor + 0x180. */
typedef struct ItemBlock {
    char unknown_00[0x18];       /* +0x00..+0x17 the item's model to stack_count words (weapon.h); not read through
                                  * this view (verified) */
    float pickup_size;
} ItemBlock;

/* The box's size words sit 0x20 into the model record (verified: model_boxes[] is that view). */
typedef struct ItemModelView {
    char unknown_00[0x20];       /* +0x00..+0x1f ModelRecord.name (anim.h); not read here (verified) */
    RwV3d size;
} ItemModelView;

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void item_init(Actor *actor)
{
    ItemBlock *item = (ItemBlock *)ACTOR_DATA(actor);
    Weapon *w = (Weapon *)actor;

    if (actor->model != w->model)
        actor_change_model(actor, w->model);
    if (w->model != 0) {
        RwBBox box;
        ItemModelView *view;

        model_helper_box_from_clump(((ModelRecord *)((char *)(actor->model * 192 + (int)model_records)))->clump, &box);
        sub_vec3(&box.sup, &box.sup, &box.inf);
        view = (ItemModelView *)&model_records[actor->model];
        item->pickup_size = view->size.y < view->size.x ? view->size.x : view->size.y;
        item->pickup_size = view->size.z < item->pickup_size ? item->pickup_size : view->size.z;
    }
    ACTOR_STATE(actor) = 2;
}
