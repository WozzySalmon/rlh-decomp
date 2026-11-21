/* creature_formation_step 0x123500: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 270 words, original
 * 270; the turn block's forward-vector float is f5 where the original has f1, and the three point sums keep other
 * float registers and a different schedule).
 * The file was a forced match before 2026-11-20: its
 * three register pins and empty asm were dropped under the owner's rule of 2026-11-19. Reading the stacked turn
 * vector through a float pointer reproduces the original's store-then-reload without an asm barrier.
 * 2026-11-21: the two VU0 distances are maths.h's VU0_DISTANCE_T8 on the function's float[8] (26 -> 24); the
 * file's own macro, which listed the move-target pointer and both halves as unused asm inputs to steer the saved
 * registers, is gone. 2026-11-21: one-statement blocks around the three turn-vector stores and the sum stores take
 * the turn block from 24 to 18 words; the face pointer and the stack stores now match.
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
        mt = &creature->move_target;
        q = &CREATURE_LAST_POS(creature);
        a.x = q->x; a.y = q->y; a.z = q->z;
        b.x = mt->x; b.y = mt->y; b.z = mt->z;
        VU0_DISTANCE_T8(before, v, a, b);
        q = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        a.x = q->x; a.y = q->y; a.z = q->z;
        b.x = slot.x; b.y = slot.y; b.z = slot.z;
        VU0_DISTANCE_T8(after, v, a, b);
        {
            ActorArmor *armor = creature->armor;

            formation_limit_speed(creature, (after - before + OFS(armor, float, 8)) / OFS(armor, float, 8));
        }
    } else {
        mt = &creature->move_target;
    }
    if (walked && alert == 0.0f) {
        RwV3d *face;
        float fx;

        r = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        if (leader->attach) {
            face = (RwV3d *)((char *)path_point_position(leader->attach) + 32);
            fx = face->x;
        } else {
            face = &CREATURE_FORWARD(leader);
            fx = face->x;
        }
        /* nudge: the three one-statement blocks give the turn vector's stores the original's order
           and float registers; they write no instruction. */
        do { b.x = fx; } while (0);
        do { b.y = face->y; } while (0);
        do { b.z = face->z; } while (0);
        {
            float *bp = (float *)&b;
            float sx = r->x + bp[0], sy = r->y + bp[1], sz = r->z + bp[2];

            do { a.x = sx; a.y = sy; a.z = sz; } while (0); /* nudge: the sum stores' block fixes their schedule */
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
