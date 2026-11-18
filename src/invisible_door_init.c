/* invisible_door_init 0x12d9c0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the field_110
 * store is written as a pointer store (the original's alias set: as an int store it heads the body stores' chain
 * and is scheduled above the centre stores) and the centre stores are written 0, 0.1, 0).
 * Invisible door init (verified: disassembly; roles inferred). Sets the output trigger (data +0x1c) to whether
 * the door starts open (state 2), sizes the panel, and gives the actor a collision body of its own box: a size of
 * x = data +0x2c by height = data +0x30, a centre at the origin in x and z (0.1 in y), the body's callbacks
 * (init: body_place_from_actor; bounds: collision_prop_bounds for kind 0x15, else collision_cylinder_bounds), and
 * the wall flag bits chosen by the option word at data +0x28 (bit 0 clear, bit 1, 2 and 0x10 set turn bits off).
 * Starting open it also clears the actor's class flags and the body's pre callback. */
#include "collision.h"
#include "actor_kind.h"
#include "gameplay.h"
#include "door.h"
#include "actor_create.h"

void invisible_door_init(Actor *actor)
{
    InvisibleDoorData *d = INVISIBLE_DOOR_DATA(actor);
    Body *body;
    float *size, *centre;
    register ActorKindRecord *record __asm__("$4");   /* a0: the kind record, and the kind after it, in the original's registers (verified) */
    float px, pz;
    int kind;
    register int field40 __asm__("$5");   /* a1: the record's field_40, in the original's register (verified) */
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
    centre = &actor->box_centre_x;   /* box_centre_x, field_124, box_centre_z */
    centre[0] = 0.0f;
    centre[1] = 0.1f;
    centre[2] = 0.0f;
    kind = actor->kind;
    record = actor->kind_record;
    field40 = record->field_40;
    /* A pointer store, as the original's schedule shows: written as an int store it shares the alias set of the
     * body's int stores (through a base register the compiler can't show is different), which gives it the store
     * chain's priority and hoists it above the centre stores; with the pointer type's own alias set it stays after
     * them, and the two 0.0 centre stores keep their written order (batch 161: 3 words to 0). */
    *(void **)&actor->field_110 = (void *)field40;
    body->init_cb = body_place_from_actor;
    body->actor = actor;
    body->post_cb = 0;
    body->in_contact_list = 0;
    body->sweep_flag = 0;
    if (kind == KIND_PROP)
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
