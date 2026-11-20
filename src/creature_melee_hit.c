/* creature_melee_hit 0x119b80: UNCHECKED (match_check.py: NO MATCH, 201 words differ, ours 352 words, original
 * 356; the first vector is reached through other registers where the original uses v0, and the floats and stack
 * slots after it move (the pattern of npc_distance_at_least); the target takes s3 where the original has s2;
 * 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the creature's data block at +0x168 is read from its base (ACTOR_DATA), the reach is tested before the
 * strike test's two arms, the clip comparison is kept as a value (xor, sltiu 1, beqz) and the message's words are
 * built from the record's damage first.
 * The creature's melee attack step (CREATURE_STATE_ATTACK),
 * run each update while the chosen attack record (attack_cache) plays.
 * Record words (verified from this function; roles inferred): +0 clip,
 * +4 frames (low byte the strike frame, next byte a second one, negative
 * means a ranged shot), +8 reach, +0x14 kind (6 = a lunge that does not
 * miss-check), +0x18 damage. A type 31 turns to face the target first. On
 * the strike frame it finds the two bodies' closest points; if they are
 * inside the reach and in the target's view cone it sends message 10
 * (damage); else a miss sound. At the clip's end it returns to a new
 * attack choice (CREATURE_STATE_ATTACK is rewritten). Returns 1 while still swinging. */
#include "creature.h"
#include "maths.h"
#include "system.h"
#include "cone.h"

/* The distance on VU0 as this file inlines it (verified: the words are the original's): one 16-byte-
 * aligned float[8], its two vectors copied into it through a pointer pinned to v0, so the caller's
 * copies are read back from their slots, and the root's bits come back through v0. */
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

/* The creature's data block (actor + 0x168), which is where the original reads its fields from
 * (verified: the disassembly's addiu s1,actor,360 and the offsets off it): the template model at
 * +0x00, the attack record at +0x5c, the state-command float at +0x68, the held weapon at +0x74,
 * the damage scale at +0xa4, the AI flags at +0xd0 and the link at +0xe4. Where a call comes
 * before a use, the attack record is read from the block again, as the original does. */
#define CREATURE_AT(off, type) (*(type *)(d + (off)))
#define ATTACK (CREATURE_AT(0x5c, int *))
#define WEAPON (CREATURE_AT(0x74, Actor *))

