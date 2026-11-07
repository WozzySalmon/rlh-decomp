/* scriptent_update_common 0x102748: the common update of the script
 * entities that need no use message (needs_use clear): when armed (state 1)
 * and its flags allow, and either it has no range or the controlled actor
 * has its user type and is within range, it sends itself message 0x29
 * (fire), sets its output flag and clears the other. */
#include "scriptent.h"

void scriptent_update_common(Actor *actor)
{
    ScriptEntData *d = SCRIPTENT(actor);
    int fire;

    if (ACTOR_STATE(actor) != SCRIPTENT_READY)
        return;
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
        return;
    if (d->range == 0.0f) {
        fire = (d->needs_use == 0);
    } else if (d->needs_use != 0) {
        fire = 0;
    } else if (d->user_type != controlled_actor->type) {
        fire = 0;
    } else {
        RwV3d *a, *b;
        a = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        b = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
        fire = vu0_distance(a, b) <= d->range;
    }
    if (fire) {
        actor_send_message(actor, 0, 0x29, 0, 0);
        trigger_set(d->output_set, 1);
        trigger_set(d->output_clear, 0);
    }
}
