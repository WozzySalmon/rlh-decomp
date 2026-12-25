/* item_message 0x127180: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the shown position
 * is copied by an inline helper and the scale and slot are read in the call).
 * messages of the pickup items. 5 (touch): an item nobody holds, within 1.5 of the sender and in its 90 degree view,
 * tells the sender (message 7); 6 (pick up): an item nobody holds attaches to the sender; 0x24 shows it in the
 * viewer; 0x20 uses it; 0x27/0x28 un/highlight; 0x2e sets its position, 0x2f its three axes; 0x12 consumes one (or
 * all when data is set) and removes it at the last; 0x88 answers 1 for the voice lines 0x49d/0x49e. Other messages
 * return 0. */
#include "item.h"
#include "cone.h"
#include "attach.h"

/* The actor a record holds: 0 when no attachment or the attachment is the kind with bit 2 set. */
static inline unsigned int holder_of(void *attach)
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
    RwV3d mine;

    if (message == 5 && !holder_of(actor->attach)) {
        RwV3d theirs;
        RwV3d *p, *q;

        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        mine.x = p->x;
        mine.y = p->y;
        mine.z = p->z;
        q = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        theirs.x = q->x;
        theirs.y = q->y;
        theirs.z = q->z;
        if (vec3_distance_inline(&mine, &theirs) <= 1.5f && actor_in_view_cone(sender, actor, 90.0f, 0))
            actor_send_message(sender, actor, MSG_PICK_UP, 0, 0);
        return 1;
    }
    if (message == MSG_TAKE_ITEM && !holder_of(actor->attach)) {
        attach_to_actor(actor, sender);
        actor->flags |= 8;
        return 1;
    }
    if (message == MSG_SHOW) {
        copy_vec3(&mine, (RwV3d *)data);
        item_draw_viewer(v[4], actor, &mine, ((int *)v)[5]);
        return 1;
    }
    if (message == MSG_USE) {
        if (item_use(actor) && reply)
            *(int *)reply = 1;
        return 1;
    }
    if (message == MSG_UNHIGHLIGHT) {
        item_unhighlight(actor);
        return 1;
    }
    if (message == MSG_HIGHLIGHT) {
        item_highlight(actor);
        return 1;
    }
    if (message == 0x2e) {
        RwV3d *pp = &actor->pos;

        actor->pos.x = v[0];
        actor->flags |= ACTOR_MOVED;
        pp->y = v[1];
        pp->z = v[2];
        return 1;
    }
    if (message == 0x2f) {
        RwV3d *d0 = &actor->right;
        RwV3d *d1 = &actor->up;
        RwV3d *d2 = &actor->forward;
        RwV3d *s0 = (RwV3d *)v;
        RwV3d *s1 = &((RwMatrix *)v)->up;
        RwV3d *s2 = &((RwMatrix *)v)->at;

        d0->x = s0->x;
        d0->y = s0->y;
        d0->z = s0->z;
        d1->x = s1->x;
        d1->y = s1->y;
        d1->z = s1->z;
        d2->x = s2->x;
        d2->y = s2->y;
        d2->z = s2->z;
        return 1;
    }
    if (message == MSG_DELETE) {
        Weapon *w = (Weapon *)actor;
        int *count = (int *)ACTOR_DATA(w);   /* count[5] is Weapon.stack_count at data +0x14 */

        if (count[5] == 0 || data != 0) {
            count[5] = 0;
            inventory_remove(w);
            actor_delete(actor);
        } else {
            count[5] = count[5] - 1;
        }
        return 1;
    }
    if (message == 0x88) {
        if ((unsigned int)(*(int *)data - 0x49d) < 2)
            *(int *)reply = 1;
        return 1;
    }
    return 0;
}
