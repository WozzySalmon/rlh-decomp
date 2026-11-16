/* platform_stop_point 0x1cd758: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; from the
 * matching trial).
 * Copies a stop's position to out: its path point
 * when it names one, else its attached actor's position, else its own; does nothing for a null stop. */
#include "platform.h"
#include "path.h"

void platform_stop_point(Actor *stop, RwV3d *out)
{
    RwV3d *p = 0;

    if (PLATFORM_SUMMONER(stop)->path_point >= 0)
        p = path_point_by_index(PLATFORM_SUMMONER(stop)->path_point);
    if (!p) {
        if (!stop)
            return;
        p = stop->attach ? actor_target_position(stop->attach) : &stop->pos;
    }
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}
