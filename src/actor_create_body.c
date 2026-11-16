/* actor_create_body 0x18b1f8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since
 * body_pool_take is called with 352 (a function-pointer cast, as invisible_door_panel does), the contact-callback
 * store of zero (a differently typed store, so the kind load is kept across it) and the position copied through a
 * pointer by a static helper).
 * Gives an actor a collision body: takes one from the pool (releasing any it had), links it, chooses its callbacks
 * by kind, snaps a ground-bound actor onto the floor below it, then lets the kind's message 0x74 adjust the body.
 */
#include "actor_create.h"
#include "actor_kind.h"
#include "collision.h"
#include "effect.h"
#include "gameplay.h"

/* A position copied member by member through a pointer (inferred: the original's stores are x off the actor, y and z off a pointer to it). */
static inline void pos_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void actor_create_body(Actor *actor)
{
    Body *body;

    if (actor->body != 0)
        body_pool_release(actor->body);
    body = (Body *)((void *(*)(int))body_pool_take)(352);
    actor->body = body;
    actor->field_110 = actor->kind_record->field_40;
    actor_size_from_model(actor);
    body->actor = actor;

    if (actor->type == 0x66 && EFFECT_ZONE_DATA(actor)->flag_b == 1)
        body->post_cb = 0;
    else if (collision_kind_special(actor))
        body->post_cb = 0;
    else if (actor->field_100 & 0x20)
        body->post_cb = body_collide_walls;
    else
        body->post_cb = 0;

    if (actor->kind == KIND_DOOR) {
        body->sweep_enabled = 0;
        body->pre_cb = collision_box_walls;
    } else {
        body->sweep_enabled = 1;
        body->pre_cb = body_place_from_matrix;
    }

    if (collision_kind_special(actor)) {
        if (actor->kind == KIND_DOOR)
            body->in_contact_list = 1;
        else
            body->in_contact_list = 0;
    } else {
        body->in_contact_list = 1;
    }
    body->sweep_flag = 0;

    /* The zero is stored through the contact-callback view of the field (the same word as sweep_flag): a store of another
       type, so the compiler keeps the kind it loaded and doesn't reload it after the store (inferred). */
    if (collision_kind_special(actor) || !(actor->flags & 0x10) || actor->kind == KIND_WEAPON
        || (actor->kind == KIND_PROP && actor->type != 0x66) || (actor->flags & 0x60000)) {
        BODY_CONTACT_CB(body) = 0;
    } else if (actor->type == 0x66 || actor->kind == KIND_PLAYER) {
        BODY_CONTACT_CB(body) = body_ground_probe;
    } else {
        RwV3d *base;
        RwV3d at, from;
        int hit;
        float floor;

        if (actor->attach != 0)
            base = actor_target_position(actor->attach);
        else
            base = &actor->pos;
        at.x = base->x;
        at.y = base->y;
        at.z = base->z;
        hit = 0;
        at.y = at.y + 0.1f;
        from.x = at.x;
        from.y = at.y;
        from.z = at.z;
        floor = collision_floor_height_below(&from, &hit, 10.0f);
        if ((unsigned int)(actor->type - 0x19) < 2) {
            if (hit != 0) {
                at.y = floor;
                pos_copy(&actor->pos, &at);
                actor->flags = actor->flags | ACTOR_MOVED;
            }
            BODY_CONTACT_CB(body) = body_ground_probe;
        } else if (at.y - floor <= 0.5f && hit != 0 && actor->type != 0x29) {
            at.y = floor;
            pos_copy(&actor->pos, &at);
            actor->flags = actor->flags | ACTOR_MOVED;
            BODY_CONTACT_CB(body) = body_ground_probe;
        } else {
            body->sweep_flag = 0;
        }
    }

    body->init_cb = body_place_from_actor;
    if (actor->kind == KIND_PROP)
        body->bounds_cb = collision_prop_bounds;
    else
        body->bounds_cb = collision_cylinder_bounds;
    if (body->init_cb != 0)
        body->init_cb(body);
    body->field_110 = 1.0f;
    if (actor->kind_record->message != 0)
        actor->kind_record->message(actor, 0, 0x74, (int)&body->field_110, 0);
}
