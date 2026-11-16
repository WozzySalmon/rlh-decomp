/* world_add_sway 0x19f5f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers an actor for vertex sway (verified: disassembly); a kind 0x15 prop's amplitude is its
 * sway_amplitude (verified use). */
#include "gameplay.h"
#include "actor_kind.h"
#include "sway.h"
#include "system.h"
#include "mem.h"
#include "model.h"

OWN(0x410240, int sway_initialised);   /* set when the table is first initialised (verified) */

void world_add_sway(Actor *actor)
{
    SwayRecord *sway;
    int i;
    void *skin;
    char *atomic;

    if (!sway_initialised)
        sway_initialised = sway_init();
    sway = sway_find(actor);
    if (sway) {
        if (actor->update != sway_update_actor) {
            sway->hook = actor->update;
            *(void (**)(Actor *))((char *)actor + 0xbc) = sway_update_actor;   /* Actor.update: through a cast, the field form moves the load */
            sway->tick = 0;
        }
        return;
    }
    for (i = 0; i < 10; i++)
        if (!sway_table[i].used)
            break;
    if (i == 10)
        return;
    sway = &sway_table[i];
    memset(sway, 0, 52);
    if (actor->kind == KIND_BIOGROWTH) {
        float *data = (float *)(ACTOR_DATA(actor));

        actor_change_model(actor, *(int *)data);
        sway->amplitude = data[5];
        sway->rate_a = 1024.0f / (data[6] * 30.0f);
        sway->rate_b = 1024.0f / (data[7] * 30.0f);
    } else if (actor->kind == KIND_PROP) {
        sway->amplitude = ((PropData *)ACTOR_DATA(actor))->sway_amplitude;
        sway->rate_a = 1.7964913f;
        sway->rate_b = 9.006157f;
    } else {
        sway->amplitude = 0.1f;
        sway->rate_a = 1.7964913f;
        sway->rate_b = 9.006157f;
    }
    sway->actor = actor;
    if (actor->update != sway_update_actor) {
        sway->hook = actor->update;
        actor->update = sway_update_actor;
    }
    if (actor->destroy != sway_remove) {
        sway->destroy_hook = actor->destroy;
        actor->destroy = sway_remove;
    }
    if (actor->free_hook != sway_remove_alt) {
        sway->free_hook = actor->free_hook;
        actor->free_hook = sway_remove_alt;
    }
    skin = model_find_skin(actor->anim->clump);
    atomic = model_first_atomic(actor->anim->clump);
    if (skin || atomic) {
        char *geometry = ATOMIC_GEOMETRY(atomic);
        int count = ((RpGeometry *)geometry)->numVertices;

        sway_build_spline(count, ((RpGeometry *)geometry)->morphTarget->verts, &sway->weld);
        sway->last = mem_alloc_tracked(count * 4);
        memset(sway->last, 0, count * 4);
    }
    sway->used = 1;
    *(int *)((char *)sway + 4) = 1;   /* open: SwayRecord's unknown_04 (sway_add_scope clears it) */
}
