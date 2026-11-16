/* creature_ambush_pose 0x11a2c8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the kind
 * data base (ACTOR_DATA) is built once and the creature's AI record is read off it before the state test, the pose
 * switch lists its cases 0,1,2,3,default, the heading copy puts the x load in each arm of the attach test, the
 * scale 5.0 is a named local loaded after the heading copy, the three temporaries are declared result, offset,
 * heading, and the result is built in locals; two compiler nudges: an empty asm with a memory clobber after the
 * heading copy (the original reloads it from its stack slot) and a $f1 pin for the heading's x).
 * The creature idles and takes the pose its ambush point asks for (state 0x21, 0x22 or 0x23; random for pose 0;
 * state 0xd for a bad pose; 0x22 becomes 0x21 unless its AI info has flag 0x20), then its move target is the
 * point's spot, or five units behind its own position along its heading. */
#include "creature_update.h"
#include "path.h"
#include "attach.h"
#include "rand.h"

static __inline__ void v3copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x; dst->y = src->y; dst->z = src->z;
}

void creature_ambush_pose(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    AmbushPointData *d = AMBUSH_POINT_DATA(point);
    RwV3d *p, *f;
    float rx, ry, rz;
    AiRecord *ai;
    float k;
    register float fx asm("$f1");   /* nudge: the original loads the heading's x into $f1 in each arm */
    struct AiInfo *info;
    RwV3d res, off, fwd;
    char *data = ACTOR_DATA(self);

    actor_start_idle(self);
    switch (d->pose) {
    case 0: {
        float r = rand_float_range(0.0f, 1.0f);

        if (r < 0.333f)
            creature->state = 0x21;
        else if (r < 0.667f)
            creature->state = 0x22;
        else
            creature->state = 0x23;
        break;
    }
    case 1:
        creature->state = 0x22;
        break;
    case 2:
        creature->state = 0x21;
        break;
    case 3:
        creature->state = 0x23;
        break;
    default:
        creature->state = 0xd;
        break;
    }
    ai = *(AiRecord **)(data + 228);
    info = ai->info;
    if (creature->state == 0x22 && !(info->flags & 0x20))
        creature->state = 0x21;

    if (d->spot) {
        v3copy(&creature->move_target, d->spot);
        return;
    }
    p = self->attach ? actor_target_position(self->attach) : &self->pos;
    if (self->attach) {
        f = &path_point_position(self->attach)->at;
        fx = f->x;
        fwd.x = fx;
    } else {
        f = &self->forward;
        fx = f->x;
        fwd.x = fx;
    }
    fwd.y = f->y; fwd.z = f->z;
    asm volatile("" ::: "memory");   /* nudge: the original reloads the heading from its stack copy; GCC would forward the stored values */
    k = 5.0f;
    off.x = fwd.x * k; off.y = fwd.y * k; off.z = fwd.z * k;
    rx = p->x - off.x; ry = p->y - off.y; rz = p->z - off.z;
    res.x = rx; res.y = ry; res.z = rz;
    v3copy(&creature->move_target, &res);
}
