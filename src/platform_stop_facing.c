/* platform_stop_facing 0x1cdae0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the first
 * coordinate is loaded inside each arm (x = p->x, pinned to $f1), the copy goes through two locals (here, there)
 * with an asm barrier that makes it reload, and the reload's three registers are pinned (compiler nudges: float
 * allocation order)).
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
    register float rx asm("$f0");   /* nudge: the reload's registers, in the original's order */
    register float ry asm("$f1");
    register float rz asm("$f2");
    register float x asm("$f1");   /* nudge: the original loads the first coordinate into $f1 */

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
    asm volatile("" : "+m"(here));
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
