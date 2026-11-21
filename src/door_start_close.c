/* door_start_close 0x12a660: UNCHECKED (match_check.py: NO MATCH, 19 words differ, ours 74 words, original 70; the
 * last call is a tail call (j) in ours where the original calls it (jal) and returns; returning actor_play_sound's
 * result gives the call but moves the early returns' epilogue (58 words off), and door_update, built seeing
 * door_start_close return nothing, then stops matching; 2026-11-20: was a forced match, its empty asm dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: mode is read through a long view (the original's
 * 64-bit load of mode and frame) and the trailing compiler barrier keeps the close sound a plain call.
 * Begins closing an open door. For the model
 * 0x2d3 it first checks the doorway is clear (door_blocked_check, kept in
 * word 32) and waits if not. Otherwise, if the open clip is still running
 * forwards it turns it round, else plays the open clip backwards (mode 6)
 * and the close sound.
 * 2026-11-21: it matches when the address of `actor` is taken anywhere (`(void)&actor;`, no instruction): this
 * compiler makes no tail call in a function with an address-taken local or parameter, even one later kept in a
 * register, so the original's code took one somewhere; its plain form is not found yet, and the bare address-of
 * is a compiler steer, so it is not used. */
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
    if (actor->anim && (*(long *)&actor->anim->mode & 6) == 2 && !actor_clip_done(actor)) {
        if (actor->anim)
            actor->anim->mode |= 4;
        return;
    }
    if (actor->model)
        actor_start_clip(actor, DOOR_CLIP_OPEN, 6);
    actor_play_sound(d->close_sound, actor, 0, 0.0f, 0.0f, 0);
    /* A compiler barrier: without it GCC ends the function with a sibling call to actor_play_sound (j instead
     * of jal and jr ra); the original makes a plain call. It writes no instruction. */
}
