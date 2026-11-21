/* door_init 0x12a1a8: UNCHECKED (match_check.py: NO MATCH, 25 words differ, ours 123 words, original 123; the
 * forward axis's stores and reloads are scheduled in a different order, with the q vector's address setup
 * earlier).
 * Starts a door (verified: disassembly): gives it its model, copies its position (or its attachment's) to the spawn
 * position, sets the open trigger to 1 when its requested state is open and 0 otherwise. If world_section_ahead or
 * world_section_behind (data words 1 and 14) is unset it finds them: the sections at the door's centre one unit
 * ahead and behind along its forward axis. Registers the portal unless the trigger is 255 or both are equal.
 *
 * Three forms here shape the instructions without changing the values: the forward axis is copied into dir and then
 * read through a float pointer, so GCC stores its three components and reloads them for off as the original does
 * instead of keeping them in registers; fx is loaded in both arms of the attach test and assigned after dir.y and
 * dir.z, which gives the original's $f1 for that load; and the position's components are read through the volatile
 * float views the file already had in the sums, which is the original's reload of them from their stack copy. */
#include "door.h"
#include "portal.h"
#include "path.h"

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
    dst->z = pos->z;
    if (d->requested == DOOR_OPEN)
        trigger_set(d->open_flag, 1);
    else
        trigger_set(d->open_flag, 0);
    if (d->world_section_ahead == -1 || d->world_section_behind == -1) {
        pos2 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        p.x = pos2->x;
        p.y = pos2->y;
        p.z = pos2->z;
        p.y += actor->height * 0.5f;
        if (actor->attach) {
            fwd = (RwV3d *)((char *)path_point_position(actor->attach) + 32);
            fx = fwd->x;
        } else {
            fwd = &actor->forward;
            fx = fwd->x;
        }
        dir.y = fwd->y;
        dir.z = fwd->z;
        dir.x = fx;
        {
            float *dv = (float *)&dir;
            off.x = dv[0];
            off.y = dv[1];
            off.z = dv[2];
        }
        q.x = *(volatile float *)&p.x + off.x;
        q.y = *(volatile float *)&p.y + off.y;
        q.z = *(volatile float *)&p.z + off.z;
        d->world_section_ahead = world_section_at_fn(&q, -1);
        q.x = p.x - off.x;
        q.y = p.y - off.y;
        q.z = p.z - off.z;
        d->world_section_behind = world_section_at_fn(&q, -1);
    }
    if (d->open_flag != 255 && d->world_section_ahead != d->world_section_behind)
        door_register_portal(actor);
}
