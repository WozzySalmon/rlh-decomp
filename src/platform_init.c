/* platform_init 0x1cd718: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts a platform: gives the actor the model group named by the first word of its data block if it has another,
 * then sets the data's enabled flag (+0x68). Claims: the model group, the block's first word (verified use: it goes
 * to actor_change_model, as npc_init's does); enabled := 1 (verified). */
#include "platform.h"

void platform_init(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);
    int model = p->model;

    if (actor->model != model)
        actor_change_model(actor, model);
    p->enabled = 1;
}
