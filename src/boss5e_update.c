/* boss5e_update 0x10bfd8: UNCHECKED (match_check.py: NO MATCH, 184 words differ, ours 374 words, original 381;
 * without the pins ai_flags and the forward x take other registers, and GCC forwards the stored forward vector
 * where the original reloads it from the stack (7 words shorter); 2026-11-20: was a forced match, its ten register
 * pins and five empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the three push
 * values reload from their stack slots before the final from sums and the last_pos base is born early.
 * dir carries the push vector into the final sums with the same values as the source.
 * Per-update behaviour of boss 0x5e, run by
 * creature_update with the boss stage; stages other than 1 return 0.
 * The first update records the boss's owner (Actor.owner) and position,
 * starts clip 229 and CREATURE_STATE_FLEE. Returns 0 while the state has
 * CREATURE_STATE_DEAD_MASK (dying). Phases of Creature.boss_phase (verified):
 *  0  tells the owner message 114, turns to the player (boss5e_turn_to_path);
 *     if the owner left its payload nonzero: phase 1, tells itself message
 *     63 with the player, AI flag 1 set, countdown 1.
 *  1  waits for CREATURE_STATE_MELEE (an attack) to end; when the countdown is
 *     over: phase 2, CREATURE_STATE_RUN_PATH. (Returns 0 until then.)
 *  2  runs back to the recorded position (radius 2.0); there: idle,
 *     CREATURE_STATE_TURN_TO_POINT, phase 3. On the way, when within 2.0 of the player: if the
 *     player (message 0x71) is not down and in front (dot with the unit
 *     direction above 0.7071) hits him twice (damage 1 type 12; damage 25
 *     type 0); if he is down and alive pushes him sideways by the armour
 *     record's +0x08 along the negated right axis (towards the side the
 *     direction leans to) and sets his flags2 0x40000.
 *  3  turns to the player; then phase 0, CREATURE_STATE_FLEE, clip 229, tells
 *     its current owner (self->owner, not the recorded one) message 1.
 * Returns 1 when it handled the update. */
#include "creature_update.h"
#include "path.h"
#include "player.h"

OWN(0x411128, int boss5e_last_state);   /* the original reads it gp-relative in this file */
OWN(0x40f5a8, int boss5e_countdown);

/* The point an actor's position is read from. */
static __inline__ RwV3d *actor_point(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The VU0 length of a vector held in the16-byte stack block, as the original inlines it here. */
static __inline__ float dir_length(RwV3d *v)
{
    int root;
    float r;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %0, $vi22\n\t"
        "mtc1 %0, %1"
        : "=r"(root), "=f"(r) : "0"(v) : "memory");
    (void)root;
    return r;
}

