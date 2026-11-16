/* shadow_im2d_vertex_set 0x1544d0: writes a border vertex: the colour word's bytes 2, 1, 0, 3 as its colour, u and
 * v, and the position. */
#include "shadow.h"

void shadow_im2d_vertex_set(ShadowBorderVertex *vertex, unsigned int colour, float u, float v, float x, float y, float z)
{
    unsigned char *c = (unsigned char *)&colour;
    RwV3d position;

    vertex->colour[0] = c[2];
    vertex->colour[1] = c[1];
    vertex->colour[2] = c[0];
    vertex->colour[3] = c[3];
    vertex->u = u;
    vertex->v = v;
    position.x = x;
    position.y = y;
    position.z = z;
    vertex->position = position;
}
