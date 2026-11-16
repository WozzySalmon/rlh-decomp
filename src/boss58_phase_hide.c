/* boss58_phase_hide 0x109b60: UNCHECKED (match_check.py: NO MATCH, 266 words differ, ours 492 words, original 501;
 * the frame (256) and the first 83 words are the original's; the four sub-phase bodies and the hit block are
 * scheduled differently and 9 words of the original's spills are missing).
 * Boss 0x58's hide phase (the port's note, inferred). Each update the first timer (boss58_point_x) falls and the
 * second (boss58_point_y) rises by 1/30. When the first is under 0 the boss
 * leaves its phase: in CREATURE_STATE_BOSS58_RETREAT it goes idle (sub-phase
 * 5, with a new 7 to 9 timer, CREATURE_STATE_IDLE) or starts clip 11 (new 1
 * to 2 timer, sub-phase 5); in any state but CREATURE_STATE_MELEE it calls
 * boss58_enter_retreat. Outside the retreat state it returns 0.
 * Otherwise it works from the ground-plane direction to the player and its own forward axis, through the sub-phase
 * in the data word at +0x258: 0 turns to the player and starts clip 112 (clears the second timer), 1 waits for the
 * clip and starts clip 95, 2 moves along the forward axis at the armour's speed scaled by boss58_phase_value until
 * the player is behind it (then 3), 3 turns toward the player (15 x forward + direction, normalised, the boss's
 * three axes rebuilt) and moves at 0.8 of that speed until it faces the player (then 2). Last, with the blend
 * value over 1e-6 and the player within 2.5, it hits the player (messages 10 twice: {3, 12, 0}, then damage 80 x
 * the gun damage scale + 0.5) and keeps the first timer at 4 or more; returns 1.

The sub-phase is a six-entry jump table (0x3f57b0): 0 to 3 are the bodies above and 4 and 5 go to the same place as the default (verified: the table's words read out of the executable). The phase word and the gun damage scale are reached off the +0x168 data block pointer, as the original does (verified). The three axis-row copies go through three pointer locals because the original keeps all three row addresses in registers at once (verified: v0, v1 and a0 hold +0x60, +0x70 and +0x80 before the stores). Claims about what the numbers mean are inferred; the arithmetic, branches, calls and stores are verified against the disassembly. */
#include "creature_update.h"
#include "rand.h"
#include "player.h"

OWN(0x40f590, float boss58_point_x);
OWN(0x40f594, float boss58_point_y);

