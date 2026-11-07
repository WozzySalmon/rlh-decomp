/* creature_leap_attack 0x116e90: a creature leaps at the point `to`. The
 * flat distance d to it sets a vertical speed sqrt(d * 19.6132) / 30 and a
 * horizontal one half of that scaled to the direction (VU0 roots); gravity
 * and collision are turned off, the next jump record is taken (landing its
 * old holder) and filled like creature_jump_start's, with the clip of the
 * type's pod attack record (creature_pod_attacks) played in mode 6 with
 * root scale 0 when anim_clip_lookup finds it; state 0x3800000c
 * (verified). */
#include "creature.h"
#include "collision.h"
#include "script_actions.h"
#include "creature_update.h"

void creature_leap_attack(Actor *actor, RwV3d *to)
{
    Creature *creature = (Creature *)actor;
    JumpRecord *rec = &creature_jumps[creature_jump_next];
    AttackRecord *attack;
    RwV3d pos, probe, vel, delta, *p;
    float length, vy;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    delta.x = to->x - pos.x;
    delta.y = 0.0f;
    delta.z = to->z - pos.z;
    vel.x = delta.x;
    vel.y = delta.y;
    vel.z = delta.z;
    length = vu0_sqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    vy = vu0_sqrt(length * 19.6132f);
    vy = vy * (1.0f / 30.0f);
    vel.y = vy;
    vel.x = delta.x * vy / length * 0.5f;
    vel.z = delta.z * vy / length * 0.5f;
    actor_disable_gravity(actor);
    body_set_collision_param(actor, 0);
    creature->partner = (int *)rec;
    if (rec->creature)
        creature_jump_land(rec->creature);
    attack = creature_attack_by_index(actor->type, creature_pod_attacks, actor->anim->group, 0);
    rec->clip = anim_clip_lookup(attack->clip, actor->anim->group);
    probe.x = pos.x; probe.y = pos.y; probe.z = pos.z;
    rec->roll = 0.0f;
    rec->floor_y = collision_floor_height_below(&probe, 0, 10.0f);
    rec->start_y = pos.y;
    rec->velocity.x = vel.x;
    rec->velocity.y = vel.y;
    rec->velocity.z = vel.z;
    rec->gravity = 19.6132f;
    rec->creature = creature;
    if (rec->clip) {
        actor_start_clip(actor, attack->clip, 6);
        actor->anim->root_scale = 0.0f;
    }
    creature->state = 0x3800000c;
    creature_jump_next = (creature_jump_next + 1) % 32;
}
