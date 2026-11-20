/* creature_ambush_pose 0x11a2c8: UNCHECKED (match_check.py: NO MATCH, 40 words differ, ours 122 words, original
 * 124; the heading read keeps x in $f0 where the original has $f1 (the pattern of actor_aim_at_target), and GCC
 * forwards the stored heading where the original reloads it from its stack copy (2 words shorter); 2026-11-20: was
 * a forced match, its register pin and empty asm dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the kind data base (ACTOR_DATA) is built once and the creature's AI record is read off it before the
 * state test, the pose switch lists its cases 0,1,2,3,default, the heading copy puts the x load in each arm of the
 * attach test, the scale 5.0 is a named local loaded after the heading copy, the three temporaries are declared
 * result, offset, heading, and the result is built in locals; two compiler nudges: an empty asm with a memory
 * clobber after the heading copy (the original reloads it from its stack slot) and a $f1 pin for the heading's x.
 * The creature idles and takes the pose its ambush point asks for
 * (CREATURE_STATE_AMBUSH, CREATURE_STATE_AMBUSH_COVER or
 * CREATURE_STATE_AMBUSH_BEHIND; random for pose 0; CREATURE_STATE_IDLE for a
 * bad pose; CREATURE_STATE_AMBUSH_COVER becomes CREATURE_STATE_AMBUSH unless
 * its AI info has flag 0x20), then its move target is the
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
    float fx;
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
    k = 5.0f;
    off.x = fwd.x * k; off.y = fwd.y * k; off.z = fwd.z * k;
    rx = p->x - off.x; ry = p->y - off.y; rz = p->z - off.z;
    res.x = rx; res.y = ry; res.z = rz;
    v3copy(&creature->move_target, &res);
}
