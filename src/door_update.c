/* door_update 0x12a778: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * One update of a door. First applies the requested state (word 10): 1 and 0x8001 start opening, 4 and 0x8004
 * start closing, any other is stored as the state. Then runs the current state: closed opens when both triggers
 * are set (or someone is near an automatic door); opening becomes open when its clip is done; open starts closing
 * when the triggers are clear and nobody is near; closing waits while the doorway is blocked (reopening if asked),
 * and is closed when its clip is done. The blocked flag (word 32) is cleared unless the door is closing. */
#include "door.h"

void door_update(Actor *actor)
{
    Actor *a;
    DoorData *d;
    unsigned int state;
    int next;

    a = actor;
    d = DOOR_DATA(a);
    state = ACTOR_STATE(a);
    if (state != d->requested) {
        switch (d->requested) {
        case DOOR_OPENING:
        case DOOR_LOCKED_OPENING:
            door_start_open(a);
            break;
        case DOOR_CLOSING:
        case DOOR_LOCKED_CLOSING:
            door_start_close(a);
            break;
        }
        next = d->requested;
        ACTOR_STATE(a) = next;
        state = next;
    }

    switch (state) {
    default:
        goto check;
    case DOOR_CLOSED:
        if ((trigger_get(d->flag_a) && trigger_get(d->flag_b))
            || (d->automatic && door_someone_near(a))) {
            d->requested = 1;
            /* nudge: pointer-typed state reload lets GCC schedule it ahead of the requested store */
            state = (unsigned int)*(void **)&ACTOR_STATE(a);
            goto check;
        }
        /* nudge: reloading state on each case exit keeps actor in s0 and lets jump2 merge them */
        state = ACTOR_STATE(a);
        goto check;
    case DOOR_OPENING:
        if (actor_clip_done(a)) {
            d->requested = DOOR_OPEN;
            if (d->solid_body) {
                BODY_FLAGS(ACTOR_BODY(a)) |= 0x70000000;
                state = ACTOR_STATE(a);
                goto check;
            }
            state = ACTOR_STATE(a);
            goto check;
        }
        state = ACTOR_STATE(a);
        goto check;
    case DOOR_OPEN:
        if (!(trigger_get(d->flag_a) && trigger_get(d->flag_b))) {
            if (!door_someone_near(a))
                d->requested = DOOR_CLOSING;
        }
        state = ACTOR_STATE(a);
        goto check;
    case DOOR_CLOSING:
        if (d->blocked) {
            if ((trigger_get(d->flag_a) && trigger_get(d->flag_b))
                || (d->automatic && door_someone_near(a)))
                d->requested = DOOR_OPEN;
            door_start_close(a);
            if (d->blocked)
                break;
        }
        if (d->solid_body)
            BODY_FLAGS(ACTOR_BODY(a)) &= 0x8fffffff;
        if (actor_clip_done(a)) {
            d->requested = DOOR_CLOSED;
            trigger_set(d->open_flag, 0);
        }
        state = ACTOR_STATE(a);
        goto check;
    case 5 ... DOOR_LOCKED_OPENING:
        goto check;
    case DOOR_LOCKED_CLOSING:
        if (trigger_get(d->open_flag)) {
            if (actor_clip_done(a))
                trigger_set(d->open_flag, 0);
        }
        break;
    }
    state = ACTOR_STATE(a);
check:
    if (state != DOOR_CLOSING)
        d->blocked = 0;
}
