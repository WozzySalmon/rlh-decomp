/* invisible_door_init 0x12d9c0: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 93 words, original 93; register choice and store order around the centre stores and the kind compare: the original loads the kind into a0 after reading field_40 through a0, ours uses other registers).
 * Invisible door init (verified: disassembly; roles inferred). Sets the output trigger (data +0x1c) to whether
 * the door starts open (state 2), sizes the panel, and gives the actor a collision body of its own box: a size of
 * x = data +0x2c by height = data +0x30, a centre at the origin, the body's callbacks (init: body_place_from_actor;
 * bounds: collision_prop_bounds for kind 0x15, else collision_cylinder_bounds), and the wall flag bits chosen by
 * the option word at data +0x28 (bit 0 clear, bit 1, 2 and 0x10 set turn bits off). Starting open it also clears
 * the actor's class flags and the body's pre callback. */
#include "collision.h"
#include "gameplay.h"
#include "door.h"
#include "actor_create.h"

void invisible_door_init(Actor *actor)
{
    InvisibleDoorData *d = INVISIBLE_DOOR_DATA(actor);
    Body *body;
    float *size, *centre;
    float px, pz;
    int kind;
    unsigned int flags;
    unsigned int bits;

    trigger_set(d->output, d->state == 2);
    invisible_door_panel(actor, DOOR_PANEL_X(d), DOOR_PANEL_Z(d), 0.0f);
    body = (Body *)ACTOR_BODY(actor);
    if (d->state == 2) {
        actor->class_flags = 0;
        body->pre_cb = 0;
    }
    size = &actor->box_size_x;   /* box_size_x, height, box_size_z */
    px = DOOR_PANEL_X(d);
    pz = DOOR_PANEL_Z(d);
    size[0] = px;
    size[1] = pz;
    size[2] = 0.0f;
    actor_bounding_radius(actor);
    kind = actor->kind;
    centre = &actor->box_centre_x;   /* box_centre_x, field_124, box_centre_z */
    centre[0] = 0.0f;
    centre[2] = 0.0f;
    centre[1] = 0.1f;
    actor->field_110 = actor->kind_record->field_40;
    body->init_cb = body_place_from_actor;
    body->actor = actor;
    body->post_cb = 0;
    body->in_contact_list = 0;
    body->sweep_flag = 0;
    if (kind == 0x15)
        body->bounds_cb = collision_prop_bounds;
    else
        body->bounds_cb = collision_cylinder_bounds;
    if (body->init_cb)
        body->init_cb(body);
    flags = DOOR_PANEL_FLAGS(d);
    bits = ((flags ^ 1) & 1) << 29;
    if (!(flags & 2))
        bits |= 0x40000000;
    if (!(flags & 4))
        bits |= 0x10000000;
    if (!(flags & 0x10))
        bits |= 0x80000000;
    ((Body *)ACTOR_BODY(actor))->wall_kind |= bits;
    actor_body_shape(actor);
}
