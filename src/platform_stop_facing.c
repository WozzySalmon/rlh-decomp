/* platform_stop_facing 0x1cdae0: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 37 words, original 40;
 * the copy through here is not stored and read back: GCC writes out and the stack copy straight from the registers
 * it loaded, where the original stores the three components and reloads them, and the first coordinate is in f2
 * where the original has f1; 3 words shorter; 2026-11-20: was a forced match, its three register pins and empty
 * asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the first coordinate is loaded inside
 * each arm (x = p->x, pinned to $f1), the copy goes through two locals (here, there) with an asm barrier that
 * makes it reload, and two of the reload's three registers are pinned (compiler nudges: float allocation order).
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
    rx = here.x;
    ry = here.y;
    rz = here.z;
    there.x = rx;
    out->x = rx;
    there.y = ry;
    out->y = ry;
    there.z = rz;
    out->z = rz;
    return out;
}
