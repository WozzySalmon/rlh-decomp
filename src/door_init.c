/* door_init 0x12a1a8: UNCHECKED (match_check.py: NO MATCH, 63 words differ, ours 119 words, original 123; the original reloads the forward axis from its stack copy before using it and spills it again; ours keeps it in registers and copies it with different instructions after the first branch).
 * Starts a door (verified: disassembly): gives it its model, copies its position (or its attachment's) to the spawn
 * position, sets the open trigger to 1 when its requested state is open and 0 otherwise. If the world section words
 * (data words 1 and 14) are unset it finds them: the sections at the door's centre one unit ahead and behind along
 * its forward axis. Registers the portal unless the trigger is 255 or both sections are equal. */
#include "door.h"
#include "portal.h"
#include "path.h"

void door_init(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    int *words = (int *)d;   /* the data block as words: word 1 and word 14 are the two world sections the portal test compares (verified use; the DoorData fields are open) */
    RwV3d *pos;
    RwV3d *dst;
    RwV3d *pos2;
    RwV3d off;
    RwV3d q;
    RwV3d p;
    RwV3d dir;
    RwV3d *fwd;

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
    if (words[1] == -1 || words[14] == -1) {
        pos2 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        p.x = pos2->x;
        p.y = pos2->y;
        p.z = pos2->z;
        p.y += actor->height * 0.5f;
        fwd = actor->attach ? (RwV3d *)((char *)path_point_position(actor->attach) + 32) : &actor->forward;
        dir.x = fwd->x;
        dir.y = fwd->y;
        dir.z = fwd->z;
        off.x = dir.x;
        off.y = dir.y;
        off.z = dir.z;
        q.x = p.x + off.x;
        q.y = p.y + off.y;
        q.z = p.z + off.z;
        words[1] = world_section_at_fn(&q, -1);
        q.x = p.x - off.x;
        q.y = p.y - off.y;
        q.z = p.z - off.z;
        words[14] = world_section_at_fn(&q, -1);
    }
    if (d->open_flag != 255 && words[1] != words[14])
        door_register_portal(actor);
}
