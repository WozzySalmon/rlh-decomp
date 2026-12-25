/* boss5e_update 0x10bfd8: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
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

OWN(0x411128, unsigned int boss5e_last_state);   /* the original reads it gp-relative in this file */
OWN(0x40f5a8, int boss5e_countdown);

static __inline__ void vec3_copy(RwV3d *dst, const RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec3_negate(RwV3d *dst, const RwV3d *src)
{
    float x = src->x, y = src->y, z = src->z;
    dst->x = -x;
    dst->y = -y;
    dst->z = -z;
}

static __inline__ float vec3_dot(const RwV3d *a, const RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void vec3_scale(RwV3d *dst, const RwV3d *src, float s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static __inline__ void vec3_add(RwV3d *dst, const RwV3d *a, const RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* The point an actor's position is read from. */
static __inline__ RwV3d *actor_point(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The VU0 length of a vector held in the 16-byte stack block, as the original inlines it here. */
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
    float len;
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
            /* nudge: copy in both arms so GCC merges the shared tail and reloads fwd for the dot product */
            if (creature->attach)
                vec3_copy(&fwd, &path_point_position(creature->attach)->at);
            else
                vec3_copy(&fwd, &self->forward);
            if (vec3_dot(&fwd, &dir) > 0.707f) {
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
        if (creature->attach)
            vec3_negate(&fwd, &path_point_position(creature->attach)->right);
        else
            vec3_negate(&fwd, &creature->back_axis);
        vec3_copy(&from, &player_pos);
        /* nudge: scale and copy in both arms so GCC cross-jumps them and reloads dir for vec3_add */
        if (vec3_dot(&fwd, &dir) < 0.0f) {
            vec3_scale(&push, &fwd, -creature->armor->run_speed);
            vec3_copy(&dir, &push);
        } else {
            vec3_scale(&push, &fwd, creature->armor->run_speed);
            vec3_copy(&dir, &push);
        }
        vec3_add(&from, &from, &dir);
        vec3_copy(&controlled_actor->last_pos, &player_pos);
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
