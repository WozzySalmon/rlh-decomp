/* examine_update 0x101b48: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * The shared script entity update, then: with both its actors set, tells the "near" actor (message 0x42, with the
 * sent actor or none) when the watched actor enters or leaves its range (armed, flags allowing); with a region set
 * and armed and flags allowing, flashes the light while the player (or the near actor) is in the region. */
#include "container.h"
#include "maths.h"
#include "burst.h"

/* The region test and flash (inferred: its locals sit at the same 0, 16 and 32 as the nearness check's). */
static __inline__ void examine_flash(Actor *actor, ExamineData *d, Actor *who)
{
    RwV3d position;
    RwRGBA colour;
    RwV3d flash_at;
    RwV3d *p, *q;

    p = who->attach ? actor_target_position(who->attach) : &who->pos;
    position.x = p->x; position.y = p->y; position.z = p->z;
    if (!region_contains_point(&position, who->height + who->box_centre_y, d->region))
        return;
    q = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    position.x = q->x; position.y = q->y; position.z = q->z;
    colour.blue = ((unsigned int)d->flash_colour & 0xff) >> 1;
    colour.green = ((unsigned int)d->flash_colour & 0xff00) >> 9;
    colour.red = ((unsigned int)d->flash_colour >> 17) & 0x7f;
    colour.alpha = 0xff;
    flash_at.x = position.x; flash_at.y = position.y; flash_at.z = position.z;
    flash_add(0.25f, actor, &flash_at, (unsigned char *)&colour);
}

void examine_update(Actor *actor)
{
    ExamineData *d = EXAMINE_DATA(actor);
    Actor *sent, *near_actor, *who;
    int inside;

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
                RwV3d a, b;
                float t[8] __attribute__((aligned(16)));
                RwV3d *p, *q;
                float dist;

                p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                a.x = p->x; a.y = p->y; a.z = p->z;
                q = near_actor->attach ? actor_target_position(near_actor->attach) : &near_actor->pos;
                b.x = q->x; b.y = q->y; b.z = q->z;
                VU0_DISTANCE_T8(dist, t, a, b);
                inside = dist <= d->range;
            }
        }
        if (inside == d->near_told)
            return;
        d->near_told = inside;
        actor_send_message(near_actor, 0, MSG_LOOK_AT, inside ? (int)sent : 0, 0);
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
    examine_flash(actor, d, who);
}