int boss5e_update(Creature *creature, int stage)
{
    Actor *self = (Actor *)creature;
    Actor *player;
    RwV3d boss_pos, player_pos, *p;
    RwV3d *q;
    int *d;

    RwV3d dir, fwd;
    CreatureHit hit;
    RwV3d from, push;
    float len, dot, mag;
    int tmp, state, phase;
    register int last;

    d = (int *)ACTOR_DATA(creature);
    if (stage != 1)
        return 0;
    if (!boss5e_started) {
        boss5e_owner = self->owner;
        p = actor_point(self);
        boss5e_start_pos.x = p->x;
        boss5e_started = 1;
        boss5e_start_pos.y = p->y;
        d[60] = 0;
        creature->state = CREATURE_STATE_FLEE;
        boss5e_start_pos.z = p->z;
        actor_start_clip(self, 229, 17);
    }
    state = creature->state;
    if (CREATURE_STATE_DEAD_MASK & state)
        return 0;
    q = actor_point(self);
    boss_pos.x = q->x; boss_pos.y = q->y; boss_pos.z = q->z;
    q = actor_point(controlled_actor);
    player_pos.x = q->x; player_pos.y = q->y; player_pos.z = q->z;

    phase = d[60];
    switch (phase) {
    case 0: {
        tmp = 1;
        actor_send_message(boss5e_owner, self, MSG_QUERY_STATE, (int)&tmp, 0);
        boss5e_turn_to_path(creature, &player_pos, 0);
        if (tmp) {
            d[60] = 1;
            actor_send_message(self, self, 63, (int)controlled_actor, 0);
            {
                int flags;
                flags = d[52];
                d[52] = flags | 1;
            }
            boss5e_countdown = 1;
        }
        return 1;
    }
    case 1: {
        /* waits for the end of an attack (CREATURE_STATE_MELEE) */
        state = creature->state;
        last = boss5e_last_state;
        if (last == CREATURE_STATE_MELEE && state != last) {
            boss5e_countdown = boss5e_countdown - 1;
            if (boss5e_countdown <= 0) {
                d[60] = 2;
                creature->state = CREATURE_STATE_RUN_PATH;
                boss5e_last_state = CREATURE_STATE_RUN_PATH;
                return 1;
            }
        }
        boss5e_last_state = state;
        return 0;
    }
    case 2: {
        int down;
        if (path_step_run(self, (PathNode *)&boss5e_start_pos, 2.0f)) {
            actor_start_idle(self);
            creature->state = CREATURE_STATE_TURN_TO_POINT;
            d[60] = 3;
        } else {
        {
            register float bx;
            register float px;
            register float py;
            register float by;
            RwV3d *dp;
            px = player_pos.x;
            bx = boss_pos.x;
            py = player_pos.y;
            by = boss_pos.y;
            dp = &fwd;
            dir.x = px - bx;
            fwd.x = dir.x;
            dir.y = py - by;
            dir.z = player_pos.z - boss_pos.z;
            dp->y = dir.y;
            dp->z = dir.z;
            len = dir_length(dp);
        }
        if (!(len < 2.0f))
            return 1;
        actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
        dir.x = dir.x / len;
        dir.y = dir.y / len;
        dir.z = dir.z / len;
        if (!down) {
            float dx;
            float dy;
            float fx, fy, fz;
            register float px;
            register float py;
            register float pz;
            float fpx;
            if (creature->attach) {
                q = &path_point_position(creature->attach)->at;
                fpx = q->x;
            } else {
                q = &self->forward;
                fpx = q->x;
            }
            fwd.x = fpx; fwd.y = q->y; fwd.z = q->z;
            dx = dir.x; dy = dir.y;
            fx = fwd.x; fy = fwd.y; fz = fwd.z;
            px = fx * dx; py = fy * dy;
            dx = dir.z; pz = fz * dx;
            dot = px + py + pz;
            dy = 0.707f;
            if (dy < dot) {
                int dmg;

                hit.damage = 1;
                hit.type = 12;
                hit.joint = 0;
                actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0);
                dmg = 25;
                hit.damage = dmg;
                hit.type = 0;
                hit.joint = 0;
                actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0);
            }
            return 1;
        }
        player = controlled_actor;
        if (ACTOR_HEALTH(player) <= 0)
            return 1;
        {
            RwV3d *b = &creature->back_axis;
            register float ry;
            if (creature->attach) {
                RwMatrix *m = path_point_position(creature->attach);
                float rz;
                float rx;

                rz = m->right.z;
                rx = m->right.x;
                ry = m->right.y;
                fwd.z = -rz;
                fwd.x = -rx;
                ry = -ry;
            } else {
                register float bx;
                register float bz;

                bx = b->x;
                bz = b->z;
                ry = b->y;
                fwd.x = -bx;
                fwd.z = -bz;
                ry = -ry;
            }
            fwd.y = ry;
        }
        from.x = player_pos.x; from.z = player_pos.z; from.y = player_pos.y;
        {
            float fx;
            register float fy;
            register float fz;
            register float zero;
            float m;
            {
                float ax;
                float ay;
                float az;
                fx = fwd.x; ax = dir.x;
                fy = fwd.y; ay = dir.y;
                ax = fx * ax;
                fz = fwd.z;
                ay = fy * ay;
                az = dir.z;
                az = fz * az;
                dot = ax + ay + az;
            }
            zero = 0.0f;
            if (dot < zero)
                m = -creature->armor->field_08;
            else
                m = creature->armor->field_08;
            {
                float pz;
                float px;
                pz = m * fz;
                px = m * fx;
                m = m * fy;
                push.x = px;
                push.y = m;
                push.z = pz;
                dir.z = pz;
                dir.x = px;
                dir.y = m;
            }
        }
        { RwV3d *lp = &controlled_actor->last_pos;
        from.x = from.x + dir.x;
        from.y = from.y + dir.y;
        from.z = from.z + dir.z;
        controlled_actor->last_pos.x = player_pos.x;
        lp->y = player_pos.y;
        lp->z = player_pos.z;
        }
        actor_set_body_position(controlled_actor, &from);
        {
            register Actor *pflags;
            register int bits;
            pflags = controlled_actor;
            bits = 0x40000;
            pflags->flags2 |= bits;
        }
        }
        return 1;
    }
    case 3: {
        if (!boss5e_turn_to_path(creature, &player_pos, 0))
            return 1;
        d[60] = 0;
        creature->state = CREATURE_STATE_FLEE;
        actor_start_clip(self, 229, 17);
        actor_send_message(self->owner, self, MSG_START, 0, 0);
        return 1;
    }
    default: return 0;
    }
}
