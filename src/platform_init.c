/* platform_init 0x1cd718: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts a platform: gives the actor the model group named by the first word of its data block if it has another,
 * then sets the data's enabled flag (+0x68). Claims: model word at data +0 (inferred, as npc_init does); enabled
 * := 1 (verified). */
#include "platform.h"

void platform_init(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);
    int model = *(int *)p;

    if (actor->model != model)
        actor_change_model(actor, model);
    p->enabled = 1;
}
