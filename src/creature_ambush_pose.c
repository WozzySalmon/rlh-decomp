/* creature_ambush_pose 0x11a2c8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the heading
 * is copied by an inline helper in both arms of the attach test, then scaled and subtracted by helpers).
 * The creature idles and takes the pose its ambush point asks for (CREATURE_STATE_AMBUSH,
 * CREATURE_STATE_AMBUSH_COVER or CREATURE_STATE_AMBUSH_BEHIND; random for pose 0; CREATURE_STATE_IDLE for a bad
 * pose; CREATURE_STATE_AMBUSH_COVER becomes CREATURE_STATE_AMBUSH unless its AI info has flag 0x20), then its move
 * target is the point's spot, or five units behind its own position along its heading. */
#include "creature_update.h"
#include "path.h"
#include "attach.h"
#include "rand.h"

static __inline__ void v3copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x; dst->y = src->y; dst->z = src->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = v->x * k;
    dst->y = v->y * k;
    dst->z = v->z * k;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

int creature_ambush_pose(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    AmbushPointData *d = AMBUSH_POINT_DATA(point);
    RwV3d *p;
    AiRecord *ai;
    struct AiInfo *info;
    RwV3d res, off, fwd;
    char *data = ACTOR_DATA(self);

    actor_start_idle(self);
    switch (d->pose) {
    case 0: {
        float r = rand_float_range(0.0f, 1.0f);

        if (r < 0.333f)
            creature->state = CREATURE_STATE_AMBUSH;
        else if (r < 0.667f)
            creature->state = CREATURE_STATE_AMBUSH_COVER;
        else
            creature->state = CREATURE_STATE_AMBUSH_BEHIND;
        break;
    }
    case 1:
        creature->state = CREATURE_STATE_AMBUSH_COVER;
        break;
    case 2:
        creature->state = CREATURE_STATE_AMBUSH;
        break;
    case 3:
        creature->state = CREATURE_STATE_AMBUSH_BEHIND;
        break;
    default:
        creature->state = CREATURE_STATE_IDLE;
        break;
    }
    ai = *(AiRecord **)(data + 228);
    info = ai->info;
    if (creature->state == CREATURE_STATE_AMBUSH_COVER && !(info->flags & 0x20))
        creature->state = CREATURE_STATE_AMBUSH;

    if (d->spot) {
        v3copy(&creature->move_target, d->spot);
        return;
    }
    p = self->attach ? actor_target_position(self->attach) : &self->pos;
    if (self->attach)
        v3copy(&fwd, &((RwMatrix *)path_point_position(self->attach))->at);
    else
        v3copy(&fwd, &self->forward);
    scale_vec3(&off, &fwd, 5.0f);
    sub_vec3(&res, p, &off);
    v3copy(&creature->move_target, &res);
}
