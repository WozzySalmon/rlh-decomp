/* platform_stop_facing 0x1cdae0: out := a stop's facing direction: the third
 * matrix row of its attached actor (path_point_position), else its own
 * forward axis; returns out. The path point lookup's result is not used
 * (verified: the disassembly discards it). */
#include "platform.h"
#include "attach.h"
#include "path.h"

RwV3d *platform_stop_facing(RwV3d *out, Actor *stop)
{
    RwV3d *p;
    RwV3d here;

    if (PLATFORM_SUMMONER(stop)->path_point >= 0)
        path_point_by_index(PLATFORM_SUMMONER(stop)->path_point);
    if (stop->attach)
        p = &path_point_position(stop->attach)->at;
    else
        p = &stop->forward;
    here = *p;
    *out = here;
    return out;
}
