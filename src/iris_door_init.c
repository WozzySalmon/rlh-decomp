/* iris_door_init 0x1b5170: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 241 words, original 241; in
 * the floor-snap block +0x158..+0x180, GCC hoists the load and store of p.z ahead of p.y's add and stores and adds
 * d->iris_height * 0.5f into $f1 instead of $f0).
 * Sets up an iris door actor (verified from the disassembly; names inferred): claims the first free slot of
 * the 32 iris deform records, unless the door is vertical (|up.x| above 0.1) snaps it to the floor (10 units
 * below its position, plus half its iris_height) and sets flag 0x2000000, stores the radius (half of
 * iris_width), the slot in word 30, the opening 0, the aperture ratio iris_height / iris_width and the rate
 * (1/30 over iris_open_time) in the record, precomputes the blade directions, builds the mesh (alpha 128 when
 * word 28 is set, else 255; it prints a note first when the Bio door texture is not in the level), then finds
 * the two world sections either side of the door along its x axis (world_section_ahead and
 * world_section_behind, when either is unset) and registers the portal unless the trigger word 7 is 255 or the
 * two sections are the same. */
#include "iris_door.h"
#include "bitmap.h"
#include "portal.h"
#include "path.h"
#include "attach.h"
#include "collision.h"

static __inline__ void v3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void v3_neg(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void v3_add(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void v3_sub(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

void iris_door_init(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    /* data block as words: word 28 (spawn_pos.x) and word 30 (spawn_pos.z) are reused here (verified use) */
    int *words = (int *)d;
    IrisDoorDeform *deform;
    IrisDoorDeform *free_slot;
    RwV3d up;
    RwV3d p;
    RwV3d q;
    RwV3d centre;
    RwV3d off;
    int slot;

    for (slot = 0; slot < 32; slot++) {
        free_slot = &iris_door_deforms[slot];
        if (!free_slot->in_use)
            break;
    }
    if (actor->attach)
        v3_copy(&up, &((RwMatrix *)path_point_position(actor->attach))->up);
    else
        v3_copy(&up, &actor->up);
    if (!((iris_door_deforms + slot)->contact_off = __builtin_fabsf(up.x) > 0.1f)) {
        RwV3d *pos = &actor->pos;
        RwV3d *v = actor->attach ? actor_target_position(actor->attach) : pos;

        p.x = v->x;
        p.y = v->y;
        p.z = v->z;
        q.x = p.x;
        q.y = p.y;
        q.z = p.z;
        /* nudge: putting d->iris_height * 0.5f first matches its $f1/$f2 register choice. */
        p.y = d->iris_height * 0.5f + collision_floor_height_below(&q, 0, 10.0f);
        actor->flags |= 0x2000000;
        v3_copy(&actor->pos, &p);
    }
    deform = &iris_door_deforms[slot];
    deform->radius = d->iris_width * 0.5f;
    words[30] = slot;
    deform->in_use = 1;
    deform->ellipse_ratio = d->iris_height / d->iris_width;
    deform->opening = 0.0f;
    deform->rate = 0.033333335f / d->iris_open_time;
    deform->opening_drawn = -1.0f;
    iris_door_blade_dirs(deform);
    if (!bitmap_slots[54])
        debug_printf("Bio door texture, filename p_d_bio1.bmp, handle TEXTURE_BIO_DOOR not included in level.");
    iris_door_build_mesh(actor, deform, words[28] ? 128 : 255);
    if (d->world_section_ahead == -1 || d->world_section_behind == -1) {
        RwV3d *v = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

        centre.x = v->x;
        centre.y = v->y;
        centre.z = v->z;
        centre.y += actor->height * 0.5f;
        if (actor->attach)
            v3_neg(&off, &((RwMatrix *)path_point_position(actor->attach))->right);
        else
            v3_neg(&off, &actor->right);
        v3_copy(&p, &off);
        v3_add(&q, &centre, &p);
        d->world_section_ahead = world_section_at_fn(&q, -1);
        v3_sub(&q, &centre, &p);
        d->world_section_behind = world_section_at_fn(&q, -1);
    }
    if (words[7] != 255 && d->world_section_ahead != d->world_section_behind)
        door_register_portal(actor);
}
