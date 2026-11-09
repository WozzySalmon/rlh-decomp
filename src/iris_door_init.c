/* iris_door_init 0x1b5170: UNCHECKED (match_check.py: NO MATCH, 99 words differ, ours 238 words, original 241; the logic and the stack layout are the original's but the up-vector and right-vector copies are scheduled differently (the original loads the three components before storing any) and the floor-snap stores come out in another order, which shifts the rest). Sets up an iris door actor (verified from the disassembly; names inferred): claims the first free
 * slot of the 32 iris deform records, unless the door is vertical (|up.x| above 0.1) snaps it to the floor (10 units below its position,
 * plus half its word 25) and sets flag 0x2000000, stores the radius (half of word 26), the slot in word 30, the opening 0, the
 * aperture ratio word25 / word26 and the rate (1/30 over word 27) in the record, precomputes the blade directions, builds the mesh
 * (alpha 128 when word 28 is set, else 255; it prints a note first when the Bio door texture is not in the level), then finds the two world
 * sections either side of the door along its x axis (words 1 and 14, when either is unset) and registers the portal unless the trigger
 * word 7 is 255 or the two sections are the same. */
#include "iris_door.h"
#include "bitmap.h"
#include "portal.h"
#include "path.h"
#include "attach.h"
#include "collision.h"

void iris_door_init(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    int *words = (int *)d;   /* the data block as words (the DoorData fields past +0x50 are open) */
    IrisDoorDeform *deform;
    IrisDoorDeform *free_slot;
    RwV3d up;
    RwV3d p;
    RwV3d q;
    RwV3d centre;
    RwV3d off;
    RwV3d *v;
    RwV3d *pos;
    int slot;
    int vertical;
    float floor_y;

    for (slot = 0; slot < 32; slot++) {
        free_slot = &iris_door_deforms[slot];
        if (!*(int *)free_slot->unknown_200)
            break;
    }
    if (actor->attach) {
        RwMatrix *m = path_point_position(actor->attach);

        up.x = m->up.x;
        v = &m->up;
    } else {
        up.x = actor->up.x;
        v = &actor->up;
    }
    up.y = v->y;
    up.z = v->z;
    vertical = fpu_abs(up.x) > 0.1f;
    iris_door_deforms[slot].contact_off = vertical;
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
        p.y = floor_y + *(float *)&words[25] * 0.5f;
        actor->flags |= 0x2000000;
        actor->pos.x = p.x;
        pos->y = p.y;
        pos->z = p.z;
    }
    deform = &iris_door_deforms[slot];
    deform->radius = *(float *)&words[26] * 0.5f;
    words[30] = slot;
    *(int *)deform->unknown_200 = 1;
    deform->opening = 0.0f;
    *(float *)deform->unknown_04 = *(float *)&words[25] / *(float *)&words[26];
    deform->rate = 0.033333335f / *(float *)&words[27];
    deform->opening_drawn = -1.0f;
    iris_door_blade_dirs(deform);
    if (!bitmap_slots[54])
        debug_printf("Bio door texture, filename p_d_bio1.bmp, handle TEXTURE_BIO_DOOR not included in level.");
    iris_door_build_mesh(actor, deform, words[28] ? 128 : 255);
    if (words[1] == -1 || words[14] == -1) {
        v = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        centre.x = v->x;
        centre.y = v->y;
        centre.z = v->z;
        centre.y += actor->height * 0.5f;
        if (actor->attach) {
            RwMatrix *m = path_point_position(actor->attach);
            float rz = -m->right.z, rx = -m->right.x, ry = -m->right.y;

            off.z = rz;
            off.x = rx;
            off.y = ry;
        } else {
            float rx = -actor->right.x, rz = -actor->right.z, ry = -actor->right.y;

            off.x = rx;
            off.z = rz;
            off.y = ry;
        }
        q.x = centre.x + off.x;
        q.y = centre.y + off.y;
        q.z = centre.z + off.z;
        words[1] = world_section_at_fn(&q, -1);
        q.x = centre.x - off.x;
        q.y = centre.y - off.y;
        q.z = centre.z - off.z;
        words[14] = world_section_at_fn(&q, -1);
    }
    if (words[7] != 255 && words[1] != words[14])
        door_register_portal(actor);
}
