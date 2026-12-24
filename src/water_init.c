/* water_init 0x1e5260: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since its vectors go through
 * whole-vector inline helpers, and the header's parameter order was wrong).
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

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void vector_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void vector_scale(RwV3d *o, RwV3d *v, float s)
{
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}

/* reads all three before it writes any, as the original's does here */
static __inline__ void vector_subtract(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* where the actor is: its attachment's point, or its own position */
static __inline__ void actor_point(Actor *actor, RwV3d *o)
{
    RwV3d *p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
}

static __inline__ WaterGrid *water_grid_at(int index)
{
    return &water_grids[index];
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
    int uv_mode;
    int word_4;
    int texture;
    float uv_scale;
    int percent;
    int mode;
    int cylinder;
    int plane;
    int type;
    int slot;
    RwV3d *pos;
    WaterGrid *g;

    water_grids_init();
    uv_scale = w->uv_scale;
    plane = w->type ^ 0x61;   /* 0 for a cylinder */
    cylinder = plane == 0;
    if (plane == 0) {
        a.x = a.y = a.z = 0.0f;
        b.x = w->cylinder_radius;
        b.y = w->cylinder_height;
        mode = w->mode;
    } else {
        RwV3d result, sum, first;

        if (w->corner_node == -1) {
            actor_point(actor, &centre);
            debug_printf("No nodes specified for the water actor at %4.2f, %4.2f, %4.2f.\n", centre.x, centre.y, centre.z);
        }
        water_corner_points(w->corner_node, &p0, &p1, &p2);
        mode = w->mode;
        if (mode == 3) {
            vector_add(&sum, &p0, &p2);
            vector_scale(&result, &sum, 0.5f);
            vector_copy(&centre, &result);
        } else {
            vector_add(&first, &p0, &p1);
            vector_add(&sum, &first, &p2);
            vector_scale(&result, &sum, 1.0f / 3.0f);
            vector_copy(&centre, &result);
        }
        vector_copy(&actor->pos, &centre);
        actor->flags |= 0x2000000;
        vector_subtract(&c, &p0, &centre);
        vector_subtract(&result, &p1, &centre);
        vector_copy(&a, &result);
        vector_subtract(&result, &p2, &centre);
        vector_copy(&b, &result);
    }
    colour[2] = w->colour & 0xff;
    colour[1] = (w->colour & 0xff00) >> 8;
    colour[0] = (w->colour & 0xff0000) >> 16;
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
    slot = water_grid_create(cylinder, &a, &b, &c, w->columns, w->rows, w->amplitude_limit, w->coupling, w->damping,
                             w->velocity_gain, 1, &uv_mode, &word_4, &texture, colour, &uv_scale, actor);
    if (cylinder == 1)
        actor->field_110 = 2;
    else
        actor->field_110 = 1;
    type = w->type;
    if (type == 0x62)
        actor->flags |= 8;
    if (w->state == 2)
        water_grid_at(slot - 1)->level = 0.0f;
    else
        water_grid_at(slot - 1)->level = 1.0f;
    w->grid = slot;
    g = water_grid_at(slot - 1);
    g->step = 1.0f / (w->fade_seconds * 30.0f);
    if (type == 0x5f) {
        actor->class_flags &= ~0x40;
        if (g->shape != 2)
            actor->class_flags |= 0x800;
    }
    if (water_grid_at(slot - 1)->shape == 2)
        actor->class_flags |= 0x400;
}
