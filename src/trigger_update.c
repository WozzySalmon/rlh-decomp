/* trigger_update 0x19e850: one update of a trigger (the port's
 * script-rules.md, "The NPC-watching forms"): actors of a type near it,
 * or every nearby character on its own edge, or the one watched actor. */
#include "actor.h"
#include "trigger.h"

int trigger_tick(Trigger *trigger, Actor *actor);
void trigger_fire(Trigger *trigger, Actor *actor);
void trigger_actor_edge(Trigger *trigger, Actor *actor);

void trigger_update(Trigger *trigger)
{
    ActorQuery query;
    Actor *actor;
    int changed = 0, seen;

    if (trigger->actor_type) {
        seen = 0;
        actor_query_init_ret(&query, 0, &trigger->search_centre, trigger->search_radius, 0.0f);
        actor_query_set_field_28(&query, trigger->actor_type);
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
        return;
    } else {
        actor = actor_by_decl_index(trigger->actor);
        if (!actor)
            return;
        changed = trigger_tick(trigger, actor);
    }
    if (changed)
        trigger_fire(trigger, actor);
}
