/* creature_reaction_update 0x122f50: per-update step of a creature in a hit reaction (light hit,
 * knock-down or get-up): slides it along the push packed in Creature word +0x23c while the clip
 * plays, runs down the knock-down timers and, when the reaction ends, goes to the get-up clip
 * (get_up != 0) or back to the previous state. */
#include "creature.h"
#include "grid.h"
#include "maths.h"
#include "gameplay.h"

#define REACTION_PUSH(c) ACTOR_FIELD(c, int, 0x23c)   /* low short: signed turn (the sign picks pull or push) as 1/2048-turn steps; high 16 bits: distance in 1/256 units (verified use; role inferred) */

void creature_reaction_update(Creature *creature, int knocked, int get_up)
{
    Actor *self = (Actor *)creature;
    AnimState *anim = creature->anim;
    ActorArmor *armor = creature->armor;
    int *info;
    int flag;

    anim->upper_playing = 0;
    if (!actor_clip_done(self)
        && anim->frame < armor->field_2c
        && REACTION_PUSH(creature) != 0) {
        RwV3d start, unit, target, dir;
        RwMatrix m;
        RwV3d *p;
        float dist, a;
        int turn, idx;

        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        start.x = p->x;
        start.y = p->y;
        start.z = p->z;
        turn = (short)REACTION_PUSH(creature);
        dist = (float)(REACTION_PUSH(creature) >> 16) * 0.00390625f;
        a = (float)(turn < 0 ? -turn : turn) * 6.2831855f * 0.00048828125f * 2048.0f / 6.2831855f;
        idx = (int)a & 0x7ff;
        matrix_identity(&m);
        m.right.x = cos_table[idx];
        m.right.y = 0.0f;
        m.right.z = -sin_table[idx];
        m.up.x = 0.0f;
        m.up.y = 1.0f;
        m.up.z = 0.0f;
        m.at.x = sin_table[idx];
        m.at.y = 0.0f;
        m.at.z = cos_table[idx];
        {
            RwV3d one;
            one.x = 1.0f;
            one.y = 0.0f;
            one.z = 0.0f;
            vec3_mul_matrix(&unit, &m, &one);
        }
        {
            float t[4] __attribute__((aligned(16)));

            t[0] = unit.x; t[1] = unit.y; t[2] = unit.z; t[3] = 0.0f;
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
            unit.x = t[0]; unit.y = t[1]; unit.z = t[2];
        }
        start.x = start.x + unit.x * dist;
        start.y = start.y + unit.y * dist;
        start.z = start.z + unit.z * dist;
        if (turn < 0) {
            target.x = start.x + unit.x;
            target.y = start.y + unit.y;
            target.z = start.z + unit.z;
        } else {
            target.x = start.x - unit.x;
            target.y = start.y - unit.y;
            target.z = start.z - unit.z;
        }
        dir = target;
        creature->pos.x = start.x;
        creature->pos.y = start.y;
        creature->pos.z = start.z;
        creature->flags |= ACTOR_MOVED;
        actor_grid_move(&actor_grid, self);
        actor_turn_at_rate(self, &dir, 0, 7.5f);
    } else if (creature->type == 0x1c) {
        if (actor_clip_done(self)) {
            REACTION_PUSH(creature) = 0;
            actor_start_clip(self, 0x14, 0x12);
        } else {
            REACTION_PUSH(creature) = 0;
        }
    } else {
        REACTION_PUSH(creature) = 0;
    }

    anim = creature->anim;
    if (creature->armor->field_24 < anim->frame)
        anim->rate = 1.0f;
    info = (int *)((AiRecord *)creature->link)->info;
    flag = 0;
    if (!knocked) {
        if (creature->field_224) {
            creature->field_244 = creature->field_244 - 0.033333335f;
            if (creature->field_244 <= 0.0f)
                flag = 1;
        }
        if (creature->field_228) {
            creature->field_248 = creature->field_248 - 0.033333335f;
            if (creature->field_248 <= 0.0f)
                flag = 1;
        }
        if (!creature->field_224 && !creature->field_228) {
            if (actor_clip_done(self))
                flag = 1;
            else if (creature->type == 0x1c && creature->anim->clip == 0x14)
                flag = 1;
        }
        if (creature->health < info[0])
            creature_call_for_help(creature, controlled_actor);
    } else {
        if (actor_clip_done(self))
            flag = 1;
        else if (creature->type == 0x1c && creature->anim->clip == 0x14)
            flag = 1;
    }

    if (!flag)
        return;
    if (!knocked) {
        creature->field_244 = 0.0f;
        creature->field_248 = 0.0f;
        creature->field_240 = (int)((float)creature->field_180 * ((float)creature->field_21c * 0.01f));
    }
    REACTION_PUSH(creature) = 0;
    if (!get_up) {
        int prev;

        self->speed = 1.0f;
        prev = creature->prev_state;
        creature->anim->rate = 1.0f;
        if (prev == CREATURE_STATE_NONE || prev == CREATURE_STATE_STAGGER)
            creature_set_state(creature, CREATURE_STATE_IDLE);
        else
            creature_set_state(creature, prev);
    } else {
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
    }
}
