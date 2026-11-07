/* boss57_run_attack 0x1082f0: boss 0x57's run attack. Runs clip 42 at the
 * speed of its armour record's word +0x08; on the upper clip's frame 14, if
 * the controlled actor is closer than 3x the boss's scale and in front of
 * it (dot of the boss's forward with the unit direction to it above 0.2),
 * sends it two hits (message 10): damage 3 type 12, then its gun damage
 * scale x 20 + 0.5 type 0 (verified). */
#include "creature.h"
#include "attach.h"
#include "gameplay.h"
#include "creature_update.h"

void boss57_run_attack(Creature *creature)
{
    Actor *player;
    RwV3d a, b, fwd, dir, *p;
    RwMatrix *m;
    CreatureHit hit;
    float len, range, dot;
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
        m = path_point_position(creature->attach);
        p = &m->at;
    } else {
        p = &((Actor *)creature)->forward;
    }
    fwd.x = p->x; fwd.y = p->y; fwd.z = p->z;
    dir.x = b.x - a.x;
    dir.y = b.y - a.y;
    dir.z = b.z - a.z;
    len = vu0_sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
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
        actor_send_message(controlled_actor, (Actor *)creature, 10, (int)&hit, 0);
        hit.damage = (int)(creature->gun_damage_scale * 20.0f + 0.5f);
        hit.type = 0;
        hit.joint = 0;
        actor_send_message(controlled_actor, (Actor *)creature, 10, (int)&hit, 0);
    }
}
