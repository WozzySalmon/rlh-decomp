/* platform_stop_facing 0x1cdae0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing
 * vector is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x
 * lands in $f1)).
 * Out := a stop's facing direction: the third matrix row of its attached actor (path_point_position), else its own
 * forward axis; returns out. The path point lookup's result is not used (verified: the disassembly discards it). The
 * copy goes through two locals, here and there, as the original's stores show. */
#include "platform.h"
#include "attach.h"
#include "path.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

RwV3d *platform_stop_facing(RwV3d *out, Actor *stop)
{
    RwV3d there;
    RwV3d here;

    if (PLATFORM_SUMMONER(stop)->path_point >= 0)
        path_point_by_index(PLATFORM_SUMMONER(stop)->path_point);
    if (stop->attach)
        copy_vec3(&here, &((RwMatrix *)path_point_position(stop->attach))->at);
    else
        copy_vec3(&here, &stop->forward);
    copy_vec3(&there, &here);
    copy_vec3(out, &there);
    return out;
}
