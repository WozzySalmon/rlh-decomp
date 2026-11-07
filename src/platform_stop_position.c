/* platform_stop_position 0x1cda48: out := the position of a stop: its path
 * point when it names one, else its attached actor's position, else its
 * own; returns out (verified). */
#include "platform.h"
#include "path.h"

RwV3d *platform_stop_position(RwV3d *out, Actor *stop)
{
    RwV3d *p = 0;
    RwV3d here;

    if (PLATFORM_SUMMONER(stop)->path_point >= 0)
        p = path_point_by_index(PLATFORM_SUMMONER(stop)->path_point);
    if (!p)
        p = stop->attach ? actor_target_position(stop->attach) : &stop->pos;
    here = *p;
    *out = here;
    return out;
}
