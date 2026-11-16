/* iris_door_contact 0x1b5c28: an actor touching an iris door (closed, or open with a nonzero word 29 and not a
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
    IrisDoorDeform *deform = IRIS_DOOR_DEFORM(door);
    RwV3d *other_pos, *door_pos, *p;
    RwV3d delta, pos, normal, bounce, move, target;
    float plane_off, dist_old, dist_new, radius, t, u;
    double a, b, c;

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
    delta.x = other_pos->x - door_pos->x;
    delta.y = other_pos->y - door_pos->y;
    delta.z = other_pos->z - door_pos->z;
    door_pos = door->attach ? actor_target_position(door->attach) : &door->pos;
    pos = *door_pos;
    if (door->attach) {
        RwV3d *row = (RwV3d *)path_point_position(door->attach);
        normal.x = -row->x;
        normal.y = -row->y;
        normal.z = -row->z;
    } else {
        normal.x = -door->right.x;
        normal.y = -door->right.y;
        normal.z = -door->right.z;
    }
    plane_off = -(pos.x * normal.x + pos.y * normal.y + pos.z * normal.z);
    dist_old = plane_distance(&other->last_pos, &normal, plane_off);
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
    move.x = p->x - other->last_pos.x;
    move.y = p->y - other->last_pos.y;
    move.z = p->z - other->last_pos.z;
    vec3_bounce_off_plane(&bounce, &normal, &move, 1.0f);
    u = 1.0f - t;
    target.x = other->last_pos.x + move.x * t + bounce.x * u;
    target.y = other->last_pos.y + move.y * t + bounce.y * u;
    target.z = other->last_pos.z + move.z * t + bounce.z * u;
    actor_move_body(other, &target);
}
