/* boss57_run_attack 0x1082f0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the positions
 * and the forward axis are copied by an inline helper (the axis in both arms of the attach test), and the direction
 * is an inline subtract).
 * Boss 0x57's run attack. Runs clip 42 at the speed of its armour record's word +0x08; on the upper clip's frame 14,
 * if the controlled actor is closer than 3x the boss's scale and in front of it (dot of the boss's forward with the
 * unit direction to it above 0.2), sends it two hits (message 10): damage 3 type 12, then its gun damage scale x 20
 * + 0.5 type 0 (verified). */
#include "creature.h"
#include "attach.h"
#include "gameplay.h"
#include "creature_update.h"
#include "boss.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void boss57_run_attack(Creature *creature)
{
    Actor *player;
    RwV3d a, b, fwd, dir, *p;
    CreatureHit hit __attribute__((aligned(16)));
    RwV3d *tv;
    float *d = (float *)ACTOR_DATA(creature);
    float len, range, dot;
    int in_reach;

    actor_step_run_clip((Actor *)creature, creature->armor->run_speed, 42);
    if (actor_upper_clip_frame((Actor *)creature) != 14)
        return;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    copy_vec3(&a, p);
    player = controlled_actor;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    copy_vec3(&b, p);
    if (creature->attach)
        copy_vec3(&fwd, &((RwMatrix *)path_point_position(creature->attach))->at);
    else
        copy_vec3(&fwd, &((Actor *)creature)->forward);
    sub_vec3(&dir, &b, &a);
    tv = (RwV3d *)&hit;
    copy_vec3(tv, &dir);
    len = boss_vu0_length_in_place(tv);
    dir.x = dir.x / len;
    dir.y = dir.y / len;
    dir.z = dir.z / len;
    range = creature->model_scale * 3.0f;
    dot = fwd.x * dir.x + fwd.y * dir.y + fwd.z * dir.z;
    in_reach = 0;
    if (len < range && 0.2f < dot)
        in_reach = 1;
    if (in_reach) {
        hit.damage = 3;
        hit.type = 12;
        hit.joint = 0;
        actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&hit, 0);
        hit.damage = (int)(d[41] * 20.0f + 0.5f);
        hit.type = 0;
        hit.joint = 0;
        actor_send_message(controlled_actor, (Actor *)creature, MSG_HIT, (int)&hit, 0);
    }
}
