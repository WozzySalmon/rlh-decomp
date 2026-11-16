/* level_sound_occluded 0x1ad9b0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether the line from the listener to a
 * sound source (raised 0.5) is blocked by the level or by a door (the kind-9
 * actors); if so it zeroes *volume and returns 1. */
#include "sound.h"
#include "actor_kind.h"
#include "actor.h"
#include "collision.h"

int level_sound_occluded(RwV3d *listener, RwV3d *source, float *volume)
{
    RwV3d from, to, hit;
    Actor *door;

    from.x = listener->x;
    from.y = listener->y;
    from.z = listener->z;
    to.x = source->x;
    to.y = source->y + 0.5f;
    to.z = source->z;
    if (!collision_line_clear(&from, &to)) {
        *volume = 0.0f;
        return 1;
    }
    for (door = kind_lists[KIND_DOOR].first; door; door = door->next_of_kind) {
        if (collision_segment_box_entry(door, &from, &to, &hit) != 0.0f) {
            *volume = 0.0f;
            return 1;
        }
    }
    return 0;
}
