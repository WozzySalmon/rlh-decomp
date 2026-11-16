/* platform_route_to 0x1cd460: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the stop's own
 * +0x168 record built once, the early return's two stores written in the original's order, and the next_link test
 * written as the positive one).
 * Sets the platform's next stop on the way to
 * `target`, a stop. At the target already: no target stop, no destination.
 * Else it walks the platform's chain of stops (first_stop, then each stop's
 * next_link); at the stop it is on, the next stop is the one after it, or
 * the one before it when the target came earlier in the chain. Destination
 * (the field platform.h calls previous_stop) is `target` when a target stop
 * was found, else 0 (verified).
 *
 * The shapes the original's words need: the stop's own record at +0x168 is
 * built once and its next_link read off that base, the two stores of the
 * early return come out in the reverse of the natural order, and the
 * next_link test is written as the positive one. */
#include "platform.h"

void platform_route_to(Actor *target, Actor *platform)
{
    PlatformData *d = PLATFORM(platform);
    Actor *here = d->current_stop;
    Actor *before;
    int seen_target;
    int found_here;
    int index;

    if (here == target) {
        d->target_stop = 0;
        d->previous_stop = 0;
        return;
    }
    index = d->first_stop;
    found_here = 0;
    seen_target = 0;
    before = 0;
    if (index >= 0) {
        do {
            Actor *stop = actor_by_decl_index(index);
            PlatformSummonerData *s = PLATFORM_SUMMONER(stop);

            if (stop == target) {
                seen_target = 1;
            } else if (stop == here) {
                found_here = 1;
                if (seen_target)
                    d->target_stop = before;
                else if (s->next_link >= 0)
                    d->target_stop = actor_by_decl_index(s->next_link);
                else
                    d->target_stop = 0;
            }
            index = s->next_link;
            before = stop;
        } while (index >= 0 && !found_here);
    }
    if (d->target_stop)
        d->previous_stop = target;
    else
        d->previous_stop = 0;
}
