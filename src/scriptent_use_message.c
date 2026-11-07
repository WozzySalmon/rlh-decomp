/* scriptent_use_message 0x102460: the "use" entity's message handler.
 * 0x2c (the player uses it): when armed (state 1) and needing a use, with
 * the right user type, its two flags set and its blocking flag clear, and
 * the user within range and in view, it sends itself message 0x29 (fire),
 * sets its output flag and clears the other. 0x2e sets its position, 0x2f
 * its matrix rows, 0x12 deletes it. Returns 1 when handled, 0 otherwise. */
#include "scriptent.h"

int scriptent_use_message(Actor *actor, int sender_arg, int message, void *data, void *data2)
{
    ScriptEntData *d = SCRIPTENT(actor);
    Actor *sender = (Actor *)sender_arg;
    float *v = (float *)data;

    if (message == 0x2c) {
        RwV3d *a, *b;

        if (ACTOR_STATE(actor) != 1 || !d->needs_use)
            return 1;
        if (actor->type != 0 && d->user_type != sender->type)
            return 1;
        if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
            return 1;
        a = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        b = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        if (d->range != 0.0f && !(vu0_distance(a, b) <= d->range))
            return 1;
        if (actor_in_view_cone((float)d->cone, sender, actor, 0)) {
            actor_send_message(actor, 0, 0x29, 0, 0);
            trigger_set(d->output_set, 1);
            trigger_set(d->output_clear, 0);
        }
        return 1;
    }
    if (message == 0x2e) {
        actor->pos.x = v[0];
        actor->flags |= ACTOR_MOVED;
        actor->pos.y = v[1];
        actor->pos.z = v[2];
        return 1;
    }
    if (message == 0x2f) {
        actor->right.x = v[0];
        actor->right.y = v[1];
        actor->right.z = v[2];
        actor->body_pos.x = v[4];
        actor->body_pos.y = v[5];
        actor->body_pos.z = v[6];
        actor->forward.x = v[8];
        actor->forward.y = v[9];
        actor->forward.z = v[10];
        return 1;
    }
    if (message != 0x12)
        return 0;
    actor_delete(actor);
    return 1;
}
