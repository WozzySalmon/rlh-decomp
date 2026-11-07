/* model_is_helper_atomic 0x1be590: for an atomic with geometry, a first material that isn't pure green (0,255,0) and morph vertices, builds *out as the box of its vertices in world space and returns 1; otherwise 0. */
#include "model.h"

int model_is_helper_atomic(void *atomic, RwBBox *out)
{
    void *geometry = ATOMIC_GEOMETRY(atomic);
    unsigned char **materials;
    unsigned char *material;
    int count, i;
    RwV3d *vertices;
    void *matrix;
    RwV3d point;

    if (!geometry)
        return 0;
    materials = *(unsigned char ***)((char *)geometry + 0x20);
    material = *materials;
    if (material) {
        unsigned char *colour = material + 4;   /* RwRGBA: red, green, blue, alpha (verified offsets) */

        if (colour[0] == 0 && colour[1] == 255 && colour[2] == 0)
            return 0;
    }
    count = *(int *)((char *)geometry + 0x14);
    if (!count)
        return 0;
    vertices = *(RwV3d **)(*(char **)((char *)geometry + 0x68) + 0x14);
    matrix = RwFrameGetLTM(ATOMIC_FRAME(atomic));
    if (!vertices)
        return 0;
    RwV3dTransformPoints(&point, vertices, 1, matrix);
    RwBBoxInitialize(out, &point);
    for (i = 1; i < count; i++) {
        vertices++;
        RwV3dTransformPoints(&point, vertices, 1, matrix);
        RwBBoxAddPoint(out, &point);
    }
    return 1;
}
