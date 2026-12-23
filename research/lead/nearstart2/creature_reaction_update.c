/* creature_reaction_update 0x122f50: per-update step of a creature in a hit reaction (light hit,
 * knock-down or get-up): slides it along the push packed in Creature word +0x23c while the clip
 * plays, runs down the knock-down timers and, when the reaction ends, goes to the get-up clip
 * (get_up != 0) or back to the previous state. */
#include "creature.h"
#include "grid.h"
#include "maths.h"
#include "gameplay.h"
#include "path.h"

/* The creature's kind record (ACTOR_DATA: the actor's +0x168), the fields this update touches.
 * Offsets are the Creature's minus 0x168. */
typedef struct CreatureKindData {
    char unknown_00[0x18];
    unsigned int field_180;      /* +0x18 = the creature's +0x180 (saved; role open) */
    char unknown_1c[0x98];
    int field_21c;               /* +0xb4 = the creature's +0x21c (percentage creature_init applies) */
    char unknown_b8[0x04];
    int field_224;               /* +0xbc = the creature's +0x224 (verified use; role open) */
    int field_228;               /* +0xc0 = the creature's +0x228 (verified use; role open) */
    char unknown_c4[0x10];
    int push;                    /* +0xd4 = the creature's +0x23c: low short signed turn (1/2048 turn
                                  * steps, its sign picks pull or push), high 16 bits the distance in
                                  * 1/256 units (verified use; role inferred) */
    int field_240;               /* +0xd8 = the creature's +0x240 */
    float field_244;             /* +0xdc = the creature's +0x244 */
    float field_248;             /* +0xe0 = the creature's +0x248 */
    struct CreatureLink *link;   /* +0xe4 = the creature's +0x24c */
} CreatureKindData;

void creature_reaction_update(Creature *creature, int knocked, int get_up)
{
    Actor *self = (Actor *)creature;
    CreatureKindData *d = (CreatureKindData *)ACTOR_DATA(creature);
    RwV3d *pos;
    RwV3d start;
    RwMatrix m;
    RwV3d one;
    RwV3d unit;
    float v[4] __attribute__((aligned(16)));
    float *pa;
    RwV3d dir;
    RwV3d target;
    RwV3d *p;
    float dist, a;
    int turn, idx;
    int *info;
    int flag;

    creature->anim->upper_playing = 0;
    if (!actor_clip_done(self)
        && creature->anim->frame < creature->armor->field_2c
        && d->push != 0) {
        pos = &creature->pos;
        p = creature->attach ? actor_target_position(creature->attach) : pos;
        start.x = p->x;
        start.y = p->y;
        start.z = p->z;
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
        __asm__("" : "=r"(pa) : "0"(v)); /* nudge: GCC must not fold the block's address; the original fills it through a pointer register */
        v[0] = unit.x;
        pa[1] = unit.y;
        pa[2] = unit.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%1)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, 0(%1)\n\t"
            : "+m"(v) : "r"(pa));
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
        pos->y = start.y;
        creature->pos.x = start.x;
        pos->z = start.z;
        creature->flags |= ACTOR_MOVED;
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

    if (creature->anim->frame > creature->armor->field_24)
        creature->anim->rate = 1.0f;
    info = (int *)((AiRecord *)d->link)->info;
    flag = 0;
    if (!knocked) {
        if (d->field_224) {
            d->field_244 = d->field_244 - 0.033333335f;
            if (d->field_244 <= 0.0f)
                flag = 1;
        }
        if (d->field_228) {
            d->field_248 = d->field_248 - 0.033333335f;
            if (d->field_248 <= 0.0f)
                flag = 1;
        }
        if (!d->field_224 && !d->field_228) {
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

    if (!flag)
        return;
    if (!knocked) {
        d->field_240 = (int)((float)d->field_180 * ((float)d->field_21c * 0.01f));
        d->field_244 = 0.0f;
        d->field_248 = 0.0f;
    }
    d->push = 0;
    if (get_up) {
        int clip;

        creature->state = 0x1800000b;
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
        if (prev != 0 && prev != 0x8000026)
            creature_set_state(creature, prev);
        else
            creature_set_state(creature, 0xd);
    }
}
