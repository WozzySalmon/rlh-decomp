/* iris_door_contact 0x1b5c28: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the vectors go
 * through inline copy, negate and subtract helpers, and the last position is read from the actor each time).
 * An actor touching an iris door (closed, or open with a nonzero word 29 and not a kind-7 actor): if its body's
 * radius reaches the door's plane and it moved across it since its last position, puts it at the bounce point
 * (inferred). */
#include "iris_door.h"
#include "actor_kind.h"
#include "system.h"
#include "maths.h"
#include "water.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void iris_door_contact(Actor *door, Actor *other)
{
    DoorData *d = DOOR_DATA(door);
    IrisDoorDeform *deform = iris_door_deforms + *(int *)((char *)d + 0x78);
    RwV3d *other_pos, *door_pos, *p;
    RwV3d delta, pos, normal, target, move, bounce, nrm2, vv;
    float plane_off, dist_old, dist_new, radius, t, u, dx, dy, dz, nx1, ny1, nz1, nx2, ny2, nz2;
    float mx, my;
    float l1, lx, pz, mz;
    float px, py;
    float nx3, ny3, nz3;
    double a, b, c, a2, a3;
    double zero;
    if (deform->contact_off != 0)
        return;
    if (d->requested == DOOR_OPEN) {
        if (*(int *)&d->spawn_pos.y == 0)   /* word 29 (open) */
            return;
        if (other->kind == KIND_CREATURE)
            return;
    }
    other_pos = other->attach ? actor_target_position(other->attach) : &other->pos;
    door_pos = door->attach ? actor_target_position(door->attach) : &door->pos;
    sub_vec3(&delta, other_pos, door_pos);
    door_pos = door->attach ? actor_target_position(door->attach) : &door->pos;
    copy_vec3(&pos, door_pos);
    if (door->attach)
        neg_vec3(&normal, &((RwMatrix *)path_point_position(door->attach))->right);
    else
        neg_vec3(&normal, &door->right);
    plane_off = -(pos.x * normal.x + pos.y * normal.y + pos.z * normal.z);
    dist_old = plane_distance(&other->last_pos, &normal, plane_off);
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    dist_new = plane_distance(p, &normal, plane_off);
    radius = ((Body *)other->body)->radius;
    zero = 0.0;
    a = fptodp(dist_new);
    if (a < zero)
        a = -a;
    if (!(a < fptodp(radius)))
        return;
    a = fptodp(dist_old - dist_new);
    if (a < zero)
        a = -a;
    if (!(a > 1e-06))
        return;
    a2 = fptodp(dist_old);
    if (a2 < zero)
        a2 = -a2;
    b = a2 - fptodp(radius);
    a3 = fptodp(dist_old);
    if (a3 < zero)
        a3 = -a3;
    c = fptodp(dist_new);
    if (c < zero)
        c = -c;
    t = dptofp(b / (a3 - c));
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    sub_vec3(&move, p, &other->last_pos);
    copy_vec3(&nrm2, &normal);
    copy_vec3(&vv, &move);
    vec3_bounce_off_plane(&bounce, &nrm2, &vv, 1.0f);
    u = 1.0f - t;
    target.x = other->last_pos.x + move.x * t + bounce.x * u;
    target.y = other->last_pos.y + move.y * t + bounce.y * u;
    target.z = other->last_pos.z + move.z * t + bounce.z * u;
    actor_move_body(other, &target);
}
