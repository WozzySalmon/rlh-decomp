/* vermin_state_orbit 0x142800: an orbiting vermin. On its first update (flag 2) it shares its creature's clump texture (once ever). The timer counts up 1/30 a update; until 5 s its health is timer / 5 x max_health (at least 2) and its scale timer / 5 x scale, after that max_health and 1. It steps to the orbit offset from its own position (vermin_orbit_offset, speed x its scale, along the creature-side axes), pulled back to within 1.25 x the creature's bounding radius of the creature, turns to face along its flat step, then runs vermin_update (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "model.h"
#include "player.h"
#include "maths.h"
#include "path.h"

OWN(0x40f84c, int vermin_texture_shared);   /* this file's: the original reaches it gp-relative here and in vermin_groups_clear */

void vermin_state_orbit(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, cur2, ownerpos, axis, side, off, d3;
    float v[4] __attribute__((aligned(16)));   /* the vector the VU0 length reads */
    RwV3d pull;
    RwMatrix m;
    RwV3d *p, *rgt, *fwd;
    float reach, speed, len;

    if (actor->flags & 2) {
        if (!vermin_texture_shared) {
            model_share_texture(OFS(d, Actor *, 0x24)->anim->clump, actor->anim->clump);
            vermin_texture_shared = 1;
        }
    }
    OFS(d, float, 0x20) = OFS(d, float, 0x20) + 0.033333335f;
    if (OFS(d, float, 0x20) < 5.0f) {
        register int hp asm("$3");   /* nudge: the original keeps the converted health in v1 and its sign extension in v0 */

        hp = (int)(OFS(d, float, 0x20) / 5.0f * (float)OFS(d, unsigned int, 0x18));
        ACTOR_HEALTH(actor) = (short)hp;
        if ((short)hp < 2)
            ACTOR_HEALTH(actor) = 2;
    } else {
        ACTOR_HEALTH(actor) = (short)OFS(d, unsigned int, 0x18);
    }
    if (OFS(d, float, 0x20) < 5.0f)
        actor->model_scale = OFS(d, float, 0x34) * OFS(d, float, 0x20) / 5.0f;
    else
        actor->model_scale = 1.0f;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    cur2.x = cur.x;
    cur2.y = cur.y;
    cur2.z = cur.z;
    p = OFS(d, Actor *, 0x24)->attach ? actor_target_position(OFS(d, Actor *, 0x24)->attach) : &OFS(d, Actor *, 0x24)->pos;
    ownerpos.x = p->x;
    ownerpos.y = p->y;
    ownerpos.z = p->z;
    cur.y = ownerpos.y;
    reach = OFS(d, Actor *, 0x24)->bounding_radius * 1.25f;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        axis.x = am->at.x;
        p = &am->at;
        axis.y = p->y;
        axis.z = p->z;
        fwd = &actor->forward;
    } else {
        fwd = &actor->forward;
        axis.x = actor->forward.x;
        axis.y = fwd->y;
        axis.z = fwd->z;
    }
    rgt = &actor->right;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        float rx = am->right.x;
        float ry = am->right.y;
        float rz = am->right.z;

        side.x = -rx;
        side.y = -ry;
        side.z = -rz;
    } else {
        side.x = -actor->right.x;
        side.y = -rgt->y;
        side.z = -rgt->z;
    }
    speed = OFS(d, float, 0x30) * actor->model_scale;
    vermin_orbit_offset(&off, &axis, &side, &OFS(d, float, 0x28), &OFS(d, float, 0x2c), &speed);
    cur.x = cur.x + off.x;
    cur.y = cur.y + off.y;
    cur.z = cur.z + off.z;
    d3.x = cur.x - ownerpos.x;
    d3.y = cur.y - ownerpos.y;
    d3.z = cur.z - ownerpos.z;
    {
        float *vp = v;

        vp[0] = d3.x;
        vp[1] = d3.y;
        vp[2] = d3.z;
    }
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(len) : "r"(v) : "memory");
    if (reach < len) {
        float k = reach / len;

        pull.x = k * d3.x; pull.y = k * d3.y; pull.z = k * d3.z;
        v[0] = ownerpos.x + pull.x;
        v[1] = ownerpos.y + pull.y;
        v[2] = ownerpos.z + pull.z;
        cur.x = ownerpos.x + pull.x;
        cur.y = ownerpos.y + pull.y;
        cur.z = ownerpos.z + pull.z;
    }
    actor_set_body_position(actor, &cur);
    {
        float dx = cur.x - cur2.x;
        float dz = cur.z - cur2.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        axis.x = dx / l;
        axis.y = 0.0f;
        axis.z = dz / l;
    }
    matrix_from_direction(&m, &axis);
    actor->right.x = m.right.x;
    rgt->y = m.right.y;
    rgt->z = m.right.z;
    actor->up.x = m.up.x;
    p = &actor->up;
    p->y = m.up.y;
    p->z = m.up.z;
    actor->forward.x = m.at.x;
    p = &actor->forward;
    p->y = m.at.y;
    p->z = m.at.z;
    vermin_update(actor);
}
