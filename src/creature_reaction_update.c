/* creature_reaction_update 0x122f50: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the y
 * store in the final position copy is written as a whole-word FloatWord assignment, giving it its own alias set
 * and the original x-then-y schedule).
 * per-update step of a creature in a hit reaction (light hit,
 * knock-down or get-up): slides it along the push packed in Creature word +0x23c while the clip
 * plays, runs down the knock-down timers and, when the reaction ends, goes to the get-up clip
 * (get_up != 0) or back to the previous state. */
#include "creature.h"
#include "grid.h"
#include "maths.h"
#include "gameplay.h"

/* A view over the Creature's own kind-data block (ACTOR_DATA + 0): the original builds that base
 * once in s3 and reads the reaction fields off it. */
typedef struct ReactionData {
    char unused_00[0x18];
    unsigned int max_health;   /* +0x18 (+0x180) Creature.max_health (verified) */
    char unused_1c[0x98];
    int regen_percent;         /* +0xb4 (+0x21c) Creature.regen_percent (verified) */
    char unused_b8[0x04];
    int down_duration;         /* +0xbc (+0x224) Creature.down_duration (verified) */
    int down_hit_duration;     /* +0xc0 (+0x228) Creature.down_hit_duration (verified) */
    char unused_c4[0x10];
    int push;                  /* +0x23c: low short is the signed turn, high short the distance */
    int knockdown_health;      /* +0xd8 (+0x240) Creature.knockdown_health (verified) */
    float down_timer;          /* +0xdc (+0x244) Creature.down_timer (verified) */
    float state_timer;         /* +0xe0 (+0x248) Creature.state_timer (verified) */
    struct CreatureLink *link;
} ReactionData;


typedef struct { float f; } FloatWord;  /* nudge: a whole-word struct store gets its own alias set */

static __inline__ void reaction_v3_copy(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void creature_reaction_update(Creature *creature, int knocked, int get_up)
{
    Actor *self = (Actor *)creature;
    ReactionData *d = (ReactionData *)ACTOR_DATA(creature);
    int flag;

    creature->anim->upper_playing = 0;
    if (!actor_clip_done(self)
        && creature->anim->frame < creature->armor->reaction_slide_frames
        && d->push != 0) {
        RwV3d start;
        RwMatrix m;
        RwV3d one;
        RwV3d unit;
        float v[4] __attribute__((aligned(16)));
        RwV3d dir;
        RwV3d target;
        RwV3d *p, *pos;
        float dist, a;
        int turn, idx;
        float sx, sy, sz;
        register float *pa;

        pos = &creature->pos;
        p = creature->attach ? actor_target_position(creature->attach) : pos;
        reaction_v3_copy(&start, p);
        turn = (short)d->push;
        dist = (float)(d->push >> 16) * 0.00390625f;
        a = (float)(turn < 0 ? -turn : turn) * 6.2831855f * 0.00048828125f;
        matrix_identity(&m);
        idx = (int)(a * 2048.0f / 6.2831855f) & 0x7ff;
        m.right.x = cos_table[idx];
        m.right.y = 0.0f;
        m.right.z = -sin_table[idx];
        m.up.x = 0.0f;
        m.up.y = 1.0f;
        m.up.z = 0.0f;
        m.at.x = sin_table[idx];
        m.at.y = 0.0f;
        m.at.z = cos_table[idx];
        one.x = 1.0f;
        one.y = 0.0f;
        one.z = 0.0f;
        vec3_mul_matrix(&unit, &m, &one);
        pa = v;
        v[0] = unit.x;
        pa[1] = unit.y;
        pa[2] = unit.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%2)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, 0(%2)\n\t"
            : "=m"(*(Vec4f *)v) : "0"(*(Vec4f *)v), "r"(pa));
        unit.x = v[0];
        unit.y = pa[1];
        unit.z = pa[2];
        v[0] = unit.x * dist;
        v[1] = unit.y * dist;
        v[2] = unit.z * dist;
        dir.x = start.x;
        dir.y = start.y;
        dir.z = start.z;
        start.x = start.x + v[0];
        start.y = start.y + v[1];
        start.z = start.z + v[2];
        if (turn < 0) {
            dir.x = target.x = start.x + unit.x;
            dir.y = target.y = start.y + unit.y;
            dir.z = target.z = start.z + unit.z;
        } else {
            dir.x = target.x = start.x - unit.x;
            dir.y = target.y = start.y - unit.y;
            dir.z = target.z = start.z - unit.z;
        }
        sx = start.x;
        creature->pos.x = sx;
        sy = start.y;
        *(FloatWord *)&pos->y = (FloatWord){sy};  /* nudge: keeps the original x-then-y store schedule */
        creature->flags |= ACTOR_MOVED;
        sz = start.z;
        pos->z = sz;
        actor_grid_move(&actor_grid, self);
        actor_turn_at_rate(self, &dir, 0, 7.5f);
    } else if (creature->type == 0x1c) {
        if (actor_clip_done(self)) {
            d->push = 0;
            actor_start_clip(self, 0x14, 0x12);
        } else {
            d->push = 0;
        }
    } else {
        d->push = 0;
    }

    if (creature->anim->frame > creature->armor->reaction_rate_frames)
        creature->anim->rate = 1.0f;
    {
        int *info = (int *)((AiRecord *)d->link)->info;

        flag = 0;
        if (!knocked) {
            if (d->down_duration) {
                d->down_timer = d->down_timer - 0.033333335f;
                if (d->down_timer <= 0.0f)
                    flag = 1;
            }
            if (d->down_hit_duration) {
                d->state_timer = d->state_timer - 0.033333335f;
                if (d->state_timer <= 0.0f)
                    flag = 1;
            }
            if (!d->down_duration && !d->down_hit_duration) {
                if (actor_clip_done(self)
                    || (creature->type == 0x1c && creature->anim->clip == 0x14))
                    flag = 1;
            }
            if (creature->health < info[0])
                creature_call_for_help(creature, controlled_actor);
        } else {
            if (actor_clip_done(self)
                || (creature->type == 0x1c && creature->anim->clip == 0x14))
                flag = 1;
        }
    }

    if (!flag)
        return;
    if (!knocked) {
        d->knockdown_health = (int)((float)d->max_health * ((float)d->regen_percent * 0.01f));
        d->down_timer = 0.0f;
        d->state_timer = 0.0f;
    }
    d->push = 0;
    if (get_up) {
        int clip;

        creature->state = CREATURE_STATE_GET_UP;
        clip = creature_get_up_clip(creature);
        if (clip) {
            if (creature->type == 0x1c)
                actor_start_clip(self, clip, 6);
            else
                actor_start_clip(self, clip, 0x12);
            self->speed = 1.0f;
            creature->anim->rate = 2.0f;
        }
    } else {
        int prev;

        self->speed = 1.0f;
        prev = creature->prev_state;
        creature->anim->rate = 1.0f;
        if (prev != CREATURE_STATE_NONE && prev != CREATURE_STATE_STAGGER)
            creature_set_state(creature, prev);
        else
            creature_set_state(creature, CREATURE_STATE_IDLE);
    }
}
