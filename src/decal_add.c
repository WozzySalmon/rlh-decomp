/* decal_add 0x1deb98: puts a decal (a square of `size`, from the 4x4 sheet cell `kind`) on the surface at
 * `position`, facing `normal`, in the next slot of the round-robin decal pool. Nothing before the particle texture
 * has loaded. Random axes in the surface plane orient it. */
#include "decal.h"
#include "fx.h"

static void put_vertex(DecalVertex *vertex, RwV3d *pos, unsigned char *colour, float u, float v)
{
    RwV3d p = *pos;

    vertex->pos = p;
    vertex->colour[0] = colour[2];
    vertex->colour[1] = colour[1];
    vertex->colour[2] = colour[0];
    vertex->colour[3] = colour[3];
    vertex->u = u;
    vertex->v = v;
}

void decal_add(RwV3d *position, int kind, RwV3d *normal, unsigned char *colour_a, unsigned char *colour_b, float size)
{
    Decal *decal;
    DecalVertex *vertices;
    RwV3d axis_u, axis_v, n, centre, a, b, c, d, v1, u1;
    float cell_u, cell_v;
    int col, row;

    if (*particle_texture == 0)
        return;
    decal = &decal_slots[decal_next];
    decal->texture = *particle_texture;
    decal->alpha = colour_a[3];
    col = kind % 4;
    row = kind / 4 % 4;
    n = *normal;
    random_cross_axes(normal, &axis_u, &axis_v);
    n.x = n.x * 0.01f;
    n.y = n.y * 0.01f;
    n.z = n.z * 0.01f;
    cell_u = (float)col;
    cell_v = (float)row;
    centre.x = position->x + n.x;
    centre.y = position->y + n.y;
    centre.z = position->z + n.z;
    v1.x = axis_v.x * size;
    v1.y = axis_v.y * size;
    v1.z = axis_v.z * size;
    u1.x = axis_u.x * size;
    u1.y = axis_u.y * size;
    u1.z = axis_u.z * size;
    a.x = (centre.x - v1.x) + u1.x;
    a.y = (centre.y - v1.y) + u1.y;
    a.z = (centre.z - v1.z) + u1.z;
    b.x = (centre.x - v1.x) - u1.x;
    b.y = (centre.y - v1.y) - u1.y;
    b.z = (centre.z - v1.z) - u1.z;
    c.x = (centre.x + v1.x) - u1.x;
    c.y = (centre.y + v1.y) - u1.y;
    c.z = (centre.z + v1.z) - u1.z;
    d.x = (centre.x + v1.x) + u1.x;
    d.y = (centre.y + v1.y) + u1.y;
    d.z = (centre.z + v1.z) + u1.z;
    cell_u = cell_u * 0.25f;
    cell_v = cell_v * 0.25f;
    vertices = decal_vertices[decal_next];
    decal->vertices = vertices;
    put_vertex(&vertices[0], &a, colour_a, cell_u, cell_v);
    put_vertex(&vertices[1], &d, colour_a, cell_u + 0.25f, cell_v);
    put_vertex(&vertices[2], &b, colour_a, cell_u, cell_v + 0.25f);
    put_vertex(&vertices[3], &d, colour_a, cell_u + 0.25f, cell_v);
    put_vertex(&vertices[4], &c, colour_a, cell_u + 0.25f, cell_v + 0.25f);
    put_vertex(&vertices[5], &b, colour_a, cell_u, cell_v + 0.25f);
    if (colour_b != 0) {
        decal->second_scale = 2.0f;
        decal->colour_a[0] = colour_a[0]; decal->colour_a[1] = colour_a[1];
        decal->colour_a[2] = colour_a[2]; decal->colour_a[3] = colour_a[3];
        decal->colour_b[0] = colour_b[0]; decal->colour_b[1] = colour_b[1];
        decal->colour_b[2] = colour_b[2]; decal->colour_b[3] = colour_b[3];
    }
    decal_next = (decal_next + 1) % 256;
}
