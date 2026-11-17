/* iris_door_init 0x1b5170: byte for byte the original's (match_check.py: MATCH, 2026-11-17, record base and slot*528 moved before the float test, vertical pinned to a0, up.x reload laundered after both stores, shared right.y store with its load laundered before the negations).
 * Sets up an iris door actor (verified from the disassembly; names inferred): claims the first free
 * slot of the 32 iris deform records, unless the door is vertical (|up.x| above 0.1) snaps it to the floor (10 units below its position,
 * plus half its iris_height) and sets flag 0x2000000, stores the radius (half of iris_width), the slot in word 30, the opening 0, the
 * aperture ratio iris_height / iris_width and the rate (1/30 over iris_open_time) in the record, precomputes the blade directions, builds the mesh
 * (alpha 128 when word 28 is set, else 255; it prints a note first when the Bio door texture is not in the level), then finds the two world
 * sections either side of the door along its x axis (world_section_ahead and world_section_behind, when either is unset) and registers the portal unless the trigger
 * word 7 is 255 or the two sections are the same.
 *
 * Detail the match needs: the up vector's x load in the two arms is pinned to $f1, or every value in the join
 * shifts a register. The memory barrier after up.z and the launder of uxr keep the reload of up.x for the abs
 * after both stores. stride is pinned to $2 and laundered so the slot*528 product sits in v0 before the float
 * constant; adding the record base before the test then puts the record address in the branch's delay slot.
 * vertical is pinned to $4, where the original keeps the flag. py is a named height so p.y and pos->y store
 * from the same register, and the barrier after pos->y keeps the reload of p.z for pos->z. In the attached
 * arm, right.y is loaded and laundered with the other two components before any negation; off.y is stored
 * once after both arms, and the barrier there keeps the reload from the stack. */
#include "iris_door.h"
#include "bitmap.h"
#include "portal.h"
#include "path.h"
#include "attach.h"
#include "collision.h"

void iris_door_init(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    int *words = (int *)d;   /* the data block as words: word 28 (spawn_pos.x) and word 30 (spawn_pos.z) are reused here (verified use) */
    IrisDoorDeform *deform;
    register int stride asm("$2");
    IrisDoorDeform *free_slot;
    RwV3d up;
    RwV3d p;
    RwV3d q;
    RwV3d centre;
    RwV3d off;
    RwV3d *v;
    RwV3d *pos;
    int slot;
    register int vertical asm("$4");
    float floor_y;
    float uxr;
    float py;
    float ry;

    for (slot = 0; slot < 32; slot++) {
        free_slot = &iris_door_deforms[slot];
        if (!free_slot->in_use)
            break;
    }
    if (actor->attach) {
        RwMatrix *m = path_point_position(actor->attach);
        register float ux asm("$f1");

        ux = m->up.x;
        up.x = ux;
        v = &m->up;
    } else {
        register float ux asm("$f1");

        ux = actor->up.x;
        up.x = ux;
        v = &actor->up;
    }
    up.y = v->y;
    up.z = v->z;
    asm volatile("" ::: "memory");
    uxr = up.x;
    asm volatile("" : "=f"(uxr) : "0"(uxr));
    stride = slot * (int)sizeof(IrisDoorDeform);
    asm volatile("" : "=r"(stride) : "0"(stride));
    stride = (int)iris_door_deforms + stride;
    vertical = fpu_abs(uxr) > 0.1f;
    ((IrisDoorDeform *)stride)->contact_off = vertical;
    if (!vertical) {
        pos = &actor->pos;
        v = actor->attach ? actor_target_position(actor->attach) : pos;
        p.x = v->x;
        p.y = v->y;
        p.z = v->z;
        q.x = p.x;
        q.y = p.y;
        q.z = p.z;
        floor_y = collision_floor_height_below(&q, 0, 10.0f);
        py = floor_y + d->iris_height * 0.5f;
        actor->pos.x = p.x;
        actor->flags |= 0x2000000;
        pos->y = py;
        p.y = py;
        asm volatile("" ::: "memory");
        pos->z = p.z;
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
        v = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        centre.x = v->x;
        centre.y = v->y;
        centre.z = v->z;
        centre.y += actor->height * 0.5f;
        if (actor->attach) {
            RwMatrix *m = path_point_position(actor->attach);
            float rz = m->right.z;
            float rx = m->right.x;

            ry = m->right.y;
            asm volatile("" : "=f"(ry) : "0"(ry));
            off.z = -rz;
            off.x = -rx;
            ry = -ry;
        } else {
            RwV3d *r = &actor->right;

            off.x = -r->x;
            off.z = -r->z;
            ry = -r->y;
        }
        off.y = ry;
        asm volatile("" ::: "memory");
        p.x = off.x;
        p.y = off.y;
        p.z = off.z;
        q.x = centre.x + p.x;
        q.y = centre.y + p.y;
        q.z = centre.z + p.z;
        d->world_section_ahead = world_section_at_fn(&q, -1);
        q.x = centre.x - p.x;
        q.y = centre.y - p.y;
        q.z = centre.z - p.z;
        d->world_section_behind = world_section_at_fn(&q, -1);
    }
    if (words[7] != 255 && d->world_section_ahead != d->world_section_behind)
        door_register_portal(actor);
}
