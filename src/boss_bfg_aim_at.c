/* boss_bfg_aim_at 0x10c958: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 90 words, original 90; the
 * second point's x is in f0 where the original has f1, and the three stores of the second point are mixed into the
 * call's argument setup where the original makes them first; 2026-11-20: was a forced match, its register pin and
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the p2.y load comes before z's
 * and an empty asm memory barrier (nudge) after the p2.z store keeps the call's argument setup after the three p2
 * stores.
 * Writes into *out one of the two tangent points from the boss's position (the attach point's when attached) to the
 * circle at `to` of radius `y` (tangent_points_to_circle_xz, the second point being the boss's position, or the
 * attach matrix's row at +32, when attached): the one nearer to `ref` in the ground plane (x and z). Returns out
 * (verified: disassembly; the parameters' roles are inferred, the prototype's names are the older guess). */
#include "creature_update.h"
#include "attach.h"
#include "ammo.h"

RwV3d *boss_bfg_aim_at(RwV3d *out, Creature *boss, RwV3d *from, RwV3d *to, float y)
{
    RwV3d p1, p2, t1, t2, d1, d2;
    RwV3d *p;
    float x;   /* the second point's x, loaded in each arm and stored at the join (the original keeps it in f1) */
    float z;   /* its z, reusing $f1 once x is stored (verified) */

    p = boss->attach ? actor_target_position(boss->attach) : &boss->pos;
    p1.x = p->x; p1.y = p->y; p1.z = p->z;
    if (boss->attach) {
        p = (RwV3d *)((char *)path_point_position(boss->attach) + 32);
        x = p->x;
        p2.x = x;
    } else {
        p = (RwV3d *)((char *)boss + 128);
        x = p->x;
        p2.x = x;
    }
    p2.y = p->y;
    z = p->z;
    p2.z = z;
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
