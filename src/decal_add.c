/* decal_add 0x1deb98: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since each corner works out its
 * own edge, centre plus or minus the up axis, and the colour and the position of a vertex are macros of their own).
 * Puts a decal (a square of `size`, from the 4x4 sheet cell `kind`) on the surface at `position`, facing `normal`, in
 * the next slot of the round-robin decal pool. Nothing before the particle texture has loaded (bitmap_slots[1], fx.h's
 * particle_texture: the pointer itself is tested, then its first word taken; verified). Random axes in the surface
 * plane orient it; the square sits 0.01 along the normal. */
#include "decal.h"
#include "fx.h"
#include "bitmap.h"

OWN(0x4107a0, int decal_next);   /* decal.h's decal_next: this file's own, reached gp-relative (verified) */

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = v->x * k;
    o->y = v->y * k;
    o->z = v->z * k;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void v3_sub(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

/* The four corners of the square: centre minus and plus `up`, each minus and plus `side`. */
static __inline__ void quad_corners(RwV3d *a, RwV3d *b, RwV3d *c, RwV3d *d, RwV3d *centre, RwV3d *up, RwV3d *side)
{
    RwV3d low;
    RwV3d high;

    v3_sub(&low, centre, up);
    v3_sub(b, &low, side);
    v3_sub(&low, centre, up);
    v3_add(a, &low, side);
    v3_add(&high, centre, up);
    v3_sub(c, &high, side);
    v3_add(&high, centre, up);
    v3_add(d, &high, side);
}

/* A vertex's colour: bytes 2, 1, 0, 3 of the given one. */
#define PUT_COLOUR(vertex, rgba) do { \
    unsigned char *bytes = (vertex)->colour; \
    bytes[0] = (rgba)[2]; \
    bytes[1] = (rgba)[1]; \
    bytes[2] = (rgba)[0]; \
    bytes[3] = (rgba)[3]; \
} while (0)

/* Its position, through a temporary, as a 12-byte copy (verified: the ldl/ldr pair). */
#define PUT_POSITION(vertex, at) do { \
    RwV3d copy; \
    copy.x = (at)->x; \
    copy.y = (at)->y; \
    copy.z = (at)->z; \
    (vertex)->pos = copy; \
} while (0)

#define PUT_VERTEX(vertex, at, rgba, across, down) { \
    PUT_COLOUR(vertex, rgba); \
    (vertex)->u = across; \
    (vertex)->v = down; \
    PUT_POSITION(vertex, at); \
}

void decal_add(RwV3d *position, int kind, RwV3d *normal, unsigned char *colour_a, float size, unsigned char *colour_b)
{
    Decal *decal;
    DecalVertex *vertices;
    DecalVertex *v;
    RwV3d axis_u, axis_v, centre, n, b, a, d, c;   /* in this order on the original's stack (verified) */
    float cell_u, cell_v;
    int col, row;
    void **texture = (void **)bitmap_slots[1];   /* fx.h's particle_texture */

    if (!texture)
        return;
    decal = &decal_slots[decal_next];
    decal->texture = *texture;
    col = kind % 4;
    row = kind / 4 % 4;
    decal->alpha = colour_a[3];
    v3_copy(&n, normal);
    random_cross_axes(normal, &axis_u, &axis_v);
    cell_u = (float)col;
    cell_v = (float)row;
    v3_scale(&axis_u, &axis_u, size);
    v3_scale(&axis_v, &axis_v, size);
    v3_scale(&n, &n, 0.01f);
    v3_add(&centre, position, &n);
    quad_corners(&a, &b, &c, &d, &centre, &axis_v, &axis_u);
    cell_u *= 0.25f;
    cell_v *= 0.25f;
    vertices = decal_vertices[decal_next];
    decal->vertices = vertices;
    v = vertices;
    PUT_VERTEX(v, &a, colour_a, cell_u, cell_v);
    v++;
    PUT_VERTEX(v, &d, colour_a, cell_u + 0.25f, cell_v);
    v++;
    PUT_VERTEX(v, &b, colour_a, cell_u, cell_v + 0.25f);
    v++;
    PUT_VERTEX(v, &d, colour_a, cell_u + 0.25f, cell_v);
    v++;
    PUT_VERTEX(v, &c, colour_a, cell_u + 0.25f, cell_v + 0.25f);
    v++;
    PUT_VERTEX(v, &b, colour_a, cell_u, cell_v + 0.25f);
    if (colour_b) {
        decal->second_scale = 2.0f;
        *(RwRGBA *)decal->colour_a = *(RwRGBA *)colour_a;   /* 4-byte copies (verified: lwl/lwr) */
        *(RwRGBA *)decal->colour_b = *(RwRGBA *)colour_b;
    }
    decal_next = (decal_next + 1) % 256;
}
