/* platform_can_go_back 0x1cd6a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a zero
 * initialised result assigned before the test of first, not a ?: with a constant).
 * Whether the platform has another stop to go to. Without the flag, the current stop has a link (its link word is
 * not negative); with it, the first stop exists and is not the current one. */
#include "platform.h"

int platform_can_go_back(Actor *platform, int flag)
{
    PlatformData *d = PLATFORM(platform);
    Actor *current = d->current_stop;
    Actor *first = d->first_stop < 0 ? 0 : actor_by_decl_index(d->first_stop);
    int back;

    if (!flag)
        return ~PLATFORM_SUMMONER(current)->next_link >> 31 & 1;
    back = 0;
    if (first)
        back = first != current;
    return back;
}
