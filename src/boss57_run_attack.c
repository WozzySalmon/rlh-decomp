/* boss57_run_attack 0x1082f0: UNCHECKED (match_check.py: NO MATCH, 22 words differ, ours 153 words, original 153;
 * the facing read keeps the vector's x in $f0 where the original has $f1 (the pattern of actor_aim_at_target), and
 * the y and z loads move after the direction maths where the original keeps the three loads together; 2026-11-20:
 * was a forced match, its register pin and empty asm dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the length is boss.h's boss_vu0_length_in_place over the hit record's own aligned slot (copy of
 * dir, no separate temporary), the forward's x is loaded in each arm of the attach test (pinned $f1), the forward
 * is copied before a memory barrier, and the gun scale is read off the kind's record base.
 * Boss 0x57's run attack. Runs clip 42 at the
 * speed of its armour record's word +0x08; on the upper clip's frame 14, if
 * the controlled actor is closer than 3x the boss's scale and in front of
 * it (dot of the boss's forward with the unit direction to it above 0.2),
 * sends it two hits (message 10): damage 3 type 12, then its gun damage
 * scale x 20 + 0.5 type 0 (verified). */
#include "creature.h"
#include "attach.h"
#include "gameplay.h"
#include "creature_update.h"
#include "boss.h"

void boss57_run_attack(Creature *creature)
{
    Actor *player;
    RwV3d a, b, fwd, dir, *p;
    CreatureHit hit __attribute__((aligned(16)));
    RwV3d *tv;
    float *d = (float *)ACTOR_DATA(creature);
    float len, range, dot;
    float fx;
    int in_reach;

    actor_step_run_clip((Actor *)creature, 42, creature->armor->field_08);
    if (actor_upper_clip_frame((Actor *)creature) != 14)
        return;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    a.x = p->x; a.y = p->y; a.z = p->z;
    player = controlled_actor;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    b.x = p->x; b.y = p->y; b.z = p->z;
    if (creature->attach) {
        p = &path_point_position(creature->attach)->at;
        fx = p->x;
    } else {
        p = &((Actor *)creature)->forward;
        fx = p->x;
    }
    fwd.x = fx;
    fwd.y = p->y; fwd.z = p->z;
    dir.x = b.x - a.x;
    dir.y = b.y - a.y;
    dir.z = b.z - a.z;
    tv = (RwV3d *)&hit;
    tv->x = dir.x; tv->y = dir.y; tv->z = dir.z;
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
