/* holo_target_update 0x130528: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the state
 * dispatch is an if chain in the order 1, 0, 2, 3 that jumps to labelled bodies in the order 0, 1, 2, 3 (a switch
 * compiles to a slti decision tree instead)).
 * Advances a holo target by its state: 0 hidden keeps bit 31 of the body's wall_kind set,
 * 1 rising waits for its clip, then sets state 2, clears that bit and loads the stand time
 * and the hit count, 2 up counts the timer down and lowers the target when it runs out,
 * and 3 lowered goes back to state 0 once its clip is done.
 * The four gotos stay for the match: the bodies have to come after the dispatch in the order 0, 1, 2, 3, and an
 * if/else chain that puts each body under its own test differs in 56 words. */
#include "gameplay.h"
#include "body.h"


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
    ((Body *)ACTOR_BODY(actor))->wall_kind |= 0x80000000;
    return;
rising:
    if (actor_clip_done(actor)) {
        ACTOR_STATE(actor) = 2;
        d->timer = d->time;
        d->hits_left = d->hits;
        body_word = (unsigned int *)&((Body *)ACTOR_BODY(actor))->wall_kind;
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
