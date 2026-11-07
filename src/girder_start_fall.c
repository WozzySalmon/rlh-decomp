/* girder_start_fall 0x1b31d8: takes the next of 4 fall slots for the girder
 * and works out its fall: the drop from joint 3 to the floor (at most 5), the
 * number of updates it takes (sqrt(2 x drop / 9.8066) x 15 + 0.5) and the two
 * turn rates (80 / steps about y, the change of asin over the drop about z). */
#include "girder.h"
#include "maths.h"
#include "system.h"
#include "collision.h"

void girder_start_fall(Actor *actor)
{
    GirderFall *f = &girder_falls[girder_next_slot];
    RwV3d neg, pos, *p;
    RwMatrix *m;
    float drop, d, root, a0, a1;
    int steps;

    GIRDER_SLOT(actor) = girder_next_slot;
    if (actor->attach) {
        p = path_point_position(actor->attach);   /* a matrix; its first row is read */
    } else {
        p = &actor->right;
    }
    neg.x = -p->x;
    neg.y = -p->y;
    neg.z = -p->z;
    f->zero_scaled.x = neg.x * 0.0f;
    f->zero_scaled.y = neg.y * 0.0f;
    f->zero_scaled.z = neg.z * 0.0f;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    f->floor_height = collision_floor_height_below(&pos, 0, 10.0f);
    actor_joint_world_position(actor, 2, &f->joint2);
    actor_joint_world_position(actor, 3, &f->joint3);

    drop = f->joint3.y - f->floor_height;
    f->pivot.x = 0.0f;
    f->pivot.z = 2.5f;
    f->pivot.y = 0.0f;
    if (5.0f < drop)
        drop = 5.0f;
    root = vu0_sqrt((drop + drop) / 9.8066f);
    d = f->joint2.y - f->joint3.y;
    steps = (int)(root * 0.5f * 30.0f + 0.5f);
    f->steps = steps;
    f->turn_y = 80.0f / (float)steps;
    a0 = asinf(d / 5.0f);
    a1 = asinf((d + drop) / 5.0f);
    f->turn_z = (a1 - a0) * 57.295776f * 1.3f / (float)f->steps;

    m = actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)&actor->right;
    f->start_matrix = *m;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    f->start_position.x = p->x;
    f->start_position.y = p->y;
    f->start_position.z = p->z;
    girder_next_slot = (girder_next_slot + 1) % 4;
}
