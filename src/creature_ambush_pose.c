/* creature_ambush_pose 0x11a2c8: the creature idles and takes the pose its ambush point asks for (state 0x21, 0x22 or 0x23; random for pose 0; state 0xd for a bad pose; 0x22 becomes 0x21 unless its AI info has flag 0x20), then its move target is the point's spot, or five units behind its own position along its heading. */
#include "creature_update.h"
#include "path.h"
#include "attach.h"
#include "rand.h"

void creature_ambush_pose(Creature *creature, Actor *point)
{
    Actor *self = (Actor *)creature;
    AmbushPointData *d = AMBUSH_POINT_DATA(point);
    RwV3d *p, *f;
    RwV3d fwd;

    actor_start_idle(self);
    switch (d->pose) {
    case 1:
        creature->state = 0x22;
        break;
    case 2:
        creature->state = 0x21;
        break;
    case 3:
        creature->state = 0x23;
        break;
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
    default:
        creature->state = 0xd;
        break;
    }
    if (creature->state == 0x22 && !(((AiRecord *)creature->link)->info->flags & 0x20))
        creature->state = 0x21;

    if (d->spot) {
        creature->move_target = *d->spot;
        return;
    }
    p = self->attach ? actor_target_position(self->attach) : &self->pos;
    f = self->attach ? &path_point_position(self->attach)->at : &self->forward;
    fwd.x = f->x; fwd.y = f->y; fwd.z = f->z;
    creature->move_target.x = p->x - fwd.x * 5.0f;
    creature->move_target.y = p->y - fwd.y * 5.0f;
    creature->move_target.z = p->z - fwd.z * 5.0f;
}
