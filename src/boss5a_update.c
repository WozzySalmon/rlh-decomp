/* boss5a_update 0x10ae68: UNCHECKED (match_check.py: NO MATCH, 620 words differ, ours 986 words, original 982; the
 * local axis pointers, the f1 x pin and the drag's f1 x pin took 630 to 620; four alignment words in the
 * forward-copy and negated-right macros and the state 5/10 forward-copy schedule remain).
 * Per-update behaviour of boss 0x5a, run by creature_update with the boss stage (the stage-1 fight only; other
 * stages return 0). The first update picks the nearest target (boss5a_flag). Returns 0 while the state has
 * CREATURE_STATE_DEAD_MASK (dying; the animation's rate and root scale are set to 1.0). A new stage resets boss_phase, makes the
 * player the creature's target and boss5a_counter the first actor of kind 0x48. Stage 1 takes the flat distance to the
 * player (the VU0 distance, the boss's y set to the player's) and runs the state machine on Creature.boss_phase (the
 * jump table at 0x3f57f0, 13 entries; 2 and 11 do nothing), always returning 1 (verified: disassembly; roles of the
 * states inferred from the clips and messages):
 *  0  runs toward the player at 30 (boss_move_toward_target); arrived: state 1, idle.
 *  1  within 3.75: state 9; else turns to the player; turned: clip 152, state 3.
 *  3  within 3.75: state 9; else when the clip is done: state 4.
 *  4  runs at 7; arrived: state 5, clip 42 (rate 1.5), timer 2.
 *  5  within 2.4: asks the player (113); if he is not down and in front (dot of the unit direction with the forward
 *     axis above 0.7071) hits him twice (message 10: damage 2 type 12, then 150 type 0) and sets the hit flag; else
 *     if he is alive pushes him sideways by the armour record's +0x08 along the negated right axis (last_pos kept,
 *     actor_set_body_position, flags2 0x40000). Further away, with flags2 0x20000: turns along the wall normal
 *     (+0x150 / +0x158) or, when it is not within 0.7071 of the forward axis, state 6 (clip 11, timer 3, tells
 *     boss5a_counter message 1). When the distance has grown since the last update the timer runs down; at 0:
 *     state 7, clip 12.
 *  6  the timer runs down; then state 7, clip 12.
 *  7  when the clip is done: state 8, idle.
 *  8  turns to the player; turned: state 0.
 *  9  runs at 3.75 while beyond 4.75 (or running and beyond 3.75); else turns to the player (clip 1 if it was
 *     running) and, turned: clip 75, state 10.
 * 10  on the event frame within 3.75 and in front (dot above 0.866): hits him as in state 5, sets the hit flag; with
 *     the flag set and him within 3.75 and (message 113) caught drags him by (forward - right) x 0.7071 x the armour
 *     speed; when the clip is done: state 12 (clip 12, timer 3) if the flag is set, else state 0.
 * 12  the timer runs down; at 0 clip 1 and state 0; with the flag set the player within 3.75 is dragged again, or
 *     the flag cleared when he is not caught. */
#include "creature_update.h"
#include "actor_kind.h"
#include "path.h"
#include "player.h"
#include "anim.h"

OWN(0x40f560, int boss57_last_stage);
OWN(0x40f570, int boss5a_counter);
OWN(0x40f5a4, int boss5a_started);
OWN(0x41111c, float boss5a_timer);
OWN(0x411120, int boss5a_hit);
OWN(0x411124, float boss5a_last_distance);

/* The original's locals are one 0xd0-byte frame of 16-byte slots, reused by each state (verified: the offsets of the
 * disassembly): S(n) is the vector at sp + 16 n; the four words after the seven slots are the replies of message 113. */
typedef struct { RwV3d v; float pad; } Slot;

/* The distance from a to b on VU0, the points passed by value through two argument slots and two aligned slots
 * (as boss_pick_nearest_target and boss_bfg_phase3 do; verified), the root left in v0. */
