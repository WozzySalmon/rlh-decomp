/* holo_target_update 0x130528: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the state
 * dispatch is an if chain in the order 1, 0, 2, 3 that jumps to labelled bodies in the order 0, 1, 2, 3 (a switch
 * compiles to a slti decision tree instead)).
 * A holo target's states: 0 hidden (body bit 31
 * kept set), 1 rising (when the clip is done: state 2, the hit count and
 * timer loaded, bit 31 cleared), 2 up (the timer runs out: lowered), 3
 * lowered (when its clip is done: state 0). */
#include "gameplay.h"


void holo_target_update(Actor *actor)
{
    HoloTargetData *d = HOLO_TARGET_DATA(actor);
    unsigned int *body_word;

    if (ACTOR_STATE(actor) == 1)
        goto rising;
    if (ACTOR_STATE(actor) == 0)
        goto hidden;
    if (ACTOR_STATE(actor) == 2)
        goto up;
    if (ACTOR_STATE(actor) == 3)
        goto lowered;
    return;

hidden:
    *(unsigned int *)((char *)ACTOR_BODY(actor) + 0x154) |= 0x80000000;
    return;
rising:
    if (actor_clip_done(actor)) {
        ACTOR_STATE(actor) = 2;
        d->timer = d->time;
        d->hits_left = d->hits;
        body_word = (unsigned int *)((char *)ACTOR_BODY(actor) + 0x154);
        *body_word &= 0x7fffffff;
    }
    return;
up:
    d->timer = d->timer - 0.033333335f;
    if (d->timer < 0.0f)
        holo_target_lower(actor, 0);
    return;
lowered:
    if (actor_clip_done(actor))
        ACTOR_STATE(actor) = 0;
}
