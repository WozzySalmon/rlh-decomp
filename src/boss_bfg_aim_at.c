/* boss_bfg_aim_at 0x10c958: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing vector
 * is copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x lands in
 * $f1)).
 * Writes into *out one of the two tangent points from the boss's position (the attach point's when attached) to the
 * circle at `to` of radius `y` (tangent_points_to_circle_xz, the second point being the boss's position, or the
 * attach matrix's row at +32, when attached): the one nearer to `ref` in the ground plane (x and z). Returns out
 * (verified: disassembly; the parameters' roles are inferred, the prototype's names are the older guess). */
#include "creature_update.h"
#include "attach.h"
#include "ammo.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

RwV3d *boss_bfg_aim_at(RwV3d *out, Creature *boss, RwV3d *from, RwV3d *to, float y)
{
    RwV3d p1, p2, t1, t2, d1, d2;
    RwV3d *p;

    p = boss->attach ? actor_target_position(boss->attach) : &boss->pos;
    copy_vec3(&p1, p);
    if (boss->attach)
        copy_vec3(&p2, &((RwMatrix *)path_point_position(boss->attach))->at);
    else
        copy_vec3(&p2, (RwV3d *)((char *)boss + 128));
    tangent_points_to_circle_xz(&p1, from, &t1, &t2, y);
    d1.x = t1.x - to->x; d1.y = t1.y - to->y; d1.z = t1.z - to->z;
    d2.x = t2.x - to->x; d2.y = t2.y - to->y; d2.z = t2.z - to->z;
    if (d1.x * d1.x + d1.z * d1.z < d2.x * d2.x + d2.z * d2.z) {
        out->x = t1.x; out->y = t1.y; out->z = t1.z;
    } else {
        out->x = t2.x; out->y = t2.y; out->z = t2.z;
    }
    return out;
}
