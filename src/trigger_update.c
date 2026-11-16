/* trigger_update 0x19e850: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the two arms without
 * an early return, falling to the changed test, and seen cleared after the setter so the first call's setup
 * schedules as the original's).
 * One update of a trigger (the port's
 * script-rules.md, "The NPC-watching forms"): actors of a type near it,
 * or every nearby character on its own edge, or the one watched actor.
 * No arm returns early: the actor-type arm leaves `changed` 0 when no one is
 * left, and the other two arms fall to the `if (changed)` with it still 0,
 * as the original's branches do (inferred from the disassembly); `seen = 0`
 * is written after the setter, where the original's schedule has it. */
#include "actor.h"
#include "trigger.h"


void trigger_update(Trigger *trigger)
{
    ActorQuery query;
    Actor *actor;
    int changed = 0, seen;

    if (trigger->actor_type) {
        actor_query_init_ret(&query, 0, &trigger->search_centre, trigger->search_radius, 0.0f);
        actor_query_set_field_28(&query, trigger->actor_type);
        seen = 0;
        while (!changed && (actor = actor_query_iterate(&query)) != 0) {
            changed = trigger_tick(trigger, actor);
            seen = 1;
        }
        if (!seen && trigger->inside) {    /* none left near it: it leaves */
            trigger->inside = 0;
            changed = 1;
        }
    } else if (trigger->each_actor) {
        actor_query_init_ret(&query, 0, &trigger->search_centre, trigger->search_radius, 0.0f);
        actor_query_set_filter(&query, QUERY_CHARACTERS);
        while ((actor = actor_query_iterate(&query)) != 0)
            trigger_actor_edge(trigger, actor);
    } else {
        actor = actor_by_decl_index(trigger->actor);
        if (actor)
            changed = trigger_tick(trigger, actor);
    }
    if (changed)
        trigger_fire(trigger, actor);
}
