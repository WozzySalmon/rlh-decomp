/* platform_step_stop 0x1cd558: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 82 words, original 82; the two stores of stop into previous_stop at the end come in the other order: the original tests done first and next_link < 0 second, ours the reverse).
 * Walks the platform's chain of stops (first_stop, then each stop's next_link) to the stop it is at and stores the stops around it.
 * Forward (back == 0) target_stop = the stop after it (0 at the end of the chain); backward target_stop = the stop before it (with
 * previous_stop 0 too when it is the first). previous_stop is the stop the walk ends at: forward, the first stop after the one found
 * with an animation group (the last of the chain when none has one); backward, the last stop before the one found with an animation
 * group, starting from the first stop itself (0 when there is none). The walk ends at the end of the chain or at that stop (verified
 * from the words; the roles of the two stored stops follow platform.h, inferred).
 */
#include "platform.h"
#include "anim.h"

void platform_step_stop(Actor *platform, int back)
{
    int found = 0;
    PlatformData *d = PLATFORM(platform);
    Actor *current = d->current_stop;
    int index = d->first_stop;
    int empty = (index >> 31) != 0;
    Actor *last = 0;
    Actor *previous = empty ? 0 : actor_by_decl_index(index);
    Actor *stop;
    PlatformSummonerData *sd;
    int done = 0;
    int was_found;

    if (empty)
        return;
    for (;;) {
        was_found = found;
        stop = actor_by_decl_index(index);
        sd = PLATFORM_SUMMONER(stop);
        if (stop == current) {
            found = 1;
            if (back) {
                if (last) {
                    d->target_stop = last;
                    d->previous_stop = previous;
                } else {
                    d->target_stop = 0;
                    d->previous_stop = 0;
                }
                done = 1;
            } else {
                if (sd->next_link >= 0)
                    d->target_stop = actor_by_decl_index(sd->next_link);
                else
                    d->target_stop = 0;
            }
        }
        last = stop;
        if (stop->anim && stop->anim->group) {
            previous = stop;
            if (was_found)
                done = 1;
        }
        index = sd->next_link;
        if (!back && (index < 0 || done))
            d->previous_stop = stop;
        if (sd->next_link < 0 || done)
            break;
    }
}
