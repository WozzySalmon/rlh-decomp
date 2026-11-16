/* girder_fall_step 0x1b34f0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the pivot is
 * read through a local pointer to f->pivot (pv->x, pv->y, pv->z), which GCC keeps in its own saved register).
 * One update of a girder's fall: refreshes joints
 * 2 and 3, turns it about the pivot by the slot's z angle and then its y
 * angle (degrees to 2048ths, truncated), counts down; returns 1 once the
 * count has gone below 0. */
#include "girder.h"

int girder_fall_step(Actor *actor)
{
    GirderFall *f = &girder_falls[GIRDER_SLOT(actor)];
    RwV3d pivot;
    RwV3d *pv = &f->pivot;

    actor_joint_world_position(actor, 2, &f->joint2);
    actor_joint_world_position(actor, 3, &f->joint3);
    pivot.x = pv->x;
    pivot.y = pv->y;
    pivot.z = pv->z;
    actor_rotate_z_about_pivot(actor, (int)(f->turn_z * 2048.0f / 360.0f), &pivot);
    pivot.x = pv->x;
    pivot.y = pv->y;
    pivot.z = pv->z;
    actor_rotate_y_about_pivot(actor, (int)(f->turn_y * 2048.0f / 360.0f), &pivot);
    f->steps = f->steps - 1;
    return f->steps < 0;
}
