/* door_update 0x12a778: one update of a door. First applies the requested
 * state (word 10): 1 and 0x8001 start opening, 4 and 0x8004 start closing,
 * any other is stored as the state. Then runs the current state: closed
 * opens when both triggers are set (or someone is near an automatic door);
 * opening becomes open when its clip is done; open starts closing when the
 * triggers are clear and nobody is near; closing waits while the doorway is
 * blocked (reopening if asked), and is closed when its clip is done. The
 * blocked flag (word 32) is cleared unless the door is closing. */
#include "door.h"

void door_update(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    int requested = d->requested;
    int state;

    if (ACTOR_STATE(actor) != requested) {
        if (requested == DOOR_CLOSING || requested == DOOR_LOCKED_CLOSING) {
            door_start_close(actor);
            ACTOR_STATE(actor) = d->requested;
        } else if (requested == DOOR_OPENING || requested == DOOR_LOCKED_OPENING) {
            door_start_open(actor);
            ACTOR_STATE(actor) = d->requested;
        } else {
            ACTOR_STATE(actor) = requested;
        }
    }
    state = ACTOR_STATE(actor);

    switch (state) {
    case DOOR_CLOSED:
        if ((trigger_get(d->flag_a) && trigger_get(d->flag_b))
            || (d->automatic && door_someone_near(actor)))
            d->requested = DOOR_OPENING;
        break;
    case DOOR_OPENING:
        if (actor_clip_done(actor)) {
            d->requested = DOOR_OPEN;
            if (d->solid_body)
                BODY_FLAGS(ACTOR_BODY(actor)) |= 0x70000000;
        }
        break;
    case DOOR_OPEN:
        if (!(trigger_get(d->flag_a) && trigger_get(d->flag_b))) {
            if (!door_someone_near(actor))
                d->requested = DOOR_CLOSING;
        }
        break;
    case DOOR_CLOSING:
        if (d->blocked) {
            if ((trigger_get(d->flag_a) && trigger_get(d->flag_b))
                || (d->automatic && door_someone_near(actor)))
                d->requested = DOOR_OPEN;
            door_start_close(actor);
            if (d->blocked)
                break;
        }
        if (d->solid_body)
            BODY_FLAGS(ACTOR_BODY(actor)) &= 0x8fffffff;
        if (actor_clip_done(actor)) {
            d->requested = DOOR_CLOSED;
            trigger_set(d->open_flag, 0);
        }
        break;
    case DOOR_LOCKED_CLOSING:
        if (trigger_get(d->open_flag) && actor_clip_done(actor))
            trigger_set(d->open_flag, 0);
        break;
    }
    if (ACTOR_STATE(actor) != DOOR_CLOSING)
        d->blocked = 0;
}
