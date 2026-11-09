/* swarm_orbit 0x143e50: UNCHECKED (match_check.py: NO MATCH, 228 words differ, ours 247 words, original 250; the frame (352) and the calls are the original's, but the pointers to the right and forward axes are set up later in the original (inside the attach branches) and the loads and stores are scheduled in another order)
 * State 0 of a swarm member: orbits its hive (verified from the disassembly; roles inferred; cousin of vermin_state_orbit). The hive's position lifted by the member's scale (data +0x19c) is the centre; the height band runs from centre.y - (a < 3 x scale ? a / 4 : scale x 0.75) to centre.y + a / 4, with a = +0x1a0. It steps by swarm_orbit_offset (speed +0x198; the main axis is the forward axis, the side axis the negated right axis), is pulled back to within a of the centre and clamped into the band, moves there, turns to face along its flat step (matrix_from_direction) and sets flag 0x40000. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

void swarm_orbit(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    RwV3d cur, origin, hive, axis, side, off, dv, dir;
    RwV3d *p;
    RwV3d *row;
    RwV3d *fwd = &actor->forward;
    RwV3d *rgt = &actor->right;
    RwV3d *ap = &axis;
    RwMatrix mat;
    float spd;
    float a, lo, hi, len, k;
    Actor *owner;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    origin.x = p->x;
    origin.y = p->y;
    origin.z = p->z;
    owner = *(Actor **)(d + 0x24);
    p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    hive.x = p->x;
    hive.y = p->y;
    hive.y = hive.y + *(float *)(d + 0x34);
    hive.z = p->z;
    a = *(float *)(d + 0x38);
    if (a < *(float *)(d + 0x34) * 3.0f)
        lo = hive.y - a * 0.25f;
    else
        lo = hive.y - *(float *)(d + 0x34) * 0.75f;
    hi = hive.y + a * 0.25f;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        axis.x = am->at.x; axis.y = am->at.y; axis.z = am->at.z;
    } else {
        fwd = &actor->forward;
        axis.x = fwd->x; axis.y = fwd->y; axis.z = fwd->z;
    }
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        side.z = -am->right.z; side.x = -am->right.x; side.y = -am->right.y;
    } else {
        rgt = &actor->right;
        side.x = -rgt->x; side.y = -rgt->y; side.z = -rgt->z;
    }
    spd = *(float *)(d + 0x30);
    swarm_orbit_offset(&off, ap, &side, (float *)(d + 0x28), (float *)(d + 0x2c), &spd);
    cur.x = cur.x + off.x;
    cur.y = cur.y + off.y;
    cur.z = cur.z + off.z;
    dv.x = cur.x - hive.x;
    dv.y = cur.y - hive.y;
    dv.z = cur.z - hive.z;
    len = boss_vu0_vec3_length(&dv);
    if (a < len) {
        RwV3d pull;

        k = a / len;
        pull.x = k * dv.x; pull.y = k * dv.y; pull.z = k * dv.z;
        cur.x = hive.x + pull.x;
        cur.y = hive.y + pull.y;
        cur.z = hive.z + pull.z;
    }
    if (cur.y < lo)
        cur.y = lo;
    else if (hi < cur.y)
        cur.y = hi;
    actor->flags |= 0x40000;
    actor_set_body_position(actor, &cur);
    {
        float dx = cur.x - origin.x;
        float dz = cur.z - origin.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        dir.x = dx / l;
        dir.y = 0.0f;
        dir.z = dz / l;
    }
    matrix_from_direction(&mat, &dir);
    rgt->x = mat.right.x; rgt->y = mat.right.y; rgt->z = mat.right.z;
    row = &actor->up;
    row->x = mat.up.x; row->y = mat.up.y; row->z = mat.up.z;
    fwd->x = mat.at.x; fwd->y = mat.at.y; fwd->z = mat.at.z;
}
