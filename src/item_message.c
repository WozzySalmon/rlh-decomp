/* item_message 0x127180: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the 0x24 arm fills
 * mine from temps in the order y, z, x, with the scale pinned to $f12 and the middle value to $f1, as the
 * original's three loads and two argument loads come out in that register order).
 * messages of the pickup items. 5 (touch): an item nobody holds, within 1.5
 * of the sender and in its 90 degree view, tells the sender (message 7); 6 (pick up): an item nobody
 * holds attaches to the sender; 0x24 shows it in the viewer; 0x20 uses it; 0x27/0x28 un/highlight;
 * 0x2e sets its position, 0x2f its three axes; 0x12 consumes one (or all when data is set) and
 * removes it at the last; 0x88 answers 1 for the voice lines 0x49d/0x49e. Other messages return 0. */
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

/* The VU0 distance as this file inlines it: one 16-byte-aligned float[8], the two points copied into it
 * through a pinned pointer, so the caller's copies are read back out of their stack slots instead of
 * forwarded, and the stores base off the first vector's address (4(v0), 8(v0), 16(v0), 20(v0), 24(v0));
 * the root's bits through v0. */
static __inline__ float item_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    register float *pa asm("$2");   /* nudge: the original reaches the first vector through v0 */
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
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
        if (item_distance(&mine, &theirs) <= 1.5f && actor_in_view_cone(sender, actor, 90.0f, 0))
            actor_send_message(sender, actor, MSG_PICK_UP, 0, 0);
        return 1;
    }
    if (message == MSG_TAKE_ITEM && !holder_of(actor->attach)) {
        attach_to_actor(actor, sender);
        actor->flags |= 8;
        return 1;
    }
    if (message == MSG_SHOW) {
        /* nudge: the original keeps the scale in $f12 and the middle value in $f1; without them
         * GCC 2.9 lifts the three values into $f0/$f1/$f2 and orders the loads and the call's two
         * argument loads the other way round */
        register float scale asm("$f12");
        float x;
        register float y asm("$f1");
        float z;
        int slot = ((int *)v)[5];

        scale = v[4];
        y = v[1];
        z = v[2];
        x = v[0];
        mine.x = x;
        mine.y = y;
        mine.z = z;
        item_draw_viewer(scale, actor, &mine, slot);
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
        RwV3d *d0 = (RwV3d *)((char *)actor + 0x60);
        RwV3d *d1 = (RwV3d *)((char *)actor + 0x70);
        RwV3d *d2 = (RwV3d *)((char *)actor + 0x80);
        RwV3d *s0 = (RwV3d *)v;
        RwV3d *s1 = (RwV3d *)((char *)v + 0x10);
        RwV3d *s2 = (RwV3d *)((char *)v + 0x20);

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
        int *count = (int *)ACTOR_DATA(w);   /* stack_count is word 5 of the item's data block */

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
