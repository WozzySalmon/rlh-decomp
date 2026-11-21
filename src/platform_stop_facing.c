/* platform_stop_facing 0x1cdae0: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 40 words, original 40;
 * reading the copy back through a float view of here makes GCC store its three components and reload them as the
 * original does; left: the first coordinate is in f3 where the original has f1, the source pointer is in a1 where
 * the original has v0, and the reload builds its base in v1 instead of using sp directly).
 * This was a forced match before 2026-11-20: its three register pins and its empty asm were dropped by the
 * owner's rule. Reading through the float view is plain C and took the gap from 24 words to 21.
 * Out := a stop's facing direction: the third
 * matrix row of its attached actor (path_point_position), else its own
 * forward axis; returns out. The path point lookup's result is not used
 * (verified: the disassembly discards it). */
#include "platform.h"
#include "attach.h"
#include "path.h"

RwV3d *platform_stop_facing(RwV3d *out, Actor *stop)
{
    RwV3d *p;
    float *fp;
    RwV3d there;
    RwV3d here;
    float rx;
    float ry;
    float rz;
    float x;

    if (PLATFORM_SUMMONER(stop)->path_point >= 0)
        path_point_by_index(PLATFORM_SUMMONER(stop)->path_point);
    if (stop->attach) {
        p = &path_point_position(stop->attach)->at;
        x = p->x;
    } else {
        p = &stop->forward;
        x = p->x;
    }
    here.x = x;
    here.y = p->y;
    here.z = p->z;
    fp = (float *)&here;
    rx = fp[0];
    ry = fp[1];
    rz = fp[2];
    there.x = rx;
    out->x = rx;
    there.y = ry;
    out->y = ry;
    there.z = rz;
    out->z = rz;
    return out;
}
