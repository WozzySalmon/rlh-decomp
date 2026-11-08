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

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static inline void unit_vector(RwV3d *v)
{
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
        : "+m"(*(float (*)[4])v));
}

#define TYPE (*(int *)(b - 324))
#define TARGET (*(Actor **)(b + 276))
#define WEAPON (*(Actor **)(b + 116))
#define FIELD_17C (*(int *)(b + 20))
#define AI_FLAGS (*(unsigned int *)(b + 208))
#define LINK (*(struct CreatureLink **)(b + 228))
#define SHOOT_FROM_MUZZLE(alt) do { \
    if (WEAPON == 0) \
        break; \
    if (!creature_muzzle_position(creature, alt, m)) \
        break; \
    my_centre.x = target_centre.x - m->x; \
    my_centre.y = target_centre.y - m->y; \
    my_centre.z = target_centre.z - m->z; \
    unit_vector(&my_centre); \
    dir = my_centre; \
    weapon_hitscan((Weapon *)WEAPON, m, &dir, TARGET, 0); \
} while (0)

void creature_fire(Creature *creature_in, int primary_in, int secondary_in)
{
    /* The frame's layout is the original's: dir 0, muzzle 16, target_centre 32, my_centre / d 48
     * (verified from the disassembly); the frame is 256 bytes. */
    RwV3d dir __attribute__((aligned(16)));
    RwV3d muzzle __attribute__((aligned(16)));
    RwV3d target_centre __attribute__((aligned(16)));
    RwV3d my_centre __attribute__((aligned(16)));
    char pad[32] __attribute__((aligned(16)));   /* keeps the inlined VU0 temporaries at the original's 96 and 112 */
    RwV3d *m;
    /* The original keeps creature in s2, primary in s3, secondary in s4 and creature + 360 in s1 (it reads
     * the fields at +20, +116, +208, +228 from it); the saved registers are copied into a shot by actor_init (verified) */
    int primary = primary_in;
    int secondary = secondary_in;
    char *b = (char *)creature_in + 360;
    Creature *creature = creature_in;
    Weapon *gun;
    int in_window;
    int reply __attribute__((aligned(16)));

    actor_send_message(TARGET, (Actor *)creature, 126, (int)&target_centre, 0);
    if (TYPE == 31) {
        gun = (Weapon *)WEAPON;
        if ((unsigned int)FIELD_17C < ACTOR_FIELD(gun, unsigned int, 0x190) + 2)
            return;
        if (LINK->word_0c < 0 || !(gun->mode_flags & 0x10)) {
            gun->mode_flags &= 0x7fffffff;
        } else {
            float dist, range;

            actor_send_message((Actor *)creature, 0, 126, (int)&my_centre, 0);
            dist = vu0_distance(&my_centre, &target_centre);
            range = creature_weapon_lob_range((Actor *)gun, 1);
            in_window = ACTOR_FIELD(gun, float, 0x1d0) * 6.0f < dist && dist < range;
            if (in_window && (unsigned int)FIELD_17C >= ACTOR_FIELD(gun, unsigned int, 0x1c0) + 2) {
                if (AI_FLAGS & 0x4000)
                    gun->mode_flags &= 0x7fffffff;
                else
                    gun->mode_flags |= 0x80000000;
            } else {
                if (AI_FLAGS & 0x2000)
                    gun->mode_flags |= 0x80000000;
                else
                    gun->mode_flags &= 0x7fffffff;
            }
        }
    } else if (TYPE == 58) {
        if (WEAPON) {
            actor_send_message(WEAPON, (Actor *)creature, 73, (int)&reply, 0);
            if (reply == 0)
                return;
        }
    }
    m = &muzzle;
    if (primary && WEAPON)
        SHOOT_FROM_MUZZLE(0);
    if (secondary && WEAPON)
        SHOOT_FROM_MUZZLE(1);
}
