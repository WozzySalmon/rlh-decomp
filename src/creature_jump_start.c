/* creature_jump_start 0x116c70: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the file's
 * own jump counter is gp-relative (OWN), the kind data base is built once (ACTOR_DATA) and the record's address is
 * stored through it, the velocity is copied through a pointer to the record's velocity member, the floor test is
 * written floor_y > start_y, and start_y is stored before the probe copy).
 * Starts a creature's jump with `velocity`.
 * Takes the next of the 32 jump records (landing the creature that still
 * holds it), turns gravity off, and fills it: the clip-187 record, the
 * take-off height, the floor 10 below (collision_floor_height_below),
 * roll 180 when its up axis points down (else 0), gravity 19.6132 and
 * the velocity. If the clip exists, plays it once (mode 2) and sets the
 * animation rate to the clip length over 1.5x jump_speed_for_distance of
 * take-off and floor heights, when that is above 0. State 0xb8000001;
 * if the floor is already above the take-off height it lands at once
 * (verified). */
#include "creature.h"
#include "collision.h"
#include "attach.h"
#include "creature_update.h"

OWN(0x40f660, int creature_jump_next);

void creature_jump_start(Creature *creature, RwV3d *velocity)
{
    Actor *actor = (Actor *)creature;
    JumpRecord *rec = &creature_jumps[creature_jump_next];
    RwV3d pos, probe, *p, *v;
    float *up;
    char *d = ACTOR_DATA(actor);   /* the kind's record: the original builds this base first and stores the record's address at +212 */
    float roll, length, speed;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    actor_disable_gravity(actor);
    *(JumpRecord **)(d + 212) = rec;
    if (rec->creature)
        creature_jump_land(rec->creature);
    rec->clip = anim_clip_lookup(187, actor->anim->group);
    if (actor->attach)
        up = (float *)path_point_position(actor->attach);
    else
        up = (float *)&actor->right;
    roll = (up[5] < 0.0f) ? 180.0f : 0.0f;
    rec->roll = roll;
    rec->start_y = pos.y;
    probe.x = pos.x; probe.y = pos.y; probe.z = pos.z;
    rec->floor_y = collision_floor_height_below(&probe, 0, 10.0f);
    v = &rec->velocity;
    v->x = velocity->x;
    v->y = velocity->y;
    v->z = velocity->z;
    rec->creature = creature;
    rec->gravity = 19.6132f;
    if (rec->clip) {
        actor_start_clip(actor, 187, 2);
        length = anim_clip_length(actor->anim);
        speed = jump_speed_for_distance(rec->start_y, rec->floor_y, 0.0f);
        if (0.0f < speed)
            actor->anim->rate = length / (speed * 1.5f);
    }
    creature->state = CREATURE_STATE_JUMP;
    if (rec->floor_y > rec->start_y)
        creature_jump_land(creature);
    creature_jump_next = (creature_jump_next + 1) % 32;
}
