/* boss58_phase_hide 0x109b60: UNCHECKED (match_check.py: NO MATCH, 482 words differ, ours 494 words, original 501; a first translation: all branches and calls are the original's, the frame (272 against 256) and the register use are not). Boss 0x58's hide phase (the port's note, inferred). Each update the first timer (boss58_point_x) falls and the second (boss58_point_y) rises by 1/30. When the first is under 0 the boss leaves its phase: in the retreat state 0x180001f4 it goes idle (sub-phase 5, with a new 7 to 9 timer, state 13) or starts clip 11 (new 1 to 2 timer, sub-phase 5); in any state but 0x8000001 it calls boss58_enter_retreat. Outside the retreat state it returns 0. Otherwise it works from the ground-plane direction to the player and its own forward axis, through the sub-phase in the data word at +0x258: 0 turns to the player and starts clip 112 (clears the second timer), 1 waits for the clip and starts clip 95, 2 moves along the forward axis at the armour's speed scaled by boss58_phase_value until the player is behind it (then 3), 3 turns toward the player (15 x forward + direction, normalised, the boss's three axes rebuilt) and moves at 0.8 of that speed until it faces the player (then 2). Last, with the blend value over 1e-6 and the player within 2.5, it hits the player (messages 10 twice: {3, 12, 0}, then damage 80 x the gun damage scale + 0.5) and keeps the first timer at 4 or more; returns 1 (verified: the arithmetic, branches and calls; roles inferred). */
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
    char *data = (char *)creature + 0x168;   /* the creature's data block, as the original works from it */
    float value;

    boss58_point_x = boss58_point_x - 1.0f / 30.0f;
    boss58_point_y = boss58_point_y + 1.0f / 30.0f;
    if (boss58_point_x < 0.0f) {
        if (creature->state == 0x180001f4) {
            if (*(int *)(data + 0xf0) == 5) {
                actor_start_idle((Actor *)creature);
                boss58_point_x = rand_float_range(7.0f, 9.0f);
                creature->flags2 &= ~4;
                creature->flags &= 0x7fffffff;
                creature->state = 13;
                ((Actor *)creature)->field_c4 = 0;
            } else {
                actor_start_clip((Actor *)creature, 11, 17);
                boss58_point_x = rand_float_range(1.0f, 2.0f);
                *(int *)(data + 0xf0) = 5;
                creature->flags2 &= ~4;
                creature->flags &= 0x7fffffff;
                ((Actor *)creature)->field_c4 = 0;
            }
        } else if (creature->state != 0x8000001) {
            boss58_enter_retreat(creature);
        }
    }
    if (creature->state != 0x180001f4)
        return 0;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    c_pos.x = p->x; c_pos.y = p->y; c_pos.z = p->z;
    p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    player_pos.x = p->x; player_pos.y = p->y; player_pos.z = p->z;
    dir.x = player_pos.x - c_pos.x;
    dir.y = 0.0f;
    dir.z = player_pos.z - c_pos.z;
    if (creature->attach)
        p = (RwV3d *)((char *)path_point_position(creature->attach) + 32);
    else
        p = (RwV3d *)((char *)creature + 0x80);
    forward.x = p->x; forward.y = p->y; forward.z = p->z;
    u = &unit;
    u->x = dir.x; u->y = dir.y; u->z = dir.z;
    boss_vu0_normalize_in_place(u);
    dir.x = u->x; dir.y = u->y; dir.z = u->z;
    actor_send_message(controlled_actor, (Actor *)creature, 113, (int)&reply, 0);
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
            u->x = speed * forward.x; u->y = speed * forward.y; u->z = speed * forward.z;
        }
        c_pos.x = c_pos.x + u->x; c_pos.y = c_pos.y + u->y; c_pos.z = c_pos.z + u->z;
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
        turn.x = forward.x * 15.0f + dir.x;
        turn.y = forward.y * 15.0f + dir.y;
        turn.z = forward.z * 15.0f + dir.z;
        u->x = turn.x; u->y = turn.y; u->z = turn.z;
        boss_vu0_normalize_in_place(&turn);
        u->x = turn.x; u->y = turn.y; u->z = turn.z;
        matrix_from_direction(&m, u);
        creature->back_axis.x = m.right.x; creature->back_axis.y = m.right.y; creature->back_axis.z = m.right.z;
        ((Actor *)creature)->up.x = m.up.x; ((Actor *)creature)->up.y = m.up.y; ((Actor *)creature)->up.z = m.up.z;
        ((Actor *)creature)->forward.x = m.at.x; ((Actor *)creature)->forward.y = m.at.y; ((Actor *)creature)->forward.z = m.at.z;
        {
            float speed = creature->armor->field_08 * 0.8f * value;
            turn.x = speed * u->x; turn.y = speed * u->y; turn.z = speed * u->z;
        }
        c_pos.x = c_pos.x + turn.x; c_pos.y = c_pos.y + turn.y; c_pos.z = c_pos.z + turn.z;
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        last = &((Actor *)creature)->last_pos;
        last->x = p->x; last->y = p->y; last->z = p->z;
        actor_set_body_position((Actor *)creature, &c_pos);
        creature->flags2 |= 0x40000;
        if (reply == 0) {
            if (dir.x * forward.x + dir.y * forward.y + dir.z * forward.z > 0.99f)
                *(int *)(data + 0xf0) = 2;
        }
        break;
    case 4:
    case 5:
        break;
    }
    if (value > 1e-6) {
        float *w = (float *)&m;   /* the original reuses the matrix's space for the two vectors the distance works on */
        w[0] = c_pos.x; w[1] = c_pos.y; w[2] = c_pos.z;
        w[4] = player_pos.x; w[5] = player_pos.y; w[6] = player_pos.z;
        if (boss_vu0_distance_in_place((RwV3d *)w, (RwV3d *)(w + 4)) < 2.5f) {
            actor_send_message(controlled_actor, (Actor *)creature, 113, (int)&reply2, 0);
            if (reply2 == 0) {
                ((int *)u)[0] = 3;
                ((int *)u)[1] = 12;
                ((int *)u)[2] = 0;
                actor_send_message(controlled_actor, (Actor *)creature, 10, (int)u, 0);
                ((int *)u)[0] = (int)(creature->gun_damage_scale * 80.0f + 0.5f);
                ((int *)u)[1] = 0;
                ((int *)u)[2] = 0;
                actor_send_message(controlled_actor, (Actor *)creature, 10, (int)u, 0);
                if (boss58_point_x < 4.0f)
                    boss58_point_x = 4.0f;
            }
        }
    }
    return 1;
}
