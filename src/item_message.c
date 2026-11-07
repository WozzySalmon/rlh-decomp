/* item_message 0x127180: messages of the pickup items. 5 (touch): an item nobody holds, within 1.5
 * of the sender and in its 90 degree view, tells the sender (message 7); 6 (pick up): an item nobody
 * holds attaches to the sender; 0x24 shows it in the viewer; 0x20 uses it; 0x27/0x28 un/highlight;
 * 0x2e sets its position, 0x2f its three axes; 0x12 consumes one (or all when data is set) and
 * removes it at the last; 0x88 answers 1 for the voice lines 0x49d/0x49e. Other messages return 0. */
#include "item.h"
#include "cone.h"
#include "attach.h"

/* The actor a record holds: 0 when no attachment or the attachment is the kind with bit 2 set. */
static unsigned int holder_of(void *attach)
{
    unsigned int *a = attach;

    if (!a)
        return 0;
    if (*a & 4)
        return 0;
    return a[4];
}

int item_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    float *v = (float *)data;
    float where[3];

    if (message == 5 && !holder_of(actor->attach)) {
        RwV3d mine, theirs;
        RwV3d *p;

        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        mine = *p;
        p = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        theirs = *p;
        if (vu0_distance(&mine, &theirs) <= 1.5f && actor_in_view_cone(90.0f, sender, actor, 0))
            actor_send_message(sender, actor, 7, 0, 0);
        return 1;
    }
    if (message == 6 && !holder_of(actor->attach)) {
        attach_to_actor(actor, sender);
        actor->flags |= 8;
        return 1;
    }
    if (message == 0x24) {
        where[0] = v[0];
        where[1] = v[1];
        where[2] = v[2];
        item_draw_viewer(v[4], actor, (RwV3d *)where, ((int *)v)[5]);
        return 1;
    }
    if (message == 0x20) {
        if (item_use(actor) && reply)
            *(int *)reply = 1;
        return 1;
    }
    if (message == 0x27) {
        item_unhighlight(actor);
        return 1;
    }
    if (message == 0x28) {
        item_highlight(actor);
        return 1;
    }
    if (message == 0x2e) {
        actor->pos.x = v[0];
        actor->flags |= ACTOR_MOVED;
        actor->pos.y = v[1];
        actor->pos.z = v[2];
        return 1;
    }
    if (message == 0x2f) {
        actor->right.x = v[0];
        actor->right.y = v[1];
        actor->right.z = v[2];
        actor->body_pos.x = v[4];
        actor->body_pos.y = v[5];
        actor->body_pos.z = v[6];
        actor->forward.x = v[8];
        actor->forward.y = v[9];
        actor->forward.z = v[10];
        return 1;
    }
    if (message == 0x12) {
        Weapon *w = (Weapon *)actor;

        if (w->stack_count == 0) {
            w->stack_count = 0;
        } else {
            if (data == 0) {
                w->stack_count = w->stack_count - 1;
                return 1;
            }
            w->stack_count = 0;
        }
        inventory_remove(w);
        actor_delete(actor);
        return 1;
    }
    if (message == 0x88) {
        if ((unsigned int)(*(int *)data - 0x49d) < 2)
            *(int *)reply = 1;
        return 1;
    }
    return 0;
}
