/* platform_step_stop 0x1cd558: UNCHECKED (match_check.py: NO MATCH, 81 words differ, ours 88 words, original 82; the logic is the original's but GCC lays out the loop and its register use differently: the original keeps the stop's data pointer in s2 and tests the loop at the bottom). walks the platform's chain of stops (first_stop, then each stop's next_link) to the stop it is at and stores the stops around it: forward (back == 0) target_stop = the stop after it (0 at the end of the chain) and previous_stop = the next stop after it that has an animation group; backward target_stop = the stop before it (0 if it is the first) and previous_stop = the last stop before it that has one (0 with no target). The walk ends at the end of the chain or one stop past the one found with a group. Reading verified from the disassembly; the names of the two stored stops follow platform.h (inferred). */
#include "platform.h"
#include "anim.h"

void platform_step_stop(Actor *platform, int back)
{
    PlatformData *d = PLATFORM(platform);
    Actor *current = d->current_stop;
    int index = d->first_stop;
    int empty = (index >> 31) != 0;
    Actor *before = 0;
    Actor *last;
    Actor *stop;
    PlatformSummonerData *sd;
    int found = 0;
    int done = 0;
    int was_found;

    last = empty ? 0 : actor_by_decl_index(index);
    if (!empty) {
        do {
            was_found = found;
            stop = actor_by_decl_index(index);
            sd = PLATFORM_SUMMONER(stop);
            if (stop == current) {
                found = 1;
                if (back) {
                    if (before) {
                        d->target_stop = before;
                        d->previous_stop = last;
                    } else {
                        d->target_stop = 0;
                        d->previous_stop = 0;
                    }
                    done = 1;
                } else {
                    if (sd->next_link < 0)
                        d->target_stop = 0;
                    else
                        d->target_stop = actor_by_decl_index(sd->next_link);
                }
            }
            index = sd->next_link;
            before = stop;
            if (stop->anim && stop->anim->group) {
                last = stop;
                if (was_found)
                    done = 1;
            }
            if (!back && (done || index < 0))
                d->previous_stop = stop;
            if (index < 0 || done)
                break;
        } while (1);
    }
}
