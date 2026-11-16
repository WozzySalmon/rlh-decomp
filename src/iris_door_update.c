/* iris_door_update 0x1b5a18: byte for byte the original's (match_check.py: MATCH, 2026-11-13: the dispatch is the
 * original's compare tree over the state, written as nested ifs with the state bodies after them, and the deform
 * record comes from the door data block's base, +0x78).
 * One update of an iris door (state in word 10).
 * Closed: opens (sound, open trigger set) when both triggers are set or someone is near. Opening: the
 * opening grows by the rate to 1, then open. Open: closes (sound) when the triggers are not both set and
 * nobody is near. Closing: the opening shrinks to 0, then closed and the open trigger clears. Every state
 * ends by reshaping the clump for the opening.
 * The ten gotos are needed for the match. The four state bodies sit one after another and fall into each
 * other (closed into opening, open into closing), and the clump reshape comes after all four, so a state
 * is a jump into the middle of that run and an early exit a jump past it. Written as a switch, the compiler
 * builds its own compare tree (113 words, 103 of them different). In a do/while for `break` the schedule
 * changes (117 words, 107 different). */
#include "iris_door.h"
#include "gameplay.h"

void iris_door_update(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    /* the deform index, word 30 of the data block: the original reads it off the block's base (d + 0x78), the same
     * word IRIS_DOOR_INDEX reads through the actor */
    IrisDoorDeform *deform = iris_door_deforms + *(int *)((char *)d + 0x78);

    /* the requested state in the original's compare order: open, then the split at 3, closed and opening below it,
     * 0x10 and closing above it. The state bodies follow. 0x10 is the locked-by-key state and leaves the door
     * alone, and so does any other state, such as the locked 0x8000 */
    if (d->requested == DOOR_OPEN)
        goto open;
    if (d->requested < 3) {
        if (d->requested == DOOR_CLOSED)
            goto closed;
        if (d->requested == DOOR_OPENING)
            goto opening;
    } else if (d->requested == 0x10) {
        goto out;
    } else if (d->requested < 17) {
        if (d->requested == DOOR_CLOSING)
            goto closing;
    }
    goto out;

closed:
    deform->opening = 0.0f;
    if (!(trigger_get(d->flag_a) && trigger_get(d->flag_b))
        && !iris_door_someone_near(actor))
        goto out;
    actor_play_sound(d->open_sound, actor, 0, 0.0f, 0.0f, 0);
    d->requested = DOOR_OPENING;
    trigger_set(d->open_flag, 1);
opening:
    deform->opening = deform->opening + deform->rate;
    if (deform->opening >= 1.0f)
        d->requested = DOOR_OPEN;
    goto out;
open:
    deform->opening = 1.0f;
    if (trigger_get(d->flag_a) && trigger_get(d->flag_b))
        goto out;
    if (iris_door_someone_near(actor))
        goto out;
    actor_play_sound(d->close_sound, actor, 0, 0.0f, 0.0f, 0);
    d->requested = DOOR_CLOSING;
closing:
    deform->opening = deform->opening - deform->rate;
    if (deform->opening <= 0.0f) {
        d->requested = DOOR_CLOSED;
        trigger_set(d->open_flag, 0);
    }
out:
    iris_door_deform(deform, actor->anim->clump);
    deform->opening_drawn = deform->opening;
}
