/* platform_summoner_serialize 0x1cf588: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads a platform summoner:
 * the actor base, then the reference to its platform; on a load with a
 * platform, flag 2 of the actor's flags is cleared. Returns the bytes used
 * (verified). */
#include "platform.h"
#include "save.h"

int platform_summoner_serialize(Actor *actor, int mode, char *buffer)
{
    PlatformSummonerData *d = PLATFORM_SUMMONER(actor);
    char *start = buffer;

    buffer += serialize_actor_base(actor, buffer, mode);
    buffer += serialize_block(&d->platform, buffer, mode);
    if ((mode & 2) && d->platform)
        actor->flags &= ~2;
    return buffer - start;
}
