#include "shadow.h"
void shadow_im2d_vertex_set(ShadowBorderVertex *vertex, RwRGBA colour, float u, float v, float x, float y, float z)
{
    unsigned char *c = (unsigned char *)&colour;
    RwV3d position;
    unsigned char *d = vertex->colour;
    d[0] = c[2];
    d[1] = c[1];
    d[2] = c[0];
    d[3] = c[3];
    vertex->u = u;
    vertex->v = v;
    position.x = x; position.y = y; position.z = z;
    vertex->position = position;
}
