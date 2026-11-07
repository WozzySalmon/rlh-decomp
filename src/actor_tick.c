/* actor_tick 0x18e0f0: one update of an actor: message 0x7b may veto it,
 * then the timers, the kind's hooks and update function, the animation,
 * the move, message 0x43 for characters, its attached children and the
 * tint fade (message and flag roles inferred; the control flow verified). */
#include "actor_update.h"

#define TICK_VETO_MESSAGE 0x7b
#define MESSAGE_CHARACTER_TICK 0x43

void actor_tick(Actor *actor)
{
    int vetoed = 0;
    Actor *child;
    void (*update)(Actor *);
    unsigned int flags;

    actor_send_message(actor, actor, TICK_VETO_MESSAGE, (int)&vetoed, 0);
    if (vetoed)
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
    if (ACTOR_TINT_RISING(actor)) {
        float v = ACTOR_TINT_AMOUNT(actor) + ACTOR_TINT_RATE(actor);
        ACTOR_TINT_AMOUNT(actor) = v < 1.0f ? v : 1.0f;
    } else {
        float v = ACTOR_TINT_AMOUNT(actor) - ACTOR_TINT_RATE(actor);
        ACTOR_TINT_AMOUNT(actor) = v > 0.0f ? v : 0.0f;
    }
}
