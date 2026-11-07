/* examine_update 0x101b48: the shared script entity update, then: with both its actors set, tells the "near"
 * actor (message 0x42, with the sent actor or none) when the watched actor enters or leaves its range (armed,
 * flags allowing); with a region set and armed and flags allowing, flashes the light while the player (or the
 * near actor) is in the region. */
#include "container.h"
#include "maths.h"
#include "burst.h"

void examine_update(Actor *actor)
{
    ExamineData *d = EXAMINE_DATA(actor);
    Actor *sent, *near_actor, *who;
    int inside;
    RwV3d position, flash_at;
    unsigned char colour[4];
    RwV3d *p;

    scriptent_update_common(actor);
    if (d->near_decl != -1 && d->sent_decl != -1) {
        inside = 0;
        sent = actor_by_decl_index(d->sent_decl);
        near_actor = actor_by_decl_index(d->near_decl);
        if (trigger_get(d->flag_a) && trigger_get(d->flag_b) && !trigger_get(d->flag_blocked)
            && d->armed && sent) {
            if (d->range == 0.0f) {
                inside = 1;
            } else {
                RwV3d *a = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                RwV3d *b = near_actor->attach ? actor_target_position(near_actor->attach) : &near_actor->pos;
                inside = vu0_distance(a, b) <= d->range;
            }
        }
        if (inside == d->near_told)
            return;
        d->near_told = inside;
        actor_send_message(near_actor, 0, 0x42, inside ? (int)sent : 0, 0);
        return;
    }
    if (d->region <= 0)
        return;
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
        return;
    if (!d->armed)
        return;
    who = actor_by_decl_index(d->near_decl);
    if (!who)
        who = controlled_actor;
    p = who->attach ? actor_target_position(who->attach) : &who->pos;
    position = *p;
    if (!region_contains_point(who->height + who->field_124, &position, d->region))
        return;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    position = *p;
    flash_at = position;
    colour[0] = (d->flash_colour >> 17) & 0x7f;
    colour[1] = ((unsigned int)d->flash_colour & 0xff00) >> 9;
    colour[2] = ((unsigned int)d->flash_colour & 0xff) >> 1;
    colour[3] = 0xff;
    flash_add(0.25f, actor, &flash_at, colour);
}
