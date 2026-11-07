/* actor_free_model 0x18b180: releases an actor's collision body, model instance and armour record, clearing the links to them. */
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
        actor->anim = 0;
    }
    if (ACTOR_ARMOR(actor) != 0) {
        ((ArmorSlot *)ACTOR_ARMOR(actor))->in_use = 0;
        ACTOR_ARMOR(actor) = 0;
    }
}
