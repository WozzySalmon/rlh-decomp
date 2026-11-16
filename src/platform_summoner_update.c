/* platform_summoner_update 0x1cf3b8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * When its call flag is set, sends the platform message 1 and clears the flag. */
#include "platform.h"
#include "trigger.h"

void platform_summoner_update(Actor *actor)
{
    PlatformSummonerData *d = PLATFORM_SUMMONER(actor);

    if (trigger_get(d->call_flag)) {
        actor_send_message(d->platform, actor, MSG_START, 0, 0);
        trigger_set(d->call_flag, 0);
    }
}
