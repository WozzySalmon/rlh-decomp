/* iris_door_update 0x1b5a18: one update of an iris door (state in word 10).
 * Closed: opens (sound, open trigger set) when both triggers are set or
 * someone is near. Opening: the opening grows by the rate to 1, then open.
 * Open: closes (sound) when the triggers are not both set and nobody is
 * near. Closing: the opening shrinks to 0, then closed and the open trigger
 * clears. Then reshapes the clump for the opening. */
#include "iris_door.h"
#include "gameplay.h"

void iris_door_update(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    IrisDoorDeform *deform = IRIS_DOOR_DEFORM(actor);

    switch (d->requested) {
    case DOOR_CLOSED:
        deform->opening = 0.0f;
        if (!(trigger_get(d->flag_a) && trigger_get(d->flag_b))
            && !iris_door_someone_near(actor))
            break;
        actor_play_sound(d->open_sound, actor, 0, 0, 0.0f, 0.0f);
        d->requested = DOOR_OPENING;
        trigger_set(d->open_flag, 1);
        /* fall into opening */
    case DOOR_OPENING:
        deform->opening = deform->opening + deform->rate;
        if (deform->opening >= 1.0f)
            d->requested = DOOR_OPEN;
        break;
    case DOOR_OPEN:
        deform->opening = 1.0f;
        if (trigger_get(d->flag_a) && trigger_get(d->flag_b))
            break;
        if (iris_door_someone_near(actor))
            break;
        actor_play_sound(d->close_sound, actor, 0, 0, 0.0f, 0.0f);
        d->requested = DOOR_CLOSING;
        /* fall into closing */
    case DOOR_CLOSING:
        deform->opening = deform->opening - deform->rate;
        if (deform->opening <= 0.0f) {
            d->requested = DOOR_CLOSED;
            trigger_set(d->open_flag, 0);
        }
        break;
    }
    iris_door_deform(deform, actor->anim->clump);
    deform->opening_drawn = deform->opening;
}
