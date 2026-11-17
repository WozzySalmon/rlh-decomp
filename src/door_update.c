/* door_update 0x12a778: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since an input asm keeps the closed case's requested constant live while a volatile state read stays out of the earlier branch slots, and identity asms forming zero and the flag around a shared label let reorg fill both trigger_set predecessors' delay slots).
 * One update of a door. First applies the requested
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
    register Actor *a asm("$16");   /* nudge: the original keeps the actor in s0 */
    DoorData *d;
    register unsigned int state asm("$3");   /* nudge: the original keeps the state in v1 */
    int next;
    int zero;
    int flag;
    int req;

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
            req = 1;
            /* nudge: keep the requested constant live for the earlier slots */
            asm volatile("" : : "r"(req));
            /* The volatile view keeps this reload out of the earlier slots. */
            state = *(volatile int *)&ACTOR_STATE(a);
            d->requested = req;
            goto check;
        }
        break;
    case DOOR_OPENING:
        if (actor_clip_done(a)) {
            d->requested = DOOR_OPEN;
            if (d->solid_body)
                BODY_FLAGS(ACTOR_BODY(a)) |= 0x70000000;
        }
        break;
    case DOOR_OPEN:
        if (!(trigger_get(d->flag_a) && trigger_get(d->flag_b))) {
            if (!door_someone_near(a))
                d->requested = DOOR_CLOSING;
        }
        break;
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
        {
            int done = actor_clip_done(a);
            if (done) {
                zero = 0;
                /* nudge: form the call's zero early, so reorg fills the branch slots */
                asm volatile("" : "=r"(zero) : "0"(zero));
                d->requested = DOOR_CLOSED;
                /* nudge: keep the store ahead of the jump to the shared call */
                asm volatile("" ::: "memory");
                goto shared_flag;
            }
        }
        break;
    case 5 ... DOOR_LOCKED_OPENING:
        goto check;
    case DOOR_LOCKED_CLOSING:
        if (trigger_get(d->open_flag)) {
            int done = actor_clip_done(a);
            if (done) {
                zero = 0;
                /* nudge: form the call's zero early, so reorg fills the branch slots */
                asm volatile("" : "=r"(zero) : "0"(zero));
shared_flag:
                flag = d->open_flag;
                /* nudge: load the argument where the jump's slot can copy it */
                asm volatile("" : "=r"(flag) : "0"(flag));
                trigger_set(flag, zero);
            }
        }
        break;
    }
    state = ACTOR_STATE(a);
    /* nudge: keep the tail's reload out of the jump into the shared call */
    asm volatile("" ::: "memory");
check:
    if (state != DOOR_CLOSING)
        d->blocked = 0;
}
