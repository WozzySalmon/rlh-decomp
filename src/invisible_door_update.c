/* invisible_door_update 0x12db38: an invisible door (state at +0x188) opens
 * (state 2, trigger +0x1c set) when both its trigger flags are set and
 * closes again when either clears; while closed it keeps the wall callback
 * collision_box_walls on its body. */
#include "collision.h"
#include "gameplay.h"

typedef struct InvisibleDoorData {
    char unknown_00[0x14];
    int flag_a;                  /* +0x14 trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int output;                  /* +0x1c trigger set while open (verified) */
    int state;                   /* +0x20 (verified) */
} InvisibleDoorData;

typedef struct DoorBody {
    char unknown_00[0x0c];
    void *wall_callback;         /* +0x0c (inferred) */
} DoorBody;

void invisible_door_update(Actor *actor)
{
    InvisibleDoorData *d = (InvisibleDoorData *)((char *)actor + 0x168);
    DoorBody *body;

    switch (d->state) {
    case 1:
    case 0x8001:
        d->state = 2;
        /* fall through */
    case 2:
        if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b)) {
            d->state = 0;
            trigger_set(d->output, 0);
            return;
        }
        body = (DoorBody *)ACTOR_BODY(actor);
        if (body->wall_callback) {
            body->wall_callback = 0;
            *(int *)((char *)actor + 0x104) = 0;
        }
        return;
    case 4:
    case 0x10:
    case 0x8000:
    case 0x8004:
        d->state = 0;
        /* fall through */
    case 0:
        if (trigger_get(d->flag_a) && trigger_get(d->flag_b)) {
            d->state = 2;
            trigger_set(d->output, 1);
            return;
        }
        body = (DoorBody *)ACTOR_BODY(actor);
        if (body->wall_callback == 0) {
            *(int *)((char *)actor + 0x104) = 0x20;
            body->wall_callback = (void *)collision_box_walls;
        }
        return;
    }
}
