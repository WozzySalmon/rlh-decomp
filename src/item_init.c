/* item_init 0x127508: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 60 words, original 60; the box's
 * sup.y and sup.z are loaded in the other order, in the original's registers; 2026-11-20: closer from 15, as a void
 * function and the box locals declared in another order). It returns nothing: the 2 left in v0 is the register of
 * the state store (verified: as void the extra word goes; the callers don't read v0). Was a forced match (three
 * register pins), dropped by the owner's rule of 2026-11-19.
 * An item starts up: its model is put on, its pickup size is the largest of
 * the model group's three extents, and its state is 2. */
#include "item.h"
#include "model.h"

/* The kind's own data block, with the word the original stores through actor + 0x180. */
typedef struct ItemBlock {
    char unknown_00[0x18];
    float pickup_size;
} ItemBlock;

/* The box's size words sit 0x20 into the model record (verified: model_boxes[] is that view). */
typedef struct ItemModelView {
    char unknown_00[0x20];
    RwV3d size;
} ItemModelView;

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
        {
            float ix = box.inf.x;
            float iy = box.inf.y;
            float iz = box.inf.z;
            float sz = box.sup.z;
            float sy = box.sup.y;
            float sx = box.sup.x;

            sx -= ix;
            sy -= iy;
            sz -= iz;
            box.sup.x = sx;
            box.sup.y = sy;
            box.sup.z = sz;
        }
        view = (ItemModelView *)&model_records[actor->model];
        {
            float x = view->size.x;
            float y = view->size.y;

            float size = y;
            if (size < x)
                size = x;
            item->pickup_size = size;
            {
                float z = view->size.z;

                if (z < size)
                    goto keep_z;
                goto store_z;
              keep_z:
                z = size;
              store_z:
                item->pickup_size = z;
            }
        }
    }
    ACTOR_STATE(actor) = 2;
}
