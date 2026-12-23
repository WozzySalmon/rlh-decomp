/* iris_door_contact 0x1b5c28: an actor touching an iris door (closed, or open with a nonzero word 29 and not a kind-7 actor): if its body's radius reaches the door's plane and it moved across it since its last position, puts it at the bounce point (inferred). */
#include "iris_door.h"
#include "system.h"
#include "maths.h"
#include "water.h"

void iris_door_contact(Actor *door, Actor *other_in)
{
    DoorData *d = DOOR_DATA(door);
    IrisDoorDeform *deform = iris_door_deforms + *(int *)((char *)d + 0x78);
    RwV3d *other_pos, *door_pos, *p, *last;
    RwV3d delta, pos, normal, target, move, bounce, nrm2, vv;
    float plane_off, dist_old, dist_new, radius, t, u;
    double a, b, c;
    /* nudge: the original keeps the toucher in $19 */
    register Actor *other asm("$19");

    other = other_in;

    if (deform->contact_off != 0)
        return;
    if (d->requested == DOOR_OPEN) {
        if (*(int *)&d->spawn_pos.y == 0)   /* word 29 (open) */
            return;
        if (other->kind == 7)
            return;
    }
    other_pos = other->attach ? actor_target_position(other->attach) : &other->pos;
    door_pos = door->attach ? actor_target_position(door->attach) : &door->pos;
    delta.z = other_pos->z - door_pos->z;
    delta.x = other_pos->x - door_pos->x;
    delta.y = other_pos->y - door_pos->y;
    door_pos = door->attach ? actor_target_position(door->attach) : &door->pos;
    pos.x = door_pos->x;
    pos.y = door_pos->y;
    pos.z = door_pos->z;
    if (door->attach) {
        RwV3d *row = (RwV3d *)path_point_position(door->attach);
        normal.z = -row->z;
        normal.x = -row->x;
        normal.y = -row->y;
    } else {
        normal.z = -door->right.z;
        normal.y = -door->right.y;
        normal.x = -door->right.x;
    }
    plane_off = -(pos.x * normal.x + pos.y * normal.y + pos.z * normal.z);
    last = &other->last_pos;
    dist_old = plane_distance(last, &normal, plane_off);
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    dist_new = plane_distance(p, &normal, plane_off);
    radius = ((Body *)other->body)->radius;
    a = fptodp(dist_new);
    if (a < 0.0)
        a = -a;
    if (!(a < fptodp(radius)))
        return;
    b = fptodp(dist_old - dist_new);
    if (b < 0.0)
        b = -b;
    if (!(b > 1e-06))
        return;
    a = fptodp(dist_old);
    if (a < 0.0)
        a = -a;
    b = a - fptodp(radius);
    a = fptodp(dist_old);
    if (a < 0.0)
        a = -a;
    c = fptodp(dist_new);
    if (c < 0.0)
        c = -c;
    t = dptofp(b / (a - c));
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    move.x = p->x - last->x;
    move.y = p->y - last->y;
    move.z = p->z - last->z;
    nrm2.x = normal.x;
    nrm2.y = normal.y;
    nrm2.z = normal.z;
    vv.x = move.x;
    vv.y = move.y;
    vv.z = move.z;
    vec3_bounce_off_plane(&bounce, &nrm2, &vv, 1.0f);
    u = 1.0f - t;
    target.x = last->x + move.x * t + bounce.x * u;
    target.y = last->y + move.y * t + bounce.y * u;
    target.z = last->z + move.z * t + bounce.z * u;
    actor_move_body(other, &target);
}
