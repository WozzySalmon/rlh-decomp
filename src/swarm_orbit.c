/* swarm_orbit 0x143e50: UNCHECKED (match_check.py: NO MATCH, 193 words differ, ours 249 words, original 250; the
 * frame (352), the six saved registers, the prologue, the cur/origin values' one load per component and the calls
 * are the original's; what differs is the store order of the cur/origin copy (the original 0, 4, 16, 20, 24, 8 of
 * the frame, ours 0, 16, 4, 20, 8, 24), the hive's y written twice by the original (the copy, then the copy plus
 * the scale), where the pointer to the forward axis is materialised, the side-axis copy's load/negate/store
 * grouping, the slots (the length helper's aligned temporary at sp+112, pull at 128, the matrix at 144; ours 192,
 * 112, 128) and some temporary registers (f2/f3)).
 * State 0 of a swarm member: orbits its hive (verified from the disassembly; roles inferred; cousin of vermin_state_orbit). The hive's position lifted by the member's scale (data +0x19c) is the centre; the height band runs from centre.y - (a < 3 x scale ? a / 4 : scale x 0.75) to centre.y + a / 4, with a = +0x1a0. It steps by swarm_orbit_offset (speed +0x198; the main axis is the forward axis, the side axis the negated right axis), is pulled back to within a of the centre and clamped into the band, moves there, turns to face along its flat step (matrix_from_direction) and sets flag 0x40000 in flags2. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

void swarm_orbit(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, origin, hive, axis, side, off, dv, pull;
    RwV3d *p;
    RwV3d *rgt, *fwd;
    RwMatrix mat;
    float spd;
    float a, lo, hi, len, k;
    Actor *owner;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = origin.x = p->x;
    cur.y = origin.y = p->y;
    cur.z = origin.z = p->z;
    owner = *(Actor **)(d + 0x24);
    p = owner->attach ? actor_target_position(owner->attach) : &owner->pos;
    hive.x = p->x;
    hive.y = p->y;
    hive.z = p->z;
    hive.y = p->y + *(float *)(d + 0x34);
    a = *(float *)(d + 0x38);
    if (a < *(float *)(d + 0x34) * 3.0f)
        lo = hive.y - a * 0.25f;
    else
        lo = hive.y - *(float *)(d + 0x34) * 0.75f;
    hi = hive.y + a * 0.25f;
    fwd = &actor->forward;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        axis.x = am->at.x;
        p = &am->at;
        axis.y = p->y;
        axis.z = p->z;
    } else {
        axis.x = fwd->x;
        axis.y = fwd->y;
        axis.z = fwd->z;
    }
    rgt = &actor->right;
    if (actor->attach) {
        RwMatrix *am = path_point_position(actor->attach);

        side.z = -am->right.z; side.x = -am->right.x; side.y = -am->right.y;
    } else {
        side.x = -rgt->x; side.y = -rgt->y; side.z = -rgt->z;
    }
    spd = *(float *)(d + 0x30);
    swarm_orbit_offset(&off, &axis, &side, (float *)(d + 0x28), (float *)(d + 0x2c), &spd);
    cur.x = cur.x + off.x;
    cur.y = cur.y + off.y;
    cur.z = cur.z + off.z;
    dv.x = cur.x - hive.x;
    dv.y = cur.y - hive.y;
    dv.z = cur.z - hive.z;
    len = boss_vu0_vec3_length(&dv);
    if (a < len) {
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
    actor->flags2 |= 0x40000;
    actor_set_body_position(actor, &cur);
    {
        float dx = cur.x - origin.x;
        float dz = cur.z - origin.z;
        float l = vu0_sqrt(dx * dx + dz * dz);

        axis.x = dx / l;
        axis.y = 0.0f;
        axis.z = dz / l;
    }
    matrix_from_direction(&mat, &axis);
    p = &actor->right;
    p->x = mat.right.x; p->y = mat.right.y; p->z = mat.right.z;
    p = &actor->up;
    p->x = mat.up.x; p->y = mat.up.y; p->z = mat.up.z;
    p = &actor->forward;
    p->x = mat.at.x; p->y = mat.at.y; p->z = mat.at.z;
}
