/* model_is_helper_atomic 0x1be590: byte for byte the original's (match_check.py: MATCH, 2026-11-12, i is 16 bits
 * (the original masks the index with andi 0xffff), the first vertex is transformed and the pointer stepped before
 * the loop with the rest stepped by the loop's own increment, and the null vertices test jumps to a label after
 * the return 1, which is where the original's return-0 block sits).
 * For an atomic with geometry, a first material that isn't pure green (0,255,0) and morph vertices, builds *out as the box of its vertices in world space and returns 1; otherwise 0.
 * i is 16 bits: the original masks the incremented index (andi s1,v1,0xffff). The first vertex is transformed before
 * the loop and the pointer is stepped once there, the rest by the loop's own increment (i++, vertices++), which is
 * what gives the original's `addiu s0,s0,12` in the loop-entry test's delay slot and the next vertex in the back
 * edge's. The null vertices test jumps past the loop's return 1 to a label, where the original's `daddu v0,zero,zero`
 * sits (+0xfc, after the `return 1` block); a plain `return 0;` there puts that block inline before the loop. */
#include "model.h"

int model_is_helper_atomic(void *atomic, RwBBox *out)
{
    void *geometry = ATOMIC_GEOMETRY(atomic);
    unsigned char **materials;
    unsigned char *material;
    int count;
    unsigned short i;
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
        goto none;
    RwV3dTransformPoints(&point, vertices, 1, matrix);
    RwBBoxInitialize(out, &point);
    vertices++;
    for (i = 1; i < count; i++, vertices++) {
        RwV3dTransformPoints(&point, vertices, 1, matrix);
        RwBBoxAddPoint(out, &point);
    }
    return 1;
none:
    return 0;
}
