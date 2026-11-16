/* creature_formation_step 0x123500: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the VU0
 * helper is a plain block (a do-while loop 8-aligned the label after it), the forward vector is reloaded from its
 * stack copy (a memory-barrier nudge), and three register nudges: the second VU0 operand address pinned to s4, the
 * armour pointer to v0, the forward vector's first float to f1).
 * The per-update step of a formation follower (verified from the words; names inferred). With no formation (index
 * negative), no leader, or itself the leader, it takes CREATURE_STATE_IDLE.
 * Otherwise it reads the leader's alert level, asks
 * formation_offsets for the squad and spacing (spacing halved), and when the leader is in
 * CREATURE_STATE_MELEE or CREATURE_STATE_SELF_DESTRUCT, or came from CREATURE_STATE_SELF_DESTRUCT,
 * attacks the leader's target and stops. Else it takes its slot position in
 * the formation (formation_slot_position; its own position stays when it has none) and walks to it
 * (path_step_walk, at alert level 0) or runs to it (path_step_run, radius the spacing). With a move target set (y
 * above -1000) it changes the formation's speed limit by (distance now - distance before + run speed) / run speed,
 * the distances to the slot taken on VU0 from the previous position (+0xe0) and from the current one. When the
 * step returned nonzero at alert 0 it turns toward its own position plus the leader's forward vector; once the
 * turn is done it plays clip 1 (mode 17) or, when clip 1 already plays with nothing watched, an idle fidget (mode
 * 18). The move target ends as the slot position. The block at +0x168 is addressed through one base register
 * (formation index +0xc8, watched actor +0x70), as the original does. */
#include "creature_update.h"
#include "path.h"
#include "attach.h"

/* The distance from a to b taken on VU0 (the arrays are the function's own, as the original's: their addresses stay in registers across both uses).
   A plain block, not do { } while (0): the loop would 8-align the label after it, which the original's code does not have. */
#define VU0_DISTANCE(result, a, b) \
    { \
        float *pa = v; \
        pa[0] = (a)->x; pa[1] = (a)->y; pa[2] = (a)->z; \
        pa[4] = (b)->x; pa[5] = (b)->y; pa[6] = (b)->z; \
        __asm__ __volatile__( \
            "lqc2 $vf4, 0(%1)\n\t" \
            "lqc2 $vf5, 0(%2)\n\t" \
            "vsub.xyz $vf5, $vf5, $vf4\n\t" \
            "vmul.xyz $vf4, $vf5, $vf5\n\t" \
            "vaddy.x $vf4, $vf4, $vf4\n\t" \
            "vaddz.x $vf4, $vf4, $vf4\n\t" \
            "vsqrt Q, $vf4x\n\t" \
            "vwaitq\n\t" \
            "cfc2 $2, $vi22\n\t" \
            "mtc1 $2, %0" \
            : "=f"(result) : "r"(pa), "r"(pb), "m"(*pa), "m"(*pb) : "$2"); \
    }

#define CREATURE_LAST_POS(c) OFS(c, RwV3d, 0xe0)
#define CREATURE_FORWARD(c) OFS(c, RwV3d, 0x80)

void creature_formation_step(Creature *creature)
{
    RwV3d *mt;
    Creature *leader;
    RwV3d slot, a, b;
    RwV3d *p, *q, *r;
    int squad;
    float spacing;
    float alert;
    float before;
    float after;
    int walked;
    int clip;

    int *block = &creature->template_model;
    float v[8] __attribute__((aligned(16)));
    register float *pb __asm__("$20"); /* nudge: the original keeps the second VU0 operand address in s4 (the allocator gives it s2, ahead of the leader and the move target) */

    leader = formation_leader(creature);
    if (block[0xc8 / 4] < 0 || !leader || leader == creature) {
        creature_set_state(creature, CREATURE_STATE_IDLE);
        return;
    }
    alert = creature_alert_level(leader);
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    slot.x = p->x; slot.y = p->y; slot.z = p->z;
    formation_offsets(block[0xc8 / 4], &squad, &spacing);
    spacing = spacing * 0.5f;
    if (leader->state == CREATURE_STATE_MELEE || leader->state == CREATURE_STATE_SELF_DESTRUCT || leader->prev_state == CREATURE_STATE_SELF_DESTRUCT) {
        creature_attack_target(creature, leader->target);
        return;
    }
    formation_slot_position(creature, &slot);
    if (alert == 0.0f)
        walked = path_step_walk((Actor *)creature, &slot, spacing);
    else
        walked = path_step_run((Actor *)creature, (PathNode *)&slot, spacing);
    if (creature->move_target.y > -1000.0f) {
        pb = v + 4;
        mt = &creature->move_target;
        q = &CREATURE_LAST_POS(creature);
        a.x = q->x; a.y = q->y; a.z = q->z;
        b.x = mt->x; b.y = mt->y; b.z = mt->z;
        VU0_DISTANCE(before, &a, &b);
        q = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        a.x = q->x; a.y = q->y; a.z = q->z;
        b.x = slot.x; b.y = slot.y; b.z = slot.z;
        VU0_DISTANCE(after, &a, &b);
        {
            /* nudge: the original reads the armour record through v0 (the allocator picks v1 without the pin) */
            register ActorArmor *armor __asm__("$2") = creature->armor;

            formation_limit_speed(creature, (after - before + OFS(armor, float, 8)) / OFS(armor, float, 8));
        }
    } else {
        mt = &creature->move_target;
    }
    if (walked && alert == 0.0f) {
        RwV3d *face;
        register float fx __asm__("$f1"); /* nudge: the original loads this first float of the forward vector into f1 */

        r = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        if (leader->attach) {
            face = (RwV3d *)((char *)path_point_position(leader->attach) + 32);
            fx = face->x;
        } else {
            face = &CREATURE_FORWARD(leader);
            fx = face->x;
        }
        b.x = fx; b.y = face->y; b.z = face->z;
        asm volatile("" ::: "memory"); /* nudge: the original reloads the forward vector from its stack copy, and does not take it from the registers it was loaded in */
        {
            float sx = r->x + b.x, sy = r->y + b.y, sz = r->z + b.z;

            a.x = sx; a.y = sy; a.z = sz;
        }
        if (actor_turn_toward_point((Actor *)creature, &a, 0)) {
            clip = creature->anim->clip;
            if (clip != 1) {
                if (!(creature->flags & 0x400000))
                    actor_start_clip((Actor *)creature, 1, 17);
            } else if (!block[0x70 / 4] && actor_clip_frame((Actor *)creature) == clip) {
                int fidget = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);

                if (fidget)
                    actor_start_clip((Actor *)creature, fidget, 18);
            }
        }
    }
    creature->move_target.x = slot.x;
    mt->y = slot.y;
    mt->z = slot.z;
}
