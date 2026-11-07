/* npc_choose_step_aside 0x1327a8: picks a clear spot beside the character for
 * it to step aside from `other` (Nick) and stores it as its move target;
 * returns nonzero when one was found. Tries to the side across the line
 * between them (random side when the other faces straight along it), then
 * straight along that line. */
#include "npc.h"
#include "camera_actor.h"
#include "rand.h"

static RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

int npc_choose_step_aside(Actor *actor, Actor *other)
{
    RwV3d p, q, d, n, t, r, x;
    float reach = actor->bounding_radius * 1.25f;
    float side, dot;
    int found;

    p = *position_of(actor);
    q = *position_of(other);
    if (other->attach) {
        float *row = (float *)path_point_position(other->attach);
        d.x = row[8]; d.y = row[9]; d.z = row[10];
    } else {
        d = other->forward;
    }
    n.x = p.x - q.x;
    n.y = 0.0f;
    n.z = p.z - q.z;
    camera_vu0_normalize(&n);
    t.x = n.z;
    t.y = 0.0f;
    t.z = -n.x;
    dot = d.x * n.x + d.y * n.y + d.z * n.z;
    if (0.99f < dot) {
        side = reach;
        if (rand_short() & 1)
            side = -reach;
        x.x = p.x + side * t.x;
        x.y = p.y + side * t.y;
        x.z = p.z + side * t.z;
        if (npc_step_aside_clear(actor, &x))
            goto found;
        x.x = p.x - side * t.x;
        x.y = p.y - side * t.y;
        x.z = p.z - side * t.z;
        if (npc_step_aside_clear(actor, &x))
            goto found;
        {
            float rad = actor->bounding_radius;
            x.x = p.x + rad * n.x;
            x.y = p.y + rad * n.y;
            x.z = p.z + rad * n.z;
        }
        found = npc_step_aside_clear(actor, &x);
    } else {
        if (other->attach) {
            float *row = (float *)path_point_position(other->attach);
            r.x = -row[0]; r.y = -row[1]; r.z = -row[2];
        } else {
            r.x = -other->right.x; r.y = -other->right.y; r.z = -other->right.z;
        }
        if (r.x * n.x + r.y * n.y + r.z * n.z < 0.0f) {
            x.x = p.x + reach * t.x;
            x.y = p.y + reach * t.y;
            x.z = p.z + reach * t.z;
        } else {
            x.x = p.x - reach * t.x;
            x.y = p.y - reach * t.y;
            x.z = p.z - reach * t.z;
        }
        if (npc_step_aside_clear(actor, &x))
            goto found;
        x.x = p.x + reach * n.x;
        x.y = p.y + reach * n.y;
        x.z = p.z + reach * n.z;
        found = npc_step_aside_clear(actor, &x);
    }
    if (found)
        goto store;
    return found;
found:
    found = 1;
store:
    ((Npc *)actor)->move_target = x;
    ((Npc *)actor)->step_radius = actor->bounding_radius * 0.25f;
    return found;
}
