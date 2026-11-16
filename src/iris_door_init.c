/* iris_door_init 0x1b5170: UNCHECKED (match_check.py: NO MATCH, 40 words differ, ours 241 words, original 241;
 * every instruction is the original's, but four blocks are ordered differently: the up-vector join (the original
 * stores up.y and up.z first and reloads up.x for the abs after them, ours computes the abs between them), the
 * floor-snap stores (the original reloads p.z for pos->z after the store through pos->y), the attach arm of the
 * right-vector copy (the original loads its z, x and y in that order, ours y, z and x) and the other arm (the
 * original builds the base of actor->right in $v0 and loads y and z off it, ours uses the actor's own offsets)).
 * Sets up an iris door actor (verified from the disassembly; names inferred): claims the first free
 * slot of the 32 iris deform records, unless the door is vertical (|up.x| above 0.1) snaps it to the floor (10 units below its position,
 * plus half its iris_height) and sets flag 0x2000000, stores the radius (half of iris_width), the slot in word 30, the opening 0, the
 * aperture ratio iris_height / iris_width and the rate (1/30 over iris_open_time) in the record, precomputes the blade directions, builds the mesh
 * (alpha 128 when word 28 is set, else 255; it prints a note first when the Bio door texture is not in the level), then finds the two world
 * sections either side of the door along its x axis (world_section_ahead and world_section_behind, when either is unset) and registers the portal unless the trigger
 * word 7 is 255 or the two sections are the same.
 *
 * Detail the match needs (verified by match_check): the up vector's x load in the two arms is pinned to $f1. With the
 * free choice this compiler puts it in $f0 and the register of every value in the join block after it shifts; the pin
 * writes no instruction (card_startup_check needs the same for $3). The right vector is copied to a second local (p)
 * before it is added and subtracted, and the record's opening is stored after its aperture ratio, as the original has
 * those. The up vector's y copy sits before the abs and its z copy after it: of the orders tried that is the only one
 * that gives the original's join schedule (the abs reading the reloaded up.x between the two stores). */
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
    vertical = fpu_abs(up.x) > 0.1f;
    up.z = v->z;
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
        p.y = floor_y + d->iris_height * 0.5f;
        actor->flags |= 0x2000000;
        actor->pos.x = p.x;
        pos->y = p.y;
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

            float rz = -m->right.z;

            float rx = -m->right.x;

            float ry = -m->right.y;

            off.z = rz;
            off.x = rx;
            off.y = ry;
        } else {
            off.x = -actor->right.x;
            off.z = -actor->right.z;
            off.y = -actor->right.y;
        }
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
