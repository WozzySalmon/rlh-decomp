/* platform_route_to 0x1cd460: sets the platform's next stop on the way to
 * `target`, a stop. At the target already: no target stop, no destination.
 * Else it walks the platform's chain of stops (first_stop, then each stop's
 * next_link); at the stop it is on, the next stop is the one after it, or
 * the one before it when the target came earlier in the chain. Destination
 * (the field platform.h calls previous_stop) is `target` when a target stop
 * was found, else 0 (verified). */
#include "platform.h"

void platform_route_to(Actor *target, Actor *platform)
{
    PlatformData *d = PLATFORM(platform);
    Actor *here = d->current_stop;
    Actor *before = 0;
    int seen_target = 0;
    int found_here = 0;
    int index;

    if (here == target) {
        d->previous_stop = 0;
        d->target_stop = 0;
        return;
    }
    index = d->first_stop;
    if (index >= 0) {
        do {
            Actor *stop = actor_by_decl_index(index);

            if (stop == target) {
                seen_target = 1;
            } else if (stop == here) {
                found_here = 1;
                if (seen_target) {
                    d->target_stop = before;
                } else if (PLATFORM_SUMMONER(stop)->next_link < 0) {
                    d->target_stop = 0;
                } else {
                    d->target_stop = actor_by_decl_index(PLATFORM_SUMMONER(stop)->next_link);
                }
            }
            index = PLATFORM_SUMMONER(stop)->next_link;
            before = stop;
        } while (index >= 0 && !found_here);
    }
    if (d->target_stop)
        d->previous_stop = target;
    else
        d->previous_stop = 0;
}
