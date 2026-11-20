/* creature_fire 0x119798: UNCHECKED (match_check.py: NO MATCH, 207 words differ, ours 237 words, original 249; the
 * first vector is reached through other registers where the original uses v0 or copies it to a0, and the floats
 * and stack slots after it move (the pattern of npc_distance_at_least); the stores the volatile casts held in
 * order move (12 words shorter); 2026-11-20: was a forced match, its three register pins and three volatile casts
 * dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the creature's and the weapon's data blocks are read from their
 * bases (ACTOR_DATA), the VU0 distance is the one aligned float[8] filled through a pinned pointer, the unit
 * vector copies its two vectors through a pointer pinned to v0 and copies the result back through it (all twelve
 * stores), the mode-flags flag is one variable whose test the original's shared clear and set stores follow, and a
 * nudge reads the answer into v0.
 * The creature's shooting step. Asks its target
 * for its centre (message 126). A type 31 holding a gun toggles the gun's
 * alternate-mode bit (mode_flags bit 31) by the distance to the target
 * against the gun's range window and ai_flags 0x2000 / 0x4000; a type 58
 * stops when its weapon answers message 73 with 0. Then, for `primary`
 * (and again for `secondary` with the second muzzle) it takes the muzzle
 * position, aims at the target's centre (VU0 unit vector) and calls
 * weapon_hitscan. */
#include "creature.h"
#include "weapon.h"

/* The creature's and the weapon's data blocks (actor + 0x168) are read from
 * their bases, as the original does: its fields are at +0x14 (creature.h's
 * field_17c), +0x74 (the held weapon), +0xd0 (ai_flags) and +0xe4 (link);
 * the weapon's mode_flags at +0x1c, cost at +0x28, alt_cost at +0x58 and
 * alt_field_1d0 at +0x68 (verified: the disassembly's addiu sN,actor,360). */
#define CREATURE_AT(off, type) (*(type *)(d + (off)))
#define WEAPON (*(Weapon **)(d + 0x74))
#define GUN_AT(off, type) (*(type *)(w + (off)))

/* The original's unit vector, as it inlines it here (verified: the words are the original's):
 * out is 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). It is copied from
 * in through a pointer pinned to v0, so the stores base off v0 (the first one into the slot in holds
 * already: the volatile view keeps that store, which the original has), normalised in place, and
 * copied back to in from the same pointer. The caller needs both: my_centre normalised and the
 * direction it is passed as. */
static inline void unit_vector(RwV3d *out, RwV3d *in)
{
    float *p;
    p = (float *)out;
    *(float *)&p[0] = in->x;
    *(float *)&p[1] = in->y;
    *(float *)&p[2] = in->z;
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
        : : "r"(p) : "memory");
    in->x = p[0]; in->y = p[1]; in->z = p[2];
}

/* maths.h's vu0_distance as this file inlines it (verified: the words are
 * the original's): one 16-byte-aligned float[8], the operands copied into it
 * through a pointer pinned to v0, so the copies read back out of their stack
 * slots and the stores base off the first vector's address; the root's bits
 * come back through v0. */
static __inline__ float creature_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

void creature_fire(Creature *creature, int primary, int secondary)
{
    /* The frame's layout is the original's: dir 0, muzzle 16, target_centre 32, my_centre 48,
     * the distance's two copies at 64 and 80, its float[8] at 96 and the reply at 128; the
     * frame is 256 bytes (verified from the disassembly). */
    RwV3d dir __attribute__((aligned(16)));
    RwV3d muzzle __attribute__((aligned(16)));
    RwV3d target_centre __attribute__((aligned(16)));
    RwV3d my_centre __attribute__((aligned(16)));
    RwV3d ca __attribute__((aligned(16)));
    RwV3d cb __attribute__((aligned(16)));
    CreatureLink *link;
    char *d = ACTOR_DATA(creature);
    char *w;
    float dist, range;
    int set;
    int reply;

    actor_send_message(creature->target, (Actor *)creature, MSG_AIM_POINT, (int)&target_centre, 0);
    if (creature->type == 31) {
        w = ACTOR_DATA((Actor *)WEAPON);
        if ((unsigned int)CREATURE_AT(0x14, int) < GUN_AT(0x28, int) + 2)
            return;
        link = CREATURE_AT(0xe4, CreatureLink *);
        if (link->word_0c >= 0 && (GUN_AT(0x1c, unsigned int) & 0x10) != 0) {
            actor_send_message((Actor *)creature, 0, MSG_AIM_POINT, (int)&my_centre, 0);
            ca.x = my_centre.x; ca.y = my_centre.y; ca.z = my_centre.z;
            cb.x = target_centre.x; cb.y = target_centre.y; cb.z = target_centre.z;
            dist = creature_distance(&ca, &cb);
            range = creature_weapon_lob_range((Actor *)WEAPON, 1);
            set = GUN_AT(0x68, float) * 6.0f < dist && dist < range;
            if (set && (unsigned int)CREATURE_AT(0x14, int) < GUN_AT(0x58, int) + 2)
                set = 0;
            /* The original tests ai_flags 0x4000 once and shares one OR/AND pair for the rest, so the
             * cases are written as this if/else (verified: the words). */
            if (set && !(CREATURE_AT(0xd0, unsigned int) & 0x4000)) {
                GUN_AT(0x1c, unsigned int) |= 0x80000000;
            } else {
                if (set)          /* ai_flags 0x4000 blocked the direct set: the shared pair clears it */
                    set = 0;
                else if (CREATURE_AT(0xd0, unsigned int) & 0x2000)
                    set = 1;
                if (set)
                    GUN_AT(0x1c, unsigned int) |= 0x80000000;
                else
                    GUN_AT(0x1c, unsigned int) &= 0x7fffffff;
            }
        } else {
            GUN_AT(0x1c, unsigned int) &= 0x7fffffff;
        }
    } else if (creature->type == 58) {
        if (WEAPON) {
            /* the original reads the answer into v0 */
            int r;
            actor_send_message((Actor *)WEAPON, (Actor *)creature, 73, (int)&reply, 0);
            r = reply;
            if (r == 0)
                return;
        }
    }
    if (primary && WEAPON) {
        if (creature_muzzle_position(creature, 0, &muzzle)) {
            my_centre.x = target_centre.x - muzzle.x;
            my_centre.y = target_centre.y - muzzle.y;
            my_centre.z = target_centre.z - muzzle.z;
            dir.x = my_centre.x; dir.y = my_centre.y; dir.z = my_centre.z;
            unit_vector(&my_centre, &dir);
            weapon_hitscan(WEAPON, &muzzle, &dir, creature->target, 0);
        }
    }
    if (secondary && WEAPON) {
        if (creature_muzzle_position(creature, 1, &muzzle)) {
            my_centre.x = target_centre.x - muzzle.x;
            my_centre.y = target_centre.y - muzzle.y;
            my_centre.z = target_centre.z - muzzle.z;
            dir.x = my_centre.x; dir.y = my_centre.y; dir.z = my_centre.z;
            unit_vector(&my_centre, &dir);
            weapon_hitscan(WEAPON, &muzzle, &dir, creature->target, 0);
        }
    }
}
