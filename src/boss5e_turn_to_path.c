/* boss5e_turn_to_path 0x10bdc0: turns boss 0x5e toward a path point at its
 * armour record's turn rate (+0x10) with actor_turn_at_rate (`away` is
 * passed on), at the boss's own height, and returns that result. Then picks
 * the clip by which side the point is on: the dot of the unit flat
 * direction to it with the negated right axis (+0x60, or the attachment's
 * first matrix row) is under 0.001 in size: clip 229; negative: 150;
 * otherwise 151; starting it (mode 1) unless it is already the lower
 * clip (verified). */
#include "boss.h"
#include "camera_actor.h"
#include "creature_update.h"

int boss5e_turn_to_path(Creature *creature, RwV3d *point, int away)
{
    Actor *actor = (Actor *)creature;
    RwV3d toward, dir, side, *p, *m;
    float dot;
    int turned, clip;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    toward.y = p->y;
    toward.x = point->x;
    toward.z = point->z;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    dir.x = toward.x - p->x;
    dir.y = toward.y - p->y;
    dir.z = toward.z - p->z;
    camera_vu0_normalize(&dir);
    if (actor->attach)
        m = (RwV3d *)path_point_position(actor->attach);
    else
        m = &actor->right;
    side.x = -m->x;
    side.y = -m->y;
    side.z = -m->z;
    dot = side.x * dir.x + side.y * dir.y + side.z * dir.z;
    turned = actor_turn_at_rate(actor, &toward, away, creature->armor->field_10);
    if (__builtin_fabsf(dot) < 0.001f)
        clip = 229;
    else if (0.0f <= dot)
        clip = 151;
    else
        clip = 150;
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 1);
    return turned;
}