static __inline__ float distance_slots(RwV3d *a, RwV3d *b, RwV3d *s0, RwV3d *s1, RwV3d *ta, RwV3d *tb)
{
    float r;

    RwV3d *u;   /* nudge: the same address as ta in a register, so y and z do not fold to the stack */

    s0->x = a->x; s0->y = a->y; s0->z = a->z;
    s1->x = b->x; s1->y = b->y; s1->z = b->z;
    u = ta;
    __asm__("" : "=&r"(u) : "0"(u));
    ta->x = s0->x;
    u->y = s0->y;
    __asm__ __volatile__("" : "=m"(*s0), "=m"(*s1) : "0"(*s0), "1"(*s1));
    u->z = s0->z;
    tb->x = s1->x; tb->y = s1->y; tb->z = s1->z;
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
        : "=f"(r) : "r"(ta), "r"(tb) : "$2", "memory");
    return r;
}

/* Copies the boss's forward axis (the attach matrix's row at +32, else the actor's forward axis at +0x80) to *dst, the
 * x loaded in each arm of the choice as the original does (verified: the order of its loads). */
#define COPY_FORWARD_F(creature, dst, p, x, att) \
    do { \
        if ((att)) { \
            (p) = (RwV3d *)((char *)path_point_position((att)) + 32); \
            (x) = (p)->x; \
        } else { \
            (p) = (RwV3d *)((char *)(creature) + 128); \
            (x) = (p)->x; \
        } \
        (dst)->x = (x); (dst)->y = (p)->y; (dst)->z = (p)->z; \
        __asm__ __volatile__("" ::: "memory"); /* nudge: the drag needs no reload here; a fence emits nothing */ \
    } while (0)

#define COPY_FORWARD(creature, dst, p, x, att) \
    do { \
        RwV3d *q; \
        register float xx asm("$f1"); /* nudge: the original loads the x component into $f1 */ \
        if ((att)) { \
            q = (RwV3d *)((char *)path_point_position((att)) + 32); \
            xx = q->x; \
        } else { \
            q = (RwV3d *)((char *)(creature) + 128); \
            xx = q->x; \
        } \
        (dst)->x = xx; (dst)->y = q->y; (dst)->z = q->z; \
        __asm__ __volatile__("" : "=m"(*(dst)) : "0"(*(dst))); \
    } while (0)

/* The negated right axis: the attach matrix's first row, else the actor's (+0x60). Written z, x, y, the order the
 * original loads and stores them in both arms (verified: its lwc1/neg.s runs). */
#define NEGATED_RIGHT(creature, dst, p) \
    do { \
        float nx, ny, nz; \
        RwV3d *q; \
        if ((creature)->attach) { \
            q = &path_point_position((creature)->attach)->right; \
            nz = -(q)->z; nx = -(q)->x; ny = -(q)->y; \
        } else { \
            q = &(creature)->back_axis; \
            nz = -(q)->z; nx = -(q)->x; ny = -(q)->y; \
        } \
        (dst)->z = nz; (dst)->x = nx; (dst)->y = ny; \
    } while (0)

/* Drags the player: by (forward - right) x 0.7071 x the armour record's +0x08 from `from` (states 10 and 12). The
 * slots are the original's: the forward axis in s4, scaled into s3; the negated right axis in s6, scaled into s5; the
 * difference in s2, the push in s4, the new position in s3. */
