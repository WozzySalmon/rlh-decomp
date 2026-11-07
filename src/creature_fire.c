/* creature_fire 0x119798: the creature's shooting step. Asks its target
 * for its centre (message 126). A type 31 holding a gun toggles the gun's
 * alternate-mode bit (mode_flags bit 31) by the distance to the target
 * against the gun's range window and ai_flags 0x2000 / 0x4000; a type 58
 * stops when its weapon answers message 73 with 0. Then, for `primary`
 * (and again for `secondary` with the second muzzle) it takes the muzzle
 * position, aims at the target's centre (VU0 unit vector) and calls
 * weapon_hitscan. */
#include "creature.h"
#include "weapon.h"

static void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

static void shoot_from_muzzle(Creature *creature, int alt, RwV3d *target_centre)
{
    RwV3d muzzle, d, dir;

    if (creature->weapon == 0)
        return;
    if (!creature_muzzle_position(creature, alt, &muzzle))
        return;
    d.x = target_centre->x - muzzle.x;
    d.y = target_centre->y - muzzle.y;
    d.z = target_centre->z - muzzle.z;
    unit_vector(&d);
    dir = d;
    weapon_hitscan((Weapon *)creature->weapon, &muzzle, &dir, creature->target, 0);
}

void creature_fire(Creature *creature, int primary, int secondary)
{
    RwV3d target_centre, my_centre;
    Weapon *gun;
    int in_window;
    int reply;

    actor_send_message(creature->target, (Actor *)creature, 126, (int)&target_centre, 0);
    if (creature->type == 31) {
        gun = (Weapon *)creature->weapon;
        if ((unsigned int)creature->field_17c < ACTOR_FIELD(gun, unsigned int, 0x190) + 2)
            return;
        if (creature->link->word_0c < 0 || !(gun->mode_flags & 0x10)) {
            gun->mode_flags &= 0x7fffffff;
        } else {
            float dist, range;

            actor_send_message((Actor *)creature, 0, 126, (int)&my_centre, 0);
            dist = vu0_distance(&my_centre, &target_centre);
            range = creature_weapon_lob_range((Actor *)gun, 1);
            in_window = ACTOR_FIELD(gun, float, 0x1d0) * 6.0f < dist && dist < range;
            if (in_window && (unsigned int)creature->field_17c >= ACTOR_FIELD(gun, unsigned int, 0x1c0) + 2) {
                if (creature->ai_flags & 0x4000)
                    gun->mode_flags &= 0x7fffffff;
                else
                    gun->mode_flags |= 0x80000000;
            } else {
                if (creature->ai_flags & 0x2000)
                    gun->mode_flags |= 0x80000000;
                else
                    gun->mode_flags &= 0x7fffffff;
            }
        }
    } else if (creature->type == 58) {
        if (creature->weapon) {
            actor_send_message(creature->weapon, (Actor *)creature, 73, (int)&reply, 0);
            if (reply == 0)
                return;
        }
    }
    if (primary && creature->weapon)
        shoot_from_muzzle(creature, 0, &target_centre);
    if (secondary && creature->weapon)
        shoot_from_muzzle(creature, 1, &target_centre);
}
