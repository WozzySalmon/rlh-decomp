/* iris_door_contact 0x1b5c28: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 288 words, original 288;
 * in the normal's block the floats sit in other registers (f1, f2 and f3 rotated); 2026-11-20: was a forced match,
 * its two register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the bounce normal
 * copy's y and z keep f0 and f1, the move values are loaded in the original's order, and the final target reads
 * last_pos directly.
 * An actor touching an iris door (closed, or open with a nonzero word 29 and not a
 * kind-7 actor): if its body's radius reaches the door's plane and it moved across it since its last position,
 * puts it at the bounce point (inferred). */
#include "iris_door.h"
#include "actor_kind.h"
#include "system.h"
#include "maths.h"
#include "water.h"

void iris_door_contact(Actor *door, Actor *other)
{
    DoorData *d = DOOR_DATA(door);
    IrisDoorDeform *deform = iris_door_deforms + *(int *)((char *)d + 0x78);
    RwV3d *other_pos, *door_pos, *p;
    RwV3d *last;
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
    dx = other_pos->x - door_pos->x;
    dy = other_pos->y - door_pos->y;
    dz = other_pos->z - door_pos->z;
    delta.y = dy;
    delta.x = dx;
    delta.z = dz;
    door_pos = door->attach ? actor_target_position(door->attach) : &door->pos;
    pos.x = door_pos->x;
    pos.y = door_pos->y;
    pos.z = door_pos->z;
    if (door->attach) {
        RwV3d *row = (RwV3d *)path_point_position(door->attach);
        nx1 = -row->x;
        ny1 = -row->y;
        nz1 = -row->z;
        normal.z = nz1;
        normal.x = nx1;
        normal.y = ny1;
    } else {
        RwV3d *rp = &door->right;
        nx2 = -door->right.x;
        ny2 = -rp->y;
        nz2 = -rp->z;
        normal.x = nx2;
        normal.y = ny2;
        normal.z = nz2;
    }
    plane_off = -(pos.x * normal.x + pos.y * normal.y + pos.z * normal.z);
    last = &other->last_pos;
    dist_old = plane_distance(last, &normal, plane_off);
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
    l1 = last->z;
    pz = p->z;
    mz = pz - l1;
    l1 = last->y;
    lx = other->last_pos.x;
    py = p->y;
    px = p->x;
    mx = px - lx;
    my = py - l1;
    move.x = mx;
    move.y = my;
    move.z = mz;
    nx3 = normal.x;
    ny3 = normal.y;
    nz3 = normal.z;
    nrm2.x = nx3;
    nrm2.y = ny3;
    nrm2.z = nz3;
    vv.x = move.x;
    vv.y = move.y;
    vv.z = move.z;
    vec3_bounce_off_plane(&bounce, &nrm2, &vv, 1.0f);
    u = 1.0f - t;
    target.x = other->last_pos.x + move.x * t + bounce.x * u;
    target.y = other->last_pos.y + move.y * t + bounce.y * u;
    target.z = other->last_pos.z + move.z * t + bounce.z * u;
    actor_move_body(other, &target);
}
