/* invisible_door_update 0x12db38: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the body
 * pointer is declared in each case arm, two pseudos: the original loads it into v1 in the state 2 arm and into a0
 * in the state 0 arm, one local shared by both arms had put both in a0).
 * An invisible door (state at +0x188) opens
 * (state 2, trigger +0x1c set) when both its trigger flags are set and
 * closes again when either clears; while closed it keeps the wall callback
 * collision_box_walls on its body. */
#include "collision.h"
#include "gameplay.h"
#include "door.h"

void invisible_door_update(Actor *actor)
{
    InvisibleDoorData *d = INVISIBLE_DOOR_DATA(actor);

    switch (d->state) {
    case 1:
    case 0x8001:
        d->state = 2;
        /* fall through */
    case 2:
    {
        Body *body;
        if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b)) {
            d->state = 0;
            trigger_set(d->output, 0);
            return;
        }
        body = (Body *)ACTOR_BODY(actor);
        if (body->pre_cb) {
            body->pre_cb = 0;
            *(int *)((char *)actor + 0x104) = 0;
        }
        return;
    }
    case 4:
    case 0x10:
    case 0x8000:
    case 0x8004:
        d->state = 0;
        /* fall through */
    case 0:
    {
        Body *body;
        if (trigger_get(d->flag_a) && trigger_get(d->flag_b)) {
            d->state = 2;
            trigger_set(d->output, 1);
            return;
        }
        body = (Body *)ACTOR_BODY(actor);
        if (body->pre_cb == 0) {
            *(int *)((char *)actor + 0x104) = 0x20;
            body->pre_cb = collision_box_walls;
        }
        return;
    }
    }
}
