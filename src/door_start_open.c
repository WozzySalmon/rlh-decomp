/* door_start_open 0x12a490: begins opening a door that is closed or
 * closing: if its clip is running backwards and not done it just turns it
 * round, else plays the open clip once and the open sound; then sets the
 * door's open trigger (word 7) and sends message 1 to its linked door. */
#include "door.h"

void door_start_open(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    int state = ACTOR_STATE(actor);
    Actor *linked;

    if ((unsigned int)(state - 1) < 2 || state == DOOR_LOCKED_OPENING)
        return;
    if (actor->anim && (actor->anim->mode & 6) == 6 && !actor_clip_done(actor)) {
        if (actor->anim)
            actor->anim->mode &= ~4;
    } else {
        if (actor->model)
            actor_start_clip(actor, DOOR_CLIP_OPEN, 2);
        actor_play_sound(d->open_sound, actor, 0, 0.0f, 0.0f, 0);
    }
    trigger_set(d->open_flag, 1);
    if (d->linked_door == -1)
        return;
    linked = actor_by_decl_index(d->linked_door);
    actor_send_message(linked, actor, 1, 0, 0);
}
