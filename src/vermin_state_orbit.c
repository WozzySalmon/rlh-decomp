/* vermin_state_orbit 0x142800: an orbiting vermin. On its first update (flag 2) it shares its creature's clump
 * texture (once ever). The timer counts up 1/30 a update; until 5 s its health is timer / 5 x max_health (at least
 * 2) and its scale timer / 5 x scale, after that max_health and 1. It steps to the orbit offset from its own
 * position (vermin_orbit_offset, speed x its scale, along the creature-side axes), pulled back to within 1.25 x
 * the creature's bounding radius of the creature, turns to face along its flat step, then runs vermin_update
 * (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "model.h"
#include "player.h"
#include "maths.h"

/* unit vector on VU0 (vrsqrt), as the original does inline (verified) */
static void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

/* length of a vector on VU0 (vsqrt of the sum), as the original does inline (verified) */
static float vu0_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "m"(*t) : "$8");
    return r;
}

void vermin_state_orbit(Actor *actor)
{
    Vermin *vermin = (Vermin *)actor;
    Actor *owner;
    RwV3d *p;
    RwV3d cur, cur2, ownerpos, axis, side, off, new_pos, d, dir;
    RwMatrix m;
    float age, reach, speed, len;

    if (actor->flags & 2) {
        if (!vermin_texture_shared) {
            model_share_texture(vermin->owner_creature->anim->clump, actor->anim->clump);
            vermin_texture_shared = 1;
        }
    }
    age = vermin->timer + 0.033333335f;
    vermin->timer = age;
    if (age < 5.0f) {
        short health = (short)(int)(age / 5.0f * (float)vermin->max_health);

        ACTOR_HEALTH(actor) = health;
        if (!(health >= 2))
            ACTOR_HEALTH(actor) = 2;
    } else {
        ACTOR_HEALTH(actor) = (short)vermin->max_health;
    }
    age = vermin->timer;
    if (age < 5.0f)
        actor->model_scale = vermin->scale * age / 5.0f;
    else
        actor->model_scale = 1.0f;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur = *p;
    cur2 = *p;
    owner = vermin->owner_creature;
    p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    ownerpos = *p;
    cur.y = ownerpos.y;   /* the step starts at the creature's height, not its own (verified: the original stores the creature's y over its position's) */
    reach = owner->bounding_radius * 1.25f;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        axis.x = am->at.x; axis.y = am->at.y; axis.z = am->at.z;
    } else {
        axis.x = actor->forward.x; axis.y = actor->forward.y; axis.z = actor->forward.z;
    }
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        side.x = -am->right.x; side.y = -am->right.y; side.z = -am->right.z;
    } else {
        side.x = -actor->right.x; side.y = -actor->right.y; side.z = -actor->right.z;
    }
    speed = vermin->speed * actor->model_scale;
    vermin_orbit_offset(&off, &axis, &side, &vermin->orbit_angle, &vermin->orbit_step, &speed);
    cur.x = cur.x + off.x;
    cur.y = cur.y + off.y;
    cur.z = cur.z + off.z;
    d.x = cur.x - ownerpos.x;
    d.y = cur.y - ownerpos.y;
    d.z = cur.z - ownerpos.z;
    len = vu0_length(&d);
    if (reach < len) {
        float k = reach / len;
        RwV3d pull;

        pull.x = k * d.x; pull.y = k * d.y; pull.z = k * d.z;
        cur.x = ownerpos.x + pull.x;
        cur.y = ownerpos.y + pull.y;
        cur.z = ownerpos.z + pull.z;
    }
    new_pos = cur;
    actor_set_body_position(actor, &new_pos);
    {
        float dx = new_pos.x - cur2.x;
        float dz = new_pos.z - cur2.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        dir.x = dx / l;
        dir.y = 0.0f;
        dir.z = dz / l;
    }
    matrix_from_direction(&m, &dir);
    actor->right = m.right;
    actor->up = m.up;
    actor->forward = m.at;
    vermin_update(actor);
}
