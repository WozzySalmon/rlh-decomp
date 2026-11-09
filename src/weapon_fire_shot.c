/* weapon_fire_shot 0x1490f0: UNCHECKED (match_check.py: NO MATCH, 118 words differ, ours 119 words, original 124; the projectile branch's body is the original's word for word, shifted; the head differs: the original tests mode_flags 0x20 / 0x40 with two branch-likely sets into s5 (ours turns the alternate arm into sltu) and keeps the target in s4, the flag in s5, the alternate bit in s3). fires one shot of a weapon from `from` at `to` (the prototype's a1, a2; a3 is the surface point / normal handed to the trail and sparks; a4 the target actor, 0 none). Spends the rounds and plays the feedback; then, for a weapon whose mode_flags bit 5 (0x20) is set (bit 6 for the alternate fire, mode_flags bit 31) it spawns a projectile along the unit vector from `from` to `to`; else with a target it does a lock-on shot; else a plain shot: the trail and a burst of sparks at `to` (verified from the words; the roles of a3 and the flags inferred). */
#include "weapon.h"
#include "fx.h"

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

void weapon_fire_shot(Weapon *weapon, void *a1, void *a2, void *a3, int a4)
{
    RwV3d *from = (RwV3d *)a1;
    RwV3d *to = (RwV3d *)a2;
    Actor *target = (Actor *)a4;
    RwV3d *pn;
    int projectile = 0;
    int alt = (unsigned int)weapon->mode_flags >> 31;
    RwV3d dir;                                   /* the shot's direction, or the trail's from-to vector */
    RwV3d n __attribute__((aligned(16)));        /* the VU0 temporary, or the trail's point copy */

    if (alt == 0 && (weapon->mode_flags & 0x20))
        projectile = 1;
    else if (alt != 0 && (weapon->mode_flags & 0x40))
        projectile = 1;
    weapon_spend_rounds(weapon);
    weapon_fire_feedback(weapon, 0, alt);
    if (projectile) {
        dir.x = to->x - from->x;
        dir.y = to->y - from->y;
        dir.z = to->z - from->z;
        n.x = dir.x;
        pn = &n;
        pn->y = dir.y;
        pn->z = dir.z;
        unit_vector(pn);
        dir.x = n.x;
        dir.y = pn->y;
        dir.z = pn->z;
        weapon_spawn_projectile(weapon, target, from, &dir, 0);
    } else if (target) {
        weapon_lock_on(weapon, target, 0, to, 1);
    } else {
        n.x = to->x;
        n.y = to->y;
        n.z = to->z;
        dir.x = to->x - from->x;
        dir.y = to->y - from->y;
        dir.z = to->z - from->z;
        weapon_shot_trail(weapon, &n, from, (RwV3d *)a3);
        impact_sparks(to, 3, 8, 0, &dir, (RwV3d *)a3, 0, 2.0f, 4.89f);
    }
}