int creature_melee_hit(Creature *creature)
{
    char *d = ACTOR_DATA(creature);
    Actor *target = creature->target;
    int *rec = ATTACK;
    int upper = 0;
    Actor *link_actor;
    /* The frame's layout is the original's: the two closest points at sp+0 and sp+16, the copies
     * the distance takes at sp+32 and sp+48 (the first of them is also where the message's three
     * words go), its float[8] at sp+64; the frame is 272 bytes (verified from the disassembly). */
    RwV3d a __attribute__((aligned(16)));
    RwV3d b __attribute__((aligned(16)));
    union { RwV3d pt; int msg[3]; } u;   /* the distance's first point and the message's three words
                                          * are one slot in the original's frame (verified: sp+32) */
    RwV3d vb __attribute__((aligned(16)));
    int frame, strike, strike2, hit_done, clip_same;

    if (rec != 0) {
        int clip_index = rec[0] - 0x110;   /* the record's clip counted from the first upper-body clip */

        upper = (unsigned int)clip_index < 0x1d;
    }
    link_actor = CREATURE_AT(0xe4, CreatureLink *)->actor;
    if (target == 0) {
        creature->state = CREATURE_STATE_IDLE;
        return 0;
    }
    if (creature->type == 31) {
        RwV3d *p = target->attach ? actor_target_position(target->attach) : &target->pos;

        if (!actor_turn_at_rate((Actor *)creature, p, 0, creature->armor->field_10))
            return 0;
        if (creature->health < ACTOR_FIELD(WEAPON, int, 0x190) * 2)
            creature->state = CREATURE_STATE_IDLE;
    }
    if (ATTACK[5] == 6) {
        RwV3d *p;

        if (creature->flags2 & ACTOR2_WALL_STUCK) {
            creature->state = CREATURE_STATE_ATTACK;
            actor_start_clip((Actor *)creature, 42, 17);
            return 0;
        }
        p = target->attach ? actor_target_position(target->attach) : &target->pos;
        actor_turn_at_rate((Actor *)creature, p, 0, creature->armor->field_10);
    }
    hit_done = 0;
    strike = ATTACK[1] & 0xff;
    strike2 = (ATTACK[1] >> 8) & 0xff;
    if (upper)
        frame = actor_upper_clip_frame((Actor *)creature);
    else
        frame = actor_clip_frame((Actor *)creature);
    /* The original compares the clip as a value: xor, sltiu 1, beqz (verified from the words), so the
     * equality is kept in its own variable. */
    clip_same = (upper ? creature->anim->upper_clip : creature->anim->clip) == ATTACK[0];
    if (!clip_same) {
        creature->state = CREATURE_STATE_ATTACK;
        return 0;
    }
    if (frame == strike || frame == strike2 || ATTACK[5] == 6) {
        if (creature->type == 46 && WEAPON != 0) {
            actor_send_message(WEAPON, (Actor *)creature, MSG_START, 0, 0);
        } else if (ATTACK[1] < 0) {
            creature_fire(creature, frame == strike, frame == strike2);
        } else {
            float reach;

            if (ATTACK[5] != 6) {
                reach = ((float *)ATTACK)[2];
                if (dpcmp(fptodp(creature->model_scale), 1e-6) > 0)
                    reach = reach * creature->model_scale;
            } else {
                reach = 2.0f;
            }
            actor_closest_body_points((Actor *)creature, &a, target, &b);
            u.pt.x = a.x; u.pt.y = a.y; u.pt.z = a.z;
            vb.x = b.x; vb.y = b.y; vb.z = b.z;
            if (creature_distance(&u.pt, &vb) < reach
                && actor_in_view_cone((Actor *)creature, target, 100.0f, 0)) {
                float factor = creature_damage_factor(CREATURE_AT(0x00, int));
                float damage = (float)ATTACK[6];

                u.msg[1] = ATTACK[5];
                u.msg[2] = 0;
                u.msg[0] = (int)(damage * CREATURE_AT(0xa4, float) * factor);
                actor_send_message(target, (Actor *)creature, MSG_HIT, (int)u.msg, 0);
                hit_done = (ATTACK[5] == 6);
                creature->flags2 &= ~0x4000;
            } else {
                if (ATTACK[5] != 6)
                    actor_play_sound(creature_type_table_find(creature, creature_melee_sounds), (Actor *)creature, 0, 0.0f, 0.0f, 0);
                if (frame == strike)
                    creature->flags2 |= 0x4000;
            }
        }
    }
    {
        int done = upper ? actor_upper_done((Actor *)creature) : actor_clip_done((Actor *)creature);

        if (done != 0 || hit_done) {
            creature_melee_cleared = 0;
            if (creature->type == 55) {
                if (creature->anim->clip == 182) {
                    RwV3d *p, *m;

                    creature->state = CREATURE_STATE_KEEP_AWAY_ATTACK;
                    p = target->attach ? actor_target_position(target->attach) : &target->pos;
                    m = &creature->move_target;
                    m->x = p->x;
                    m->y = p->y;
                    m->z = p->z;
                    CREATURE_AT(0x68, float) = 10.0f;
                    return 0;
                }
            }
            if (anim_clip_lookup(143, creature->anim->group) != 0 && (CREATURE_AT(0xd0, unsigned int) & 0x20)) {
                unsigned int ai_flags = CREATURE_AT(0xd0, unsigned int);

                CREATURE_AT(0xd0, unsigned int) = ai_flags & ~0x20;
                if (link_actor->flags2 & 0x400) {
                    creature->state = CREATURE_STATE_JUMP_BACK;
                    return 0;
                }
            }
            if (creature->state == CREATURE_STATE_MELEE)
                creature_choose_attack(creature, target);
            creature->state = CREATURE_STATE_ATTACK;
            return 0;
        }
    }
    if (!upper)
        return 1;
    creature_sight(creature);
    return 1;
}