static __inline__ void boss5a_drag(Creature *creature, RwV3d *from, RwV3d *s2, RwV3d *s3, RwV3d *s4, RwV3d *s5, RwV3d *s6)
{
    RwV3d *p;
    register float x asm("$f1"); /* nudge: original loads the drag's forward x into $f1 */

    COPY_FORWARD_F(creature, s4, p, x, creature->attach);
    {
        float fx = s4->x, fy = s4->y, fz = s4->z;
        float scale = 0.707f;

        __asm__("" : "=f"(scale) : "0"(scale), "f"(fx), "f"(fy), "f"(fz)); /* nudge: scale is set after the axis loads */
        s3->x = fx * scale; s3->y = fy * scale; s3->z = fz * scale;
    }
    NEGATED_RIGHT(creature, s6, p);
    {
        float nx = s6->x, ny = s6->y, nz = s6->z;   /* nudge: raise the loads' priority over the scale factor */

        __asm__("" : "=f"(nx) : "0"(nx));
        __asm__("" : "=f"(ny) : "0"(ny));
        __asm__("" : "=f"(nz) : "0"(nz));
        s5->x = nx * 0.707f; s5->y = ny * 0.707f; s5->z = nz * 0.707f;
    }
    s2->x = s3->x - s5->x; s2->y = s3->y - s5->y; s2->z = s3->z - s5->z;
    __asm__ __volatile__("" : "=m"(*s2) : "0"(*s2));   /* the original reloads the difference when scaling it */
    {
        float speed = creature->armor->field_08;   /* the original keeps the armour speed in one register */

        s4->x = speed * s2->x;
        s4->y = speed * s2->y;
        s4->z = speed * s2->z;
    }
    __asm__ __volatile__("" : "=m"(*s4) : "0"(*s4));   /* the original reloads the push before adding it */
    s3->x = from->x + s4->x; s3->y = from->y + s4->y; s3->z = from->z + s4->z;
    /* x folded into the record, y and z through a register holding the same address (the original's form) */
    {
        RwV3d *lp = &controlled_actor->last_pos;

        controlled_actor->last_pos.x = from->x;
        lp->y = from->y; lp->z = from->z;
    }
    actor_set_body_position(controlled_actor, s3);
    controlled_actor->flags2 |= 0x40000;
}