int boss58_phase_hide(Creature *creature)
{
    RwV3d c_pos __attribute__((aligned(16)));
    RwV3d player_pos;
    RwV3d dir;
    RwV3d forward;
    RwV3d unit __attribute__((aligned(16)));
    RwV3d turn __attribute__((aligned(16)));
    RwMatrix m;
    int reply;
    int reply2;
    RwV3d *u;
    RwV3d *p;
    RwV3d *last;
    RwV3d *up_row;
    RwV3d *fwd_row;
    char *data = ACTOR_DATA(creature);   /* the creature's data block, as the original works from it */
    float value;

    boss58_point_x = boss58_point_x - 1.0f / 30.0f;
    boss58_point_y = boss58_point_y + 1.0f / 30.0f;
    if (boss58_point_x < 0.0f) {
        if (creature->state == CREATURE_STATE_BOSS58_RETREAT) {
            if (*(int *)(data + 0xf0) == 5) {
                actor_start_idle((Actor *)creature);
                boss58_point_x = rand_float_range(7.0f, 9.0f);
                creature->state = CREATURE_STATE_IDLE;
                creature->flags2 &= ~4;
                creature->flags &= 0x7fffffff;
                ((Actor *)creature)->field_c4 = 0;
            } else {
                actor_start_clip((Actor *)creature, 11, 17);
                boss58_point_x = rand_float_range(1.0f, 2.0f);
                *(int *)(data + 0xf0) = 5;
                creature->flags2 &= ~4;
                creature->flags &= 0x7fffffff;
                ((Actor *)creature)->field_c4 = 0;
            }
        } else if (creature->state != CREATURE_STATE_MELEE) {
            boss58_enter_retreat(creature);
        }
    }
    if (creature->state != CREATURE_STATE_BOSS58_RETREAT)
        return 0;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    c_pos.x = p->x; c_pos.y = p->y; c_pos.z = p->z;
    p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;
    dir.x = player_pos.x - c_pos.x;
    dir.y = 0.0f;
    dir.z = player_pos.z - c_pos.z;
    if (creature->attach) {
        p = (RwV3d *)((char *)path_point_position(creature->attach) + 32);
        forward.x = p->x;
    } else {
        p = &((Actor *)creature)->forward;
        forward.x = p->x;
    }
    forward.y = p->y; forward.z = p->z;
    u = &unit;                      /* the pointer form here: the original's unit copy reads back through it */
    u->x = dir.x; u->y = dir.y; u->z = dir.z;
    boss_vu0_normalize_in_place(u);
    dir.x = u->x; dir.y = u->y; dir.z = u->z;
    actor_send_message(controlled_actor, (Actor *)creature, MSG_IS_DOWN, (int)&reply, 0);
    value = 0.0f;
    switch (*(int *)(data + 0xf0)) {
    case 0:
        if (actor_turn_toward_point((Actor *)creature, &player_pos, 0)) {
            actor_start_clip((Actor *)creature, 112, 18);
            *(int *)(data + 0xf0) = 1;
            boss58_point_y = 0.0f;
        }
        break;
    case 1:
        if (actor_clip_done((Actor *)creature)) {
            actor_start_clip((Actor *)creature, 95, 1);
            *(int *)(data + 0xf0) = 2;
        }
        break;
    case 2:
        value = boss58_phase_value();
        {
            float speed = creature->armor->field_08 * value;
            float sx = speed * forward.x;
            float sy = speed * forward.y;
            float sz = speed * forward.z;
            unit.x = sx; unit.y = sy; unit.z = sz;
            c_pos.x = c_pos.x + sx; c_pos.y = c_pos.y + sy; c_pos.z = c_pos.z + sz;
        }
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        last = &((Actor *)creature)->last_pos;
        last->x = p->x; last->y = p->y; last->z = p->z;
        actor_set_body_position((Actor *)creature, &c_pos);
        creature->flags2 |= 0x40000;
        if (reply == 0) {
            if (dir.x * forward.x + dir.y * forward.y + dir.z * forward.z < 0.0f)
                *(int *)(data + 0xf0) = 3;
        }
        break;
    case 3:
        value = boss58_phase_value();
        turn.x = forward.x * 15.0f;
        turn.y = forward.y * 15.0f;
        turn.z = forward.z * 15.0f;
        turn.x = turn.x + dir.x;
        turn.y = turn.y + dir.y;
        turn.z = turn.z + dir.z;
        unit.x = turn.x; unit.y = turn.y; unit.z = turn.z;   /* the original copies the vector both before */
        boss_vu0_normalize_in_place(&turn);
        unit.x = turn.x; unit.y = turn.y; unit.z = turn.z;   /* and after the normalise (verified: two sets of stores) */
        matrix_from_direction(&m, &unit);
        last = &creature->back_axis;
        up_row = &((Actor *)creature)->up;
        fwd_row = &((Actor *)creature)->forward;
        last->x = m.right.x; last->y = m.right.y; last->z = m.right.z;
        up_row->x = m.up.x; up_row->y = m.up.y; up_row->z = m.up.z;
        fwd_row->x = m.at.x; fwd_row->y = m.at.y; fwd_row->z = m.at.z;
        {
            float speed = creature->armor->field_08 * 0.8f * value;
            turn.x = speed * unit.x; turn.y = speed * unit.y; turn.z = speed * unit.z;
        }
        c_pos.x = c_pos.x + turn.x; c_pos.y = c_pos.y + turn.y; c_pos.z = c_pos.z + turn.z;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        last = &((Actor *)creature)->last_pos;
        last->x = p->x; last->y = p->y; last->z = p->z;
        actor_set_body_position((Actor *)creature, &c_pos);
        creature->flags2 |= 0x40000;
        if (reply == 0) {
            if (dir.x * forward.x + dir.y * forward.y + dir.z * forward.z > 0.995f)   /* 0.995: the original loads 0x3f7eb852 at 0x10a15c (verified; was 0.99) */
                *(int *)(data + 0xf0) = 2;
        }
        break;
    case 4:
    case 5:
        break;
    }
    if (value > 1e-6) {
        unit.x = c_pos.x; unit.y = c_pos.y; unit.z = c_pos.z;
        turn.x = player_pos.x; turn.y = player_pos.y; turn.z = player_pos.z;
        m.right.x = unit.x; m.right.y = unit.y; m.right.z = unit.z;
        m.up.x = turn.x; m.up.y = turn.y; m.up.z = turn.z;
        if (boss_vu0_distance_in_place(&m.right, &m.up) < 2.5f) {
            actor_send_message(controlled_actor, (Actor *)creature, MSG_IS_DOWN, (int)&reply2, 0);
            if (reply2 == 0) {
                ((int *)&unit)[0] = 3;
                ((int *)&unit)[1] = 12;
                ((int *)&unit)[2] = 0;
                actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&unit, 0);
                ((int *)&unit)[0] = (int)(*(float *)(data + 0xa4) * 80.0f + 0.5f);
                ((int *)&unit)[1] = 0;
                ((int *)&unit)[2] = 0;
                actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&unit, 0);
                if (boss58_point_x < 4.0f)
                    boss58_point_x = 4.0f;
            }
        }
    }
    return 1;
}
