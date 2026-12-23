/* boss58_phase_hide 0x109b60: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the vectors go
 * through inline copy, add and scale helpers and maths.h's inline VU0 ones, with one 16-byte slot used in turn for
 * the step, the new facing, the distance and the hit).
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
 * three axes rebuilt) and moves at 0.8 of that speed until it faces the player
 * (dot above 0.995) or the player's MSG_IS_DOWN reply is non-zero (then 2; verified: the bne at +0x5d4 goes
 * straight to the store). Last, with the blend
 * value over 1e-6 and the player within 2.5, it hits the player (messages 10 twice: {3, 12, 0}, then damage 80 x
 * the gun damage scale + 0.5) and keeps the first timer at 4 or more; returns 1.

The sub-phase is a six-entry jump table (0x3f57b0): 0 to 3 are the bodies above and 4 and 5 go to the same place as the default (verified: the table's words read out of the executable). The phase word and the gun damage scale are reached off the +0x168 data block pointer, as the original does (verified). The three axis-row copies go through file-local inlined helpers. Claims about what the numbers mean are inferred; the arithmetic, branches, calls and stores are verified against the disassembly. */
#include "creature_update.h"
#include "rand.h"
#include "player.h"
#include "maths.h"

OWN(0x40f590, float boss58_point_x);
OWN(0x40f594, float boss58_point_y);

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* o += v x k. */
static __inline__ void add_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(o, o, &p);
}

/* o = v x k + w. */
static __inline__ void scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(o, &p, w);
}

/* Sets the creature's three axes from the way it faces. */
static __inline__ void face_along(Creature *creature, RwV3d *direction)
{
    RwMatrix m;

    matrix_from_direction(&m, direction);
    copy_vec3(&creature->back_axis, &m.right);
    copy_vec3(&((Actor *)creature)->up, &m.up);
    copy_vec3(&((Actor *)creature)->forward, &m.at);
}

int boss58_phase_hide(Creature *creature)
{
    RwV3d c_pos;
    RwV3d player_pos;
    RwV3d dir;
    RwV3d forward;
    int reply;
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
    copy_vec3(&c_pos, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
    copy_vec3(&player_pos, controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos);
    dir.x = player_pos.x - c_pos.x;
    dir.y = 0.0f;
    dir.z = player_pos.z - c_pos.z;
    if (creature->attach)
        copy_vec3(&forward, &((RwMatrix *)path_point_position(creature->attach))->at);
    else
        copy_vec3(&forward, &((Actor *)creature)->forward);
    vec3_normalize_inline(&dir);
    {
        /* one 16-byte slot, used in turn for the step, the new facing, the distance and the hit, as the original's
         * frame shows (its own block's variables, inferred) */
        union { RwV3d v; int hit[3]; } scratch;
        RwV3d *facing = &scratch.v;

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
            scale_vec3(&scratch.v, &forward, creature->armor->field_08 * value);
            add_vec3(&c_pos, &c_pos, &scratch.v);
            copy_vec3(&((Actor *)creature)->last_pos, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
            actor_set_body_position((Actor *)creature, &c_pos);
            creature->flags2 |= 0x40000;
            if (reply == 0) {
                if (dir.x * forward.x + dir.y * forward.y + dir.z * forward.z < 0.0f)
                    *(int *)(data + 0xf0) = 3;
            }
            break;
        case 3:
            value = boss58_phase_value();
            scale_add(&scratch.v, &forward, 15.0f, &dir);
            vec3_normalize_inline(&scratch.v);
            face_along(creature, facing);
            add_scaled(&c_pos, &scratch.v, creature->armor->field_08 * 0.8f * value);
            copy_vec3(&((Actor *)creature)->last_pos, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
            actor_set_body_position((Actor *)creature, &c_pos);
            creature->flags2 |= 0x40000;
            if (reply != 0 || dir.x * forward.x + dir.y * forward.y + dir.z * forward.z > 0.995f) {   /* 0.995: the original loads 0x3f7eb852 at 0x10a15c (verified; was 0.99) */
                *(int *)(data + 0xf0) = 2;
            }
            break;
        case 4:
        case 5:
            break;
        }
        if (value > 1e-6) {
            RwV3d other;

            copy_vec3(&scratch.v, &c_pos);
            copy_vec3(&other, &player_pos);
            if (vec3_distance_inline(&scratch.v, &other) < 2.5f) {
                int reply2;

                actor_send_message(controlled_actor, (Actor *)creature, MSG_IS_DOWN, (int)&reply2, 0);
                if (reply2 == 0) {
                    scratch.hit[0] = 3;
                    scratch.hit[1] = 12;
                    scratch.hit[2] = 0;
                    actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&scratch, 0);
                    scratch.hit[0] = (int)(*(float *)(data + 0xa4) * 80.0f + 0.5f);
                    scratch.hit[1] = 0;
                    scratch.hit[2] = 0;
                    actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&scratch, 0);
                    if (boss58_point_x < 4.0f)
                        boss58_point_x = 4.0f;
                }
            }
        }
        return 1;
    }
}
