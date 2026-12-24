/* door_start_close 0x12a660: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its second half
 * stands in a do-while, which keeps the last call a call).
 * Begins closing an open door. For the model 0x2d3 it first checks the doorway is clear (door_blocked_check, kept in
 * word 32) and waits if not. Otherwise, if the open clip is still running forwards it turns it round, else plays the
 * open clip backwards (mode 6) and the close sound. */
#include "door.h"

void door_start_close(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    int state;

    if (actor->anim) {
        if (actor->anim->frame == 0) {
            actor->anim->playing = 0;
            return;
        }
    }
    state = ACTOR_STATE(actor);
    if (state == DOOR_CLOSED || state == DOOR_LOCKED_CLOSING)
        return;
    if (d->blocked == 0 && state == DOOR_CLOSING)
        return;
    if (actor->model == DOOR_MODEL_BLOCKING)
        d->blocked = door_blocked_check(actor);
    if (d->blocked)
        return;
    /* The 64-bit read of mode is the original's wider view: it loads mode and frame together. */
    /* One pass of a do-while (inferred, likely a macro shared with the other door moves): with the bare statements GCC
     * turns the last call into a jump, and the original calls it and returns. */
    do {
        if (actor->anim && (*(long *)&actor->anim->mode & 6) == 2 && !actor_clip_done(actor)) {
            if (actor->anim)
                actor->anim->mode |= 4;
            return;
        }
        if (actor->model)
            actor_start_clip(actor, DOOR_CLIP_OPEN, 6);
        actor_play_sound(d->close_sound, actor, 0, 0.0f, 0.0f, 0);
    } while (0);
}
