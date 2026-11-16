/* actor_hit_side 0x1a3b40: which side of the actor the point `from` is on: hit_side with the actor's position, its
 * facing axis, its right axis negated, and the two-way flag. An attached actor uses the attachment's position and
 * matrix (at and right rows) instead of its own forward (+0x80) and right (+0x60) (verified). */
#include "player.h"
#include "creature.h"
#include "attach.h"

int actor_hit_side(Actor *actor, RwV3d *from, int two_way)
{
    RwV3d facing, side;
    RwV3d *pos;
    RwMatrix *m;

    if (actor->attach)
        pos = actor_target_position(actor->attach);
    else
        pos = &actor->pos;
    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        facing = m->at;
    } else {
        facing = actor->forward;
    }
    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        side.x = -m->right.x;
        side.y = -m->right.y;
        side.z = -m->right.z;
    } else {
        side.x = -actor->right.x;
        side.y = -actor->right.y;
        side.z = -actor->right.z;
    }
    return hit_side(pos, &facing, &side, from, two_way);
}
