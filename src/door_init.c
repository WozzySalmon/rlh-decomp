/* door_init 0x12a1a8: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Starts a door (verified: disassembly): gives it its model, copies its position (or its attachment's) to the spawn
 * position, sets the open trigger to 1 when its requested state is open and 0 otherwise. If world_section_ahead or
 * world_section_behind (data words 1 and 14) is unset it finds them: the sections at the door's centre one unit
 * ahead and behind along its forward axis. Registers the portal unless the trigger is 255 or both are equal.
 */
#include "door.h"
#include "portal.h"
#include "path.h"

static __inline__ void vec_copy(RwV3d *dst, const RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec_add(RwV3d *out, const RwV3d *a, const RwV3d *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void vec_sub(RwV3d *out, const RwV3d *a, const RwV3d *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void door_init(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    RwV3d *pos;
    RwV3d *dst;
    RwV3d *pos2;
    RwV3d off;
    RwV3d q;
    RwV3d p;
    RwV3d dir;
    RwV3d *fwd;
    float fx;

    actor_change_model(actor, ACTOR_FIELD(actor, int, 0x168));
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    dst = &d->spawn_pos;
    dst->x = pos->x;
    dst->y = pos->y;
    /* nudge: reusing fx for spawn_pos.z allocates fx to $f1 for the forward x copy below */
    fx = pos->z;
    dst->z = fx;
    if (d->requested == DOOR_OPEN)
        trigger_set(d->open_flag, 1);
    else
        trigger_set(d->open_flag, 0);
    if (d->world_section_ahead == -1 || d->world_section_behind == -1) {
        pos2 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        vec_copy(&p, pos2);
        p.y += actor->height * 0.5f;
        /* nudge: writing dir in both arms lets GCC cross-jump the y/z copies while reloading dir for off */
        if (actor->attach) {
            RwMatrix *m = path_point_position(actor->attach);
            fx = m->at.x;
            dir.x = fx;
            fwd = &m->at;
            dir.y = fwd->y;
            dir.z = fwd->z;
        } else {
            fx = actor->forward.x;
            dir.x = fx;
            fwd = &actor->forward;
            dir.y = fwd->y;
            dir.z = fwd->z;
        }
        vec_copy(&off, &dir);
        vec_add(&q, &p, &off);
        d->world_section_ahead = world_section_at_fn(&q, -1);
        vec_sub(&q, &p, &off);
        d->world_section_behind = world_section_at_fn(&q, -1);
    }
    if (d->open_flag != 255 && d->world_section_ahead != d->world_section_behind)
        door_register_portal(actor);
}
