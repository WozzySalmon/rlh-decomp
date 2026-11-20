/* door_init 0x12a1a8: UNCHECKED (match_check.py: NO MATCH, 59 words differ, ours 120 words, original 123; without
 * the volatile local the direction vector's stack stores and reloads fold into registers (the original has three
 * words more), and its x is in f0 where the original has f1; 2026-11-20: was a forced match, its register pin,
 * empty asm and volatile local dropped by the owner's rule of 2026-11-19). The forced match's notes: an empty
 * memory-clobber asm after the dir.z store keeps the q address setup after the reloads.
 * Starts a door (verified: disassembly): gives it its model, copies its position (or its attachment's) to the spawn
 * position, sets the open trigger to 1 when its requested state is open and 0 otherwise. If world_section_ahead or
 * world_section_behind (data words 1 and 14) is unset it finds them: the sections at the door's centre one unit
 * ahead and behind along its forward axis. Registers the portal unless the trigger is 255 or both are equal.
 *
 * Three forms here are the original's instruction stream, not style (all write no instruction, or write the same
 * values): the forward axis is copied into a volatile RwV3d, so the compiler stores it and reloads it for the sums
 * as the original does instead of keeping it in registers; dir.x is assigned in each arm of the attach test, which
 * is how the original loads that component in both arms; fx is pinned to $f1 to get the original's register for
 * that load; and the position's components are read through volatile float views in the sums, which is the
 * original's reload of them from their stack copy. */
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
        dir.x = fx;
        dir.y = fwd->y;
        dir.z = fwd->z;
        off.x = dir.x;
        off.y = dir.y;
        off.z = dir.z;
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
