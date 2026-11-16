/* actor_tick 0x18e0f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the tint branch
 * stores the new amount before clamping it, into a limit local and a result local, and three pinned locals give
 * the original's float registers ($f0 amount, $f1 rate) and the veto flag's $v0).
 * One update of an actor: message 0x7b may veto it,
 * then the timers, the kind's hooks and update function, the animation,
 * the move, message 0x43 for characters, its attached children and the
 * tint fade (message and flag roles inferred; the control flow verified). */
#include "actor_update.h"

#define TICK_VETO_MESSAGE 0x7b
#define MESSAGE_CHARACTER_TICK 0x43

void actor_tick(Actor *actor)
{
    /* Pins (declarations, not code): the original keeps the tint's new amount
     * in $f0, the rate it adds in $f1 and the veto flag it loads in $v0;
     * no source shape tried moved those registers off $f1/$f0 and $v1. */
    register float v asm("$f0");
    register float rate asm("$f1");
    float lim;
    float r;
    int vetoed = 0;
    Actor *child;
    void (*update)(Actor *);
    unsigned int flags;
    register int veto asm("$2");

    actor_send_message(actor, actor, TICK_VETO_MESSAGE, (int)&vetoed, 0);
    veto = vetoed;
    if (veto)
        return;
    actor->flags &= ~ACTOR_MOVED;
    actor_tick_timers(actor);
    if (actor->flags2 & 2)
        return;
    flags = actor->flags;
    if (flags & 1)
        return;
    if ((flags & 0xc) == 0xc)
        return;
    update = actor->update;
    if (update && !(flags & 4)) {
        if (actor->pre_update && (flags & 0x800000)) {
            actor->pre_update(actor);
            update = actor->update;
        }
        update(actor);
        actor->flags &= ~2;
        flags = actor->flags;
    }
    if (!(flags & 0x1000))
        actor_anim_tick(actor);
    actor_integrate(actor);
    if (actor->class_flags & 0x87)
        actor_send_message(actor, 0, MESSAGE_CHARACTER_TICK, 0, 0);
    actor->flags &= ~0x400;   /* (open: bit 0x400 is set elsewhere and cleared each tick) */
    for (child = actor->first_child; child; child = child->next_child)
        actor_tick(child);
    /* The original stores the new amount before clamping it, and clamps into
     * a limit local and the result local (checked: all 108 words). */
    if (ACTOR_TINT_RISING(actor)) {
        rate = ACTOR_TINT_RATE(actor);
        v = ACTOR_TINT_AMOUNT(actor) + rate;
        lim = 1.0f;
        ACTOR_TINT_AMOUNT(actor) = v;
        r = v < 1.0f ? v : lim;
    } else {
        rate = ACTOR_TINT_RATE(actor);
        v = ACTOR_TINT_AMOUNT(actor) - rate;
        lim = 0.0f;
        ACTOR_TINT_AMOUNT(actor) = v;
        r = v > 0.0f ? v : lim;
    }
    ACTOR_TINT_AMOUNT(actor) = r;
}
