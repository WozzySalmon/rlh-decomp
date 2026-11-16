/* platform_summoner_init 0x1cf378: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts a summoner stop: gives the actor the model group named by the first word of its data block if it has
 * another, then sets enabled (+0x30) and clears the word at +0x34 (the platform that owns it). The first word is the
 * model group it hands actor_change_model (verified use); the rest is verified from the words. */
#include "platform.h"

void platform_summoner_init(Actor *actor)
{
    PlatformSummonerData *p = PLATFORM_SUMMONER(actor);
    int model = p->model;

    if (actor->model != model)
        actor_change_model(actor, model);
    p->platform = 0;
    p->enabled = 1;
}