int boss5a_update(Creature *creature, int stage)
{
    Actor *self = (Actor *)creature;
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address; its word +240 is boss_phase */
    struct { Slot s[7]; int reply[4]; } f;
#define PHASE (*(int *)(data + 240))
#define S(n) (&f.s[n].v)
#define BOSS S(0)
#define PLAYER S(1)
#define hit ((CreatureHit *)S(4))
    RwV3d *p;
    float dist, dot, mag, x;

    if (!boss5a_flag) {
        boss_pick_nearest_target(creature);
        boss5a_flag = 1;
    }
    if (creature->state & CREATURE_STATE_DEAD_MASK) {
        creature->anim->rate = 1.0f;
        creature->anim->root_scale = 1.0f;
        return 0;
    }
    if (boss57_last_stage != stage) {
        creature->target = controlled_actor;
        boss5a_counter = (int)kind_lists[KIND_EGG_SACK].first;
        PHASE = 0;
    }
    boss57_last_stage = stage;
    if (stage != 1)
        return 0;
    {
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    BOSS->x = p->x; BOSS->y = p->y; BOSS->z = p->z;
    p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    PLAYER->x = p->x; PLAYER->y = p->y; PLAYER->z = p->z;
    BOSS->y = PLAYER->y;
    dist = distance_slots(BOSS, PLAYER, S(2), S(3), S(4), S(5));
    if (!boss5a_started) {
        boss5a_last_distance = dist;
        boss5a_started = 1;
    }
    switch (PHASE) {
    case 0:
        if (boss_move_toward_target(creature, 1, 1, 0, 30.0f, 0)) {
            PHASE = 1;
            actor_start_idle(self);
        }
        break;
    case 1:
        if (dist < 3.75f)
            PHASE = 9;
        else if (actor_turn_toward_point(self, PLAYER, 0)) {
            PHASE = 3;
            actor_start_clip(self, 152, 18);
        }
        break;
    case 3:
        if (dist < 3.75f)
            PHASE = 9;
        else if (actor_clip_done(self))
            PHASE = 4;
        else
            actor_turn_toward_point(self, PLAYER, 0);
        break;
    case 4:
        if (boss_move_toward_target(creature, 1, 1, 1, 7.0f, 0)) {
            PHASE = 5;
            if (creature->anim->clip != 42)
                actor_start_clip(self, 42, 17);
            creature->anim->rate = 1.5f;
            boss5a_timer = 2.0f;
            goto clear_hit;
        }
        break;
    case 5:
        if (dist < 2.4f) {
            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&f.reply[0], 0);
            S(2)->x = (PLAYER->x - BOSS->x) / dist;
            S(2)->y = (PLAYER->y - BOSS->y) / dist;
            S(2)->z = (PLAYER->z - BOSS->z) / dist;
            if (!f.reply[0]) {
                COPY_FORWARD(creature, S(3), p, x, creature->attach);
                dot = S(3)->x * S(2)->x + S(3)->y * S(2)->y + S(3)->z * S(2)->z;
                if (0.707f < dot) {
                    hit->damage = 2;
                    hit->type = 12;
                    hit->joint = 0;
                    actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
                    hit->damage = 150;
                    hit->type = 0;
                    hit->joint = 0;
                    actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
                    boss5a_hit = 1;
                }
            } else if (ACTOR_HEALTH(controlled_actor) > 0) {
                NEGATED_RIGHT(creature, S(3), p);
                S(4)->x = PLAYER->x; S(4)->y = PLAYER->y; S(4)->z = PLAYER->z;
                dot = S(3)->x * S(2)->x + S(3)->y * S(2)->y + S(3)->z * S(2)->z;
                if (dot < 0.0f)
                    mag = -creature->armor->field_08;
                else
                    mag = creature->armor->field_08;
                S(2)->x = mag * S(3)->x; S(2)->y = mag * S(3)->y; S(2)->z = mag * S(3)->z;
                S(5)->x = S(2)->x; S(5)->y = S(2)->y; S(5)->z = S(2)->z;
                __asm__ __volatile__("" : "=m"(*S(2)) : "0"(*S(2)));   /* the original reloads the push after storing it */
                S(4)->x = S(4)->x + S(2)->x; S(4)->y = S(4)->y + S(2)->y; S(4)->z = S(4)->z + S(2)->z;
                {
                    RwV3d *lp = &controlled_actor->last_pos;   /* x folded, y and z through the register */

                    controlled_actor->last_pos.x = PLAYER->x;
                    lp->y = PLAYER->y; lp->z = PLAYER->z;
                }
                actor_set_body_position(controlled_actor, S(4));
                controlled_actor->flags2 |= 0x40000;
            }
            if (boss5a_timer < 0.13333334f)
                boss5a_timer = 0.13333334f;
        } else if (creature->flags2 & 0x20000) {
            S(2)->x = -ACTOR_FIELD(creature, float, 344);
            S(2)->y = 0.0f;
            S(2)->z = ACTOR_FIELD(creature, float, 336);
            {
                void *att = creature->attach;   /* nudge: load the attach pointer before the forward copy's test */

                COPY_FORWARD(creature, S(3), p, x, att);
                S(4)->x = S(2)->x; S(4)->y = S(2)->y; S(4)->z = S(2)->z;
            }
            boss_vu0_normalize_in_place(S(4));
            S(2)->x = S(4)->x; S(2)->y = S(4)->y; S(2)->z = S(4)->z;
            dot = S(2)->x * S(3)->x + S(2)->y * S(3)->y + S(2)->z * S(3)->z;
            if (0.707f < __builtin_fabsf(dot)) {
                if (dot < 0.0f) {
                    S(2)->x = -S(4)->x; S(2)->y = -S(4)->y; S(2)->z = -S(4)->z;
                    S(4)->x = S(2)->x; S(4)->y = S(2)->y; S(4)->z = S(2)->z;
                }
                p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
                S(4)->x = p->x + S(2)->x; S(4)->y = p->y + S(2)->y; S(4)->z = p->z + S(2)->z;
                actor_turn_toward_point(self, S(4), 0);
            } else {
                actor_start_clip(self, 11, 18);
                boss5a_timer = 3.0f;
                creature->anim->rate = 1.0f;
                PHASE = 6;
                if (boss5a_counter)
                    actor_send_message((Actor *)boss5a_counter, self, MSG_START, 0, 0);
            }
        }
        if (boss5a_last_distance < dist) {
            boss5a_timer = boss5a_timer - 0.033333335f;
            if (boss5a_timer <= 0.0f) {
                creature->anim->rate = 1.0f;
                PHASE = 7;
                actor_start_clip(self, 12, 18);
            }
        }
        break;
    case 6:
        boss5a_timer = boss5a_timer - 0.033333335f;
        if (boss5a_timer <= 0.0f) {
            PHASE = 7;
            actor_start_clip(self, 12, 18);
        }
        break;
    case 7:
        if (actor_clip_done(self)) {
            PHASE = 8;
            actor_start_idle(self);
        }
        break;
    case 8:
        if (actor_turn_toward_point(self, PLAYER, 0))
            PHASE = 0;
        break;
    case 9:
        if (4.75f < dist || (creature->anim->clip == 42 && 3.75f < dist)) {
            boss_move_toward_target(creature, 1, 1, 1, 3.75f, 0);
        } else {
            if (creature->anim->clip == 42)
                actor_start_clip(self, 1, 17);
            if (actor_turn_toward_point(self, PLAYER, 0)) {
                actor_start_clip(self, 75, 18);
                PHASE = 10;
                goto clear_hit;
            }
        }
        break;
    case 10:
        if (actor_clip_on_event_frame(self)) {
            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&f.reply[1], 0);
            if (dist <= 3.75f && !f.reply[1]) {
                {
                    void *att = creature->attach;   /* nudge: load the attach pointer before the division */

                    S(2)->x = (PLAYER->x - BOSS->x) / dist;
                    S(2)->y = (PLAYER->y - BOSS->y) / dist;
                    S(2)->z = (PLAYER->z - BOSS->z) / dist;
                    COPY_FORWARD(creature, S(3), p, x, att);
                }
                dot = S(3)->x * S(2)->x + S(3)->y * S(2)->y + S(3)->z * S(2)->z;
                if (0.866f < dot) {
                    hit->damage = 2;
                    hit->type = 12;
                    hit->joint = 0;
                    actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
                    hit->damage = 150;
                    hit->type = 0;
                    hit->joint = 0;
                    actor_send_message(controlled_actor, self, MSG_HIT, (int)hit, 0);
                    boss5a_hit = 1;
                }
            }
        } else if (boss5a_hit) {
            if (dist < 3.75f) {
                actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&f.reply[2], 0);
                if (f.reply[2])
                    boss5a_drag(creature, PLAYER, S(2), S(3), S(4), S(5), S(6));
            }
        }
        if (actor_clip_done(self)) {
            if (boss5a_hit) {
                PHASE = 12;
                actor_start_clip(self, 12, 17);
                boss5a_timer = 3.0f;
            } else
                PHASE = 0;
        }
        break;
    case 12:
        boss5a_timer = boss5a_timer - 0.033333335f;
        if (boss5a_timer <= 0.0f) {
            actor_start_clip(self, 1, 17);
            PHASE = 0;
        }
        if (boss5a_hit) {
            if (dist < 3.75f) {
                actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&f.reply[3], 0);
                if (!f.reply[3])
                    boss5a_hit = 0;
                else
                    boss5a_drag(creature, PLAYER, S(2), S(3), S(4), S(5), S(6));
            }
        }
        break;
    }
    goto tail;
clear_hit:
    boss5a_hit = 0;
tail:
    boss5a_last_distance = dist;
    return 1;
    }
}
