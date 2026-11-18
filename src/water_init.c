/* water_init 0x1e5260: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the b corner's copy
 * is its own inline helper with the volatile x store before the scratch stores, and the else level arm keeps the
 * element stride in a local with an empty asm after it, which issues the index product and the address's low half
 * before the array's high half and the float one).
 * Starts a water actor (kind 0x18) by building its ripple grid (verified: disassembly; names inferred). A type
 * 0x61 water is a cylinder: corner a is the origin, b holds its cylinder_radius and cylinder_height. Any other
 * type is a plane through the three corner nodes (corner_node; -1 prints "No nodes specified"): the actor moves to
 * the centre of the corners (the middle of the first and third for mode 3, else the mean of all three), flags |=
 * 0x2000000, and a, b, c become the second, third and first corners relative to it. Then it builds the vertex
 * colour from the colour word's RGB and the opacity percent (clamped to 0..100 and stored back), picks the texture
 * from the mode, calls water_grid_create with the grid's amplitude_limit, coupling, damping, velocity_gain, columns
 * and rows, stores the slot in grid, sets the grid's level (0 when the water is already down, else 1) and step
 * (1 / (fade_seconds * 30)), and sets the actor's class bits. */
#include "water.h"
#include "path.h"

static __inline__ void corner_from_centre(RwV3d *out, RwV3d *corner, RwV3d *centre, RwV3d *scratch)
{
    scratch->x = corner->x - centre->x;
    scratch->y = corner->y - centre->y;
    scratch->z = corner->z - centre->z;
    /* nudge: the volatile x store gives the original's corner store order; the tied asm on the z store gives that
     * store a dependent without code, so the corner reload lands after the flags store */
    *(volatile float *)&out->x = scratch->x;
    out->y = scratch->y;
    out->z = scratch->z;
    asm("" : "=m"(out->z) : "0"(out->z));
}

