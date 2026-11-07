/* actor_tick_timers 0x18df70: for the player, NPCs and creatures (kinds
 * 5 to 7) steps the cooldown (falls 1/600 a tick) and the fade-in (rises
 * 1/600 a tick), then sets the actor's tint colour and its animation rate
 * from the fade (inferred; the arithmetic is verified). */
#include "actor_update.h"

#define TICK 0.0016666668f   /* just above 1/600: the bits 0x3ada740f (1/600 itself rounds to ...0e) */
#define FADE_HIDDEN 0x2
#define FADE_BITS   0x12

void actor_tick_timers(Actor *actor)
{
    ActorFadeData *d = ACTOR_FADE(actor);

    if ((unsigned int)(actor->kind - 5) >= 3)
        return;
    if (d->cooldown > 0.0f) {
        d->cooldown = d->cooldown - TICK;
        if (d->cooldown < 0.0f)
            d->cooldown = 0.0f;
    }
    if (d->fade_in >= 1.0f)
        return;
    if (d->fade_in < 0.0f) {
        d->fade_in = 0.0f;
        actor->flags2 |= FADE_HIDDEN;
    } else {
        d->fade_in = d->fade_in + TICK;
    }
    if (d->fade_in >= 1.0f) {
        d->fade_in = 1.0f;
        actor->flags2 &= ~FADE_BITS;
    }
    if (actor->flags2 & 0x10) {
        actor->tint = 0x00ffffff;
    } else {
        int g = (int)(d->fade_in * 128.0f);
        int b = (int)(d->fade_in * 192.0f);
        actor->tint = ((b + 0x3f) & 0xff) + (((g + 0x7f) & 0xff) << 8) + 0xff0000;
    }
    if (actor->flags2 & FADE_HIDDEN)
        actor->anim->rate = 0.0f;
    else
        actor->anim->rate = d->fade_in;
}
