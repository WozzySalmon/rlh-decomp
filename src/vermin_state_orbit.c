/* vermin_state_orbit 0x142800: An orbiting vermin. On its first update (flag 2) it shares its creature's clump texture
 * (once ever). The timer counts up 1/30 a update; until 5 s its health is timer / 5 x max_health (at least 2) and its
 * scale timer / 5 x scale, after that max_health and 1. It steps to the orbit offset from its own position
 * (vermin_orbit_offset, speed x its scale, along the creature-side axes), pulled back to within 1.25 x the creature's
 * bounding radius of the creature, turns to face along its flat step, then runs vermin_update (verified from the
 * disassembly).
 * Written this way to match: the axes, the matrix rows and the sums go through inline copy, negate, add and subtract
 * helpers. */
#include "vermin.h"
#include "attach.h"
#include "model.h"
#include "player.h"
#include "maths.h"

OWN(0x40f84c, int vermin_texture_shared);

typedef struct OrbitFrame {
    RwV3d cur; unsigned int pad_0c;
    RwV3d from; unsigned int pad_1c;
    RwV3d ownerpos; unsigned int pad_2c;
    RwV3d axis; unsigned int pad_3c;
    RwV3d side; unsigned int pad_4c;
    RwV3d off; unsigned int pad_5c;
    RwV3d delta;
    float step[4] __attribute__((aligned(16)));
    RwV3d pull; unsigned int pad_84;
    RwMatrix m;
    float speed;
} OrbitFrame;

void vermin_state_orbit(Actor *actor)
{
    VerminData *d = (VerminData *)ACTOR_DATA(actor);
    Actor *owner;
    RwV3d *p;
    RwV3d *fwd;
    OrbitFrame F;
    RwV3d *sptr;
    float age, reach, len;

    if (actor->flags & 2) {
        if (!vermin_texture_shared) {
            model_share_texture(d->owner_creature->anim->clump, actor->anim->clump);
            vermin_texture_shared = 1;
        }
    }
    { float sum = d->timer + 0.033333335f;

      d->timer = sum;
      if (sum < 5.0f) {
          int hp;
          hp = (int)(sum / 5.0f * (float)d->max_health);
          ACTOR_HEALTH(actor) = hp;
          if ((short)hp < 2)
              ACTOR_HEALTH(actor) = 2;
      } else {
          ACTOR_HEALTH(actor) = (short)d->max_health;
      } }
    age = d->timer;
    if (age < 5.0f)
        actor->model_scale = d->scale * age / 5.0f;
    else
        actor->model_scale = 1.0f;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    { float x = p->x;
      F.cur.x = x;
      F.cur.y = p->y;
      { float z = p->z;
        F.from.x = x;
        F.from.y = F.cur.y;
        F.cur.z = z;
        F.from.z = z; } }
    owner = d->owner_creature;
    p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    F.ownerpos.x = p->x; F.ownerpos.y = p->y; F.ownerpos.z = p->z;
    F.cur.y = F.ownerpos.y;
    reach = d->owner_creature->bounding_radius * 1.25f;
    if (actor->attach) {
        RwMatrix *am;
        RwV3d *src;

        fwd = &actor->forward;
        am = path_point_position(actor->attach);
        F.axis.x = am->at.x;
        src = &am->at;
        F.axis.y = src->y; F.axis.z = src->z;
    } else {
        RwV3d *src;

        fwd = &actor->forward;
        F.axis.x = actor->forward.x;
        src = fwd;
        F.axis.y = src->y; F.axis.z = src->z;
    }
    if (actor->attach)
        neg_vec3(&F.side, &((RwMatrix *)path_point_position(actor->attach))->right);
    else
        neg_vec3(&F.side, &actor->right);
    F.speed = d->speed * actor->model_scale;
    vermin_orbit_offset(&F.off, &F.axis, &F.side, &d->orbit_angle, &d->orbit_step, &F.speed);
    sptr = &F.step;
    add_vec3_each(&F.cur, &F.cur, &F.off);
    sub_vec3_each(&F.delta, &F.cur, &F.ownerpos);
    len = vermin_length(sptr, &F.delta);
    if (reach < len) {
        float k = reach / len;

        F.pull.x = k * F.delta.x; F.pull.y = k * F.delta.y; F.pull.z = k * F.delta.z;
        F.step[0] = F.ownerpos.x + F.pull.x;
        F.step[1] = F.ownerpos.y + F.pull.y;
        F.step[2] = F.ownerpos.z + F.pull.z;
        F.cur.x = F.ownerpos.x + F.pull.x;
        F.cur.y = F.ownerpos.y + F.pull.y;
        F.cur.z = F.ownerpos.z + F.pull.z;
    }
    actor_set_body_position(actor, &F.cur);
    {
        float dx = F.cur.x - F.from.x;
        float dz = F.cur.z - F.from.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        F.axis.x = dx / l;
        F.axis.y = 0.0f;
        F.axis.z = dz / l;
    }
    matrix_from_direction(&F.m, &F.axis);
    copy_vec3(&actor->right, &F.m.right);
    copy_vec3(&actor->up, &F.m.up);
    copy_vec3(&actor->forward, &F.m.at);
    vermin_update(actor);
}