/* The b corner's copy issues the volatile x store before the scratch stores, as the original does for that copy. */
static __inline__ void corner_from_centre_b(RwV3d *out, RwV3d *corner, RwV3d *centre, RwV3d *scratch)
{
    *(volatile float *)&out->x = corner->x - centre->x;
    scratch->x = corner->x - centre->x;
    scratch->y = corner->y - centre->y;
    scratch->z = corner->z - centre->z;
    out->y = scratch->y;
    out->z = scratch->z;
    asm("" : "=m"(out->z) : "0"(out->z));
}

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
    int diff;
    int type;
    int slot;
    register int t2 asm("$8");  /* nudge: the second w->type read is the original's t0 */
    RwV3d *pos;
    int gi;
    int mask;
    WaterGrid *g;

    water_grids_init();
    uv_scale = w->uv_scale;
    type = w->type;
    diff = type ^ 0x61;
    cylinder = diff == 0;
    if (diff == 0) {
        a.x = a.y = a.z = 0.0f;
        b.x = w->cylinder_radius;
        b.y = w->cylinder_height;
        mode = w->mode;
    } else {
        RwV3d *ap = &actor->pos;

        if (w->corner_node == -1) {
            pos = actor->attach ? actor_target_position(actor->attach) : ap;
            centre.x = pos->x;
            centre.y = pos->y;
            centre.z = pos->z;
            debug_printf("No nodes specified for the water actor at %4.2f, %4.2f, %4.2f.\n", centre.x, centre.y, centre.z);
        } else {
            /* nudge: an else with no code makes the arm end with a jump, whose delay slot takes the corner-node load */
            asm("");
        }
        water_corner_points(w->corner_node, &p0, &p1, &p2);
        mode = w->mode;
        if (mode == 3) {
            sum.x = p0.x + p2.x;
            sum.y = p0.y + p2.y;
            sum.z = p0.z + p2.z;
            origin.x = sum.x * 0.5f;
            origin.y = sum.y * 0.5f;
            origin.z = sum.z * 0.5f;
            centre.x = origin.x;
            centre.y = origin.y;
            centre.z = origin.z;
        } else {
            tmp.x = p0.x + p1.x;
            tmp.y = p0.y + p1.y;
            tmp.z = p0.z + p1.z;
            sum.x = tmp.x + p2.x;
            sum.y = tmp.y + p2.y;
            sum.z = tmp.z + p2.z;
            origin.x = sum.x * (1.0f / 3.0f);
            origin.y = sum.y * (1.0f / 3.0f);
            origin.z = sum.z * (1.0f / 3.0f);
            centre.x = origin.x;
            centre.y = origin.y;
            centre.z = origin.z;
        }
        /* nudge: the flag bit is left in a register before the fence, so its lui (the block's second word in the
         * original) is scheduled first; a constant written at the |= is held behind the fence's barrier */
        asm("" : "=r"(mask) : "0"(0x2000000), "f"(centre.x), "f"(centre.y));
        /* nudge: hold the base address until the centre loads */
        asm volatile("" : : "f"(centre.x), "r"(&a), "f"(centre.y));
        actor->pos.x = centre.x;
        ap->y = centre.y;
        asm volatile("" ::: "memory");
        actor->flags |= mask;
        ap->z = centre.z;
        /* nudge: the memory clobber makes GCC reload the corners and the centre from the frame, as the original does */
        asm volatile("" ::: "memory");
        c.x = p0.x - centre.x;
        c.y = p0.y - centre.y;
        c.z = p0.z - centre.z;
        corner_from_centre(&a, &p1, &centre, &origin);
        corner_from_centre_b(&b, &p2, &centre, &origin);
    }
    /* The word is read through a volatile pointer so GCC keeps the original's lw + srl for the red byte (a plain
     * read whose only use is a byte store is narrowed to a 16-bit lhu), and the three bytes go to the array in the
     * original's order: the blue byte, the green byte, then the red one from the shift. */
    {
        int cw = *(volatile int *)&w->colour;

        colour[2] = *(unsigned char *)&w->colour;
        colour[1] = *((unsigned char *)&w->colour + 1);
        colour[0] = (unsigned int)cw >> 16;
    }
    percent = w->opacity;
    if (percent < 0) {
        w->opacity = 0;
        percent = 0;
    } else if (percent > 100) {
        w->opacity = 100;
        percent = 100;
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
    if (w->layer_mode == 0)
        word_4 = 2;
    else if (w->layer_mode == 1)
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
        w->rows = 2;
        w->columns = 2;
    }
    { register int cols asm("$8") = w->columns;
      register int rows asm("$9") = w->rows;
      slot = water_grid_create(w->amplitude_limit, w->coupling, w->damping, w->velocity_gain,
                             cylinder, &a, &b, &c, cols, rows, 1,
                             &uv_mode, &word_4, &texture, colour, &uv_scale, actor); }
    if (cylinder == 1)
        actor->field_110 = 2;
    else
        actor->field_110 = 1;
    t2 = w->type;
    if (t2 == 0x62)
        actor->flags |= 8;
    gi = slot - 1;
    if (w->state == 2) {
        /* nudge: the index product is issued before the array's high half */
        asm volatile("" : : "r"(gi), "r"(gi * (int)sizeof(WaterGrid)));
        ((WaterGrid *)((char *)water_grids + gi * sizeof(WaterGrid)))->level = 0.0f;
    } else {
        int strd = (int)sizeof(WaterGrid);
        /* nudge: the stride is in a register before the empty asm takes a cycle */
        asm volatile("" : : "r"(gi), "r"(strd));
        ((WaterGrid *)((char *)water_grids + gi * strd))->level = 1.0f;
    }
    w->grid = slot;
    g = &water_grids[gi];
    g->step = 1.0f / (w->fade_seconds * 30.0f);
    if (t2 == 0x5f) {
        actor->class_flags &= ~0x40;
        if (g->shape != 2)
            actor->class_flags |= 0x800;
    }
    if (((WaterGrid *)((char *)water_grids + gi * sizeof(WaterGrid)))->shape == 2)
        actor->class_flags |= 0x400;
}
