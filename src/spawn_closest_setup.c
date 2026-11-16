/* spawn_closest_setup 0x104828: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * First update of the spawn-closest entity: counts the kind-1 actors whose declaration index (+0x1d8) names this
 * actor, allocates a list for that many, fills it with the kind-1 actors that answer message 0x78 (120) with a
 * nonzero value and sets the list's count to those (verified: disassembly; roles inferred). The same walk as
 * door_spawn_setup. */
#include "spawner.h"
#include "actor_kind.h"

/* The original ignores actor_send_message's result (as door_spawn_setup.c notes). */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

void spawn_closest_setup(Actor *actor)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    int i;
    int count = 0;
    Actor **list;

    for (i = 0; i < *actor_list_count; i++) {
        if (actor_list_at(&actor_list_pool, i)->kind == KIND_ACTOR_SPAWN) {
            if (actor_by_decl_index(ACTOR_FIELD(actor_list_at(&actor_list_pool, i), int, 0x1d8)) == actor)
                count++;
        }
    }
    d->list_count = count;
    list = (Actor **)mem_alloc_tracked(count * 4);
    d->list = list;
    count = 0;
    for (i = 0; i < *actor_list_count; i++) {
        if (actor_list_at(&actor_list_pool, i)->kind == KIND_ACTOR_SPAWN) {
            int answer = 0;

            send_message(actor_list_at(&actor_list_pool, i), actor, 120, (int)&answer, 0);
            if (answer) {
                list[count] = actor_list_at(&actor_list_pool, i);
                count++;
            }
        }
    }
    d->list_count = count;
}
