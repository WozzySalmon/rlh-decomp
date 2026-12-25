/* scriptent_update_common 0x102748: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C:
 * the VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm
 * leaves $2 off its clobbers).
 * The VU0 distance fills two u_long128 blocks through a float pointer, so the actor position copies are read
 * back from their stack slots, and each position reaches its copy through a local pointer.
 * The common update of the script entities that need no use message (needs_use clear): when armed (state 1) and
 * its flags allow, and either it has no range or the controlled actor has its user type and is within range, it
 * sends itself message 0x29 (fire), sets its output flag and clears the other. */
#include "scriptent.h"

void scriptent_update_common(Actor *actor)
{
    ScriptEntData *d = SCRIPTENT(actor);
    RwV3d a, b;
    RwV3d *p, *q;
    int fire;

    if (ACTOR_STATE(actor) != SCRIPTENT_READY)
        return;
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
        return;
    fire = (d->needs_use == 0);
    if (d->range != 0.0f) {
        if (d->needs_use == 0 && d->user_type == controlled_actor->type) {
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            a.x = p->x; a.y = p->y; a.z = p->z;
            q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
            b.x = q->x; b.y = q->y; b.z = q->z;
            fire = vec3_distance_inline(&a, &b) <= d->range;
        } else {
            fire = 0;
        }
    }
    if (fire) {
        actor_send_message(actor, 0, 0x29, 0, 0);
        trigger_set(d->output_set, 1);
        trigger_set(d->output_clear, 0);
    }
}
