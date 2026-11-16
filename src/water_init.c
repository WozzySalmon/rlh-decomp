/* water_init 0x1e5260: UNCHECKED (match_check.py: NO MATCH, 284 words differ, ours 329 words, original 350; the
 * first 60 words match but for the type test, whose branch the original takes on the `xori` result (`bne v0`) and
 * ours on the materialised flag (`beq s6`); after the corner-points call ours keeps the corners and the centre in
 * registers where the original reloads them from the stack and copies them through a second scratch vector, so the
 * corner block is about 21 words short, and the colour's second byte comes from a shift where the original loads
 * the byte).
 * Starts a water actor (kind 0x18) by building its ripple grid (verified: disassembly; names inferred). A type 0x61 water is a cylinder: corner a is the origin, b holds the radius (word 6) and height (word 5). Any other type is a plane through the three corner nodes (word 19; -1 prints "No nodes specified"): the actor moves to the centre of the corners (the middle of the first and third for mode 3, else the mean of all three), flags |= 0x2000000, and a, b, c become the second, third and first corners relative to it. Then it builds the vertex colour from word 13's RGB and word 14's alpha percent (clamped to 0..100 and stored back), picks the texture from the mode, calls water_grid_create, stores the slot in word 32, sets the grid's level (0 when the water is already down, else 1) and step (1 / (word 20 * 30)), and sets the actor's class bits. */
#include "water.h"
#include "path.h"

#define WATER_WORD_INT(w, n) (*(int *)((char *)(w) + (n) * 4))
#define WATER_WORD_FLOAT(w, n) (*(float *)((char *)(w) + (n) * 4))

void water_init(Actor *actor)
{
    WaterData *w = WATER_DATA(actor);
    RwV3d a;
    RwV3d b;
    RwV3d c;
    unsigned char colour[4];
    RwV3d p0;
    RwV3d p1;
    RwV3d p2;
    RwV3d centre;
    RwV3d origin;
    RwV3d sum;
    RwV3d tmp;
    int uv_mode;
    int word_4;
    int texture;
    float uv_scale;
    int percent;
    int mode;
    int cylinder;
    int type;
    int slot;
    RwV3d *pos;

    water_grids_init();
    uv_scale = WATER_WORD_FLOAT(w, 17);
    type = w->type;
    cylinder = type == 0x61;
    if (cylinder) {
        a.x = a.y = a.z = 0.0f;
        b.x = WATER_WORD_FLOAT(w, 6);
        b.y = WATER_WORD_FLOAT(w, 5);
        mode = w->mode;
    } else {
        RwV3d *ap = &actor->pos;

        if (WATER_WORD_INT(w, 19) == -1) {
            pos = actor->attach ? actor_target_position(actor->attach) : ap;
            centre.x = pos->x;
            centre.y = pos->y;
            centre.z = pos->z;
            debug_printf("No nodes specified for the water actor at %4.2f, %4.2f, %4.2f.\n", centre.x, centre.y, centre.z);
        }
        water_corner_points(WATER_WORD_INT(w, 19), &p0, &p1, &p2);
        mode = w->mode;
        if (mode == 3) {
            sum.x = p0.x + p2.x;
            sum.y = p0.y + p2.y;
            sum.z = p0.z + p2.z;
            centre.x = sum.x * 0.5f;
            centre.y = sum.y * 0.5f;
            centre.z = sum.z * 0.5f;
            origin.x = centre.x;
            origin.y = centre.y;
            origin.z = centre.z;
        } else {
            tmp.x = p0.x + p1.x;
            tmp.y = p0.y + p1.y;
            tmp.z = p0.z + p1.z;
            sum.x = tmp.x + p2.x;
            sum.y = tmp.y + p2.y;
            sum.z = tmp.z + p2.z;
            centre.x = sum.x * (1.0f / 3.0f);
            centre.y = sum.y * (1.0f / 3.0f);
            centre.z = sum.z * (1.0f / 3.0f);
            origin.x = centre.x;
            origin.y = centre.y;
            origin.z = centre.z;
        }
        actor->pos.x = centre.x;
        ap->y = centre.y;
        ap->z = centre.z;
        actor->flags |= 0x2000000;
        c.x = p0.x - centre.x;
        c.y = p0.y - centre.y;
        c.z = p0.z - centre.z;
        origin.x = p1.x - centre.x;
        origin.y = p1.y - centre.y;
        origin.z = p1.z - centre.z;
        a.x = origin.x;
        a.y = origin.y;
        a.z = origin.z;
        origin.x = p2.x - centre.x;
        origin.y = p2.y - centre.y;
        origin.z = p2.z - centre.z;
        b.x = origin.x;
        b.y = origin.y;
        b.z = origin.z;
    }
    colour[2] = WATER_WORD_INT(w, 13);
    colour[1] = WATER_WORD_INT(w, 13) >> 8;
    colour[0] = (unsigned int)WATER_WORD_INT(w, 13) >> 16;
    percent = WATER_WORD_INT(w, 14);
    if (percent < 0) {
        WATER_WORD_INT(w, 14) = 0;
        percent = 0;
    } else if (percent > 100) {
        percent = 100;
        WATER_WORD_INT(w, 14) = 100;
    }
    colour[3] = (int)((float)percent * 255.0f / 100.0f);
    if (mode == 1)
        texture = 0x20;
    else if (mode == 2)
        texture = 0x21;
    else if (mode == 3)
        texture = 0x22;
    else if (mode == 4)
        texture = 0x23;
    else if (mode == 0)
        texture = -1;
    else
        texture = 0x21;
    if (WATER_WORD_INT(w, 16) == 0)
        word_4 = 2;
    else if (WATER_WORD_INT(w, 16) == 1)
        word_4 = 0;
    else
        word_4 = 3;
    if (w->type == 0x5f)
        uv_mode = 2;
    else if (w->type == 0x62)
        uv_mode = 0;
    else
        uv_mode = 1;
    if (w->type == 0x62) {
        WATER_WORD_INT(w, 7) = 2;
        WATER_WORD_INT(w, 8) = 2;
    }
    slot = water_grid_create(WATER_WORD_FLOAT(w, 9), WATER_WORD_FLOAT(w, 10), WATER_WORD_FLOAT(w, 11), WATER_WORD_FLOAT(w, 12),
                             cylinder, &a, &b, &c, WATER_WORD_INT(w, 7), WATER_WORD_INT(w, 8), 1,
                             &uv_mode, &word_4, &texture, colour, &uv_scale, actor);
    mode = 1;
    if (cylinder == 1)
        mode = 2;
    actor->field_110 = mode;
    if (w->type == 0x62)
        actor->flags |= 8;
    if (w->state == 2)
        water_grids[slot - 1].level = 0.0f;
    else
        water_grids[slot - 1].level = 1.0f;
    w->grid = slot;
    water_grids[slot - 1].step = 1.0f / (WATER_WORD_FLOAT(w, 20) * 30.0f);
    if (w->type == 0x5f) {
        actor->class_flags &= ~0x40;
        if (water_grids[slot - 1].shape != 2)
            actor->class_flags |= 0x800;
    }
    if (water_grids[slot - 1].shape == 2)
        actor->class_flags |= 0x400;
}
