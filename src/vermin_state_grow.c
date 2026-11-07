/* vermin_state_grow 0x142c78: a growing vermin. The timer counts up 1/30 a update; until 5 s its health
 * is timer / 5 x max_health (at least 2), after that max_health. It flies to the spot `scale` units
 * ahead of its creature (along the creature's forward axis), at most the armour record's float +8 per
 * update, facing back along its step (matrix_from_direction of the unit step it came by). Within 0.25 of
 * the spot, or nearer than that float, it tells the creature (message 0x4f) it has arrived
 * (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "player.h"
#include "system.h"

/* length of a vector on VU0 as the original does inline (verified) */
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

void vermin_state_grow(Actor *actor)
{
    Vermin *vermin = (Vermin *)actor;
    Actor *owner;
    ActorArmor *armor;
    RwV3d *owner_pos, *owner_fwd, *p;
    RwV3d ahead, spot, from, delta, step, face, to;
    RwMatrix m;
    float max_step, scale, len, age;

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

    owner = vermin->owner_creature;
    armor = ACTOR_ARMOR(owner);
    max_step = armor->field_08;
    owner_pos = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    scale = vermin->scale;
    owner_fwd = owner->attach ? &path_point_position(owner->attach)->at : &owner->forward;
    ahead.x = scale * owner_fwd->x;
    ahead.y = scale * owner_fwd->y;
    ahead.z = scale * owner_fwd->z;
    spot.z = owner_pos->z + ahead.z;
    spot.x = owner_pos->x + ahead.x;
    spot.y = owner_pos->y + ahead.y;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    from = *p;
    delta.x = spot.x - from.x;
    delta.y = spot.y - from.y;
    delta.z = spot.z - from.z;
    len = vu0_length(&delta);
    if (len < 0.25f || !(len >= max_step)) {
        actor_send_message(owner, actor, 0x4f, 0, 0);
        return;
    }
    {
        float k = max_step / len;

        step.x = delta.x * k;
        step.y = delta.y * k;
        step.z = delta.z * k;
    }
    to.x = from.x + step.x;
    to.y = from.y + step.y;
    to.z = from.z + step.z;
    actor_set_body_position(actor, &to);
    face.x = from.x - to.x;
    face.y = 0.0f;
    face.z = from.z - to.z;
    unit_vector(&face);
    matrix_from_direction(&m, &face);
    actor->right = m.right;
    actor->up = m.up;
    actor->forward = m.at;
}
