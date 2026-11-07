/* region_point_in_polygon 0x1b9588: crossing-number test of (x, z) against a
 * polygon of `count` (x, z) pairs: a ray of length 100000 - z from the
 * point is intersected with each edge by Cramer's rule; an odd number of crossings
 * is inside. Returns 0 or 1. */
#include "maths.h"
#include "path.h"

int region_point_in_polygon(float *points, int count, float x, float z)
{
    int i = 0, crossings = 0;

    if (count > 0) {
        float far = 100000.0f - z;

        do {
            int next = i + 1;
            int j = next != count ? next : 0;
            float px = points[i * 2], pz = points[i * 2 + 1];
            float qx = points[j * 2], qz = points[j * 2 + 1];
            float dx = x - px, dz = z - pz;
            float ex = qx - px, ez = qz - pz;
            float denom = 0.0f - ex * far;
            float second = 0.0f - far * dx;

            i = next;
            if (denom != 0.0f) {
                float inv = 1.0f / denom;
                float u = (ex * dz - ez * dx) * inv;
                float v;

                if (0.0f <= u) {
                    v = second * inv;
                    if (u < 1.0f && 0.0f <= v && v < 1.0f)
                        crossings++;
                }
            }
        } while (i < count);
    }
    return crossings & 1;
}
