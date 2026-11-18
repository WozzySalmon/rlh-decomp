/* item_init 0x127508: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the data block and
 * the record box are reached through separate views, the box corners keep the original's two float registers, the
 * third extent's two-arm store gives bc1tl, and the state stays in v0).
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

int item_init(Actor *actor)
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
            /* nudge: the original keeps the second and third box corners in $f1 and $f4 */
            register float sy asm("$f1") = box.sup.y;
            float ix = box.inf.x;
            float iy = box.inf.y;
            float iz = box.inf.z;
            float sx = box.sup.x;
            register float sz asm("$f4") = box.sup.z;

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
    {
        /* nudge: the original leaves the state in $v0 for both the store and the return */
        register int state asm("$2") = 2;

        ACTOR_STATE(actor) = state;
        return state;
    }
}
