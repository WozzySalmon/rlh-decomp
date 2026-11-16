/* platform_stop_position 0x1cda48: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * position is copied member by member (here.x = q->x ...), and the path point or 0 is read into p, then q = p (a
 * ternary)).
 * Out := the position of a stop: its path
 * point when it names one, else its attached actor's position, else its
 * own; returns out (verified). */
#include "platform.h"
#include "path.h"

RwV3d *platform_stop_position(RwV3d *out, Actor *stop)
{
    RwV3d *p;
    RwV3d *q;
    RwV3d here;

    p = (PLATFORM_SUMMONER(stop)->path_point >= 0) ? path_point_by_index(PLATFORM_SUMMONER(stop)->path_point) : 0;
    q = p;
    if (!q)
        q = stop->attach ? actor_target_position(stop->attach) : &stop->pos;
    here.x = q->x;
    here.y = q->y;
    here.z = q->z;
    out->x = here.x;
    out->y = here.y;
    out->z = here.z;
    return out;
}
