/* actor_free_model 0x18b180: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/actor_free_model.c)).
 * Releases an actor's collision body, model instance and armour record, clearing the links to them. */
#include "actor_create.h"

void actor_free_model(Actor *actor)
{
    if (actor->body != 0) {
        body_pool_release(actor->body);
        actor->body = 0;
    }
    if (actor->anim != 0) {
        if (actor->anim->clump != 0) {
            model_instance_free(actor->anim);
            actor->anim->has_model_flag = 0;
        } else {
            actor->anim->has_model_flag = 0;
        }
        /* nudge: both arms clear anim; the test (always true, actor isn't 0) shapes the code as the original's */
        if (actor || actor->anim)
            actor->anim = 0;
        else
            actor->anim = 0;
    }
    if (ACTOR_ARMOR(actor) != 0) {
        ((ArmorSlot *)ACTOR_ARMOR(actor))->in_use = 0;
        ACTOR_ARMOR(actor) = 0;
    }
}
