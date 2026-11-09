/* invisible_door_panel 0x1a9510: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Gives an invisible door its collision body (the port's barrier.rs cites it): takes a body from the pool when the actor has none (cleared, 352 bytes,
 * pointing at the actor, its frame the attached actor's matrix or the actor's own axes), then, when the panel has a size (x or y above 1e-6, and z above
 * 1e-6; the compares are on doubles, soft float), stores the half sizes x and y and the height z in the actor's box and copies the box to the body (a vector copy, member by member), and sets the body's
 * pre-callback to collision_box_walls (verified from the words; the parameter roles are inferred from invisible_door_init's call). */
#include "door.h"
#include "collision.h"
#include "attach.h"
#include "system.h"

#define PANEL_EPSILON 1e-6    /* a double (verified: 0x3eb0c6f7a0b5ed8d) */

void invisible_door_panel(Actor *actor, float x, float z, float y)
{
    Body *body = actor->body;
    RwV3d *src;
    RwV3d *dst;

    if (!body) {
        body = ((void *(*)(int))body_pool_take)(352);
        actor->body = body;
        memset(body, 0, 352);
        body->actor = actor;
        body->frame = actor->attach ? path_point_position(actor->attach) : (RwMatrix *)&actor->right;
    }
    body = actor->body;
    if ((x > PANEL_EPSILON || y > PANEL_EPSILON) && z > PANEL_EPSILON) {
        actor->height = z;
        actor->box_size_x = x * 0.5f;
        actor->box_size_z = y * 0.5f;
        src = (RwV3d *)&actor->box_size_x;
        dst = (RwV3d *)&body->box_half_x;
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    body->pre_cb = collision_box_walls;
}
