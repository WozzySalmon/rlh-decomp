/* platform_can_go_back 0x1cd6a0: whether the platform has another stop to go to. Without the flag, the current stop has a link (its link word is not negative); with it, the first stop exists and is not the current one. */
#include "platform.h"

int platform_can_go_back(Actor *platform, int flag)
{
    PlatformData *d = PLATFORM(platform);
    Actor *current = d->current_stop;
    Actor *first = d->first_stop < 0 ? 0 : actor_by_decl_index(d->first_stop);

    if (!flag)
        return ~PLATFORM_SUMMONER(current)->next_link >> 31 & 1;
    return first ? first != current : 0;
}
