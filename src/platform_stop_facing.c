/* platform_stop_facing 0x1cdae0: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 40 words, original 40;
 * the third coordinate z sits in f0 where the original has f1 (2 words)).
 * Out := a stop's facing direction: the third
 * matrix row of its attached actor (path_point_position), else its own
 * forward axis; returns out. The path point lookup's result is not used
 * (verified: the disassembly discards it).
 * Writing the copy into `here` in both arms with a shared `z` local lets GCC cross-jump the `here` stores,
 * assign `x` to `$f1` and `y` to `$f0`, and reload `here` directly from sp into `$f0/$f1/$f2`; only `z` sits in
 * `$f0` where the original has `$f1`. */
#include "platform.h"
#include "attach.h"
#include "path.h"

RwV3d *platform_stop_facing(RwV3d *out, Actor *stop)
{
    RwV3d *p;
    RwV3d there;
    RwV3d here;
    float z;

    if (PLATFORM_SUMMONER(stop)->path_point >= 0)
        path_point_by_index(PLATFORM_SUMMONER(stop)->path_point);
    if (stop->attach) {
        p = &path_point_position(stop->attach)->at;
        here.x = p->x;
        here.y = p->y;
        z = p->z;
        here.z = z;
    } else {
        p = &stop->forward;
        here.x = p->x;
        here.y = p->y;
        z = p->z;
        here.z = z;
    }
    there.x = here.x;
    there.y = here.y;
    there.z = here.z;
    out->x = there.x;
    out->y = there.y;
    out->z = there.z;
    return out;
}
