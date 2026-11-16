/* region_point_in_polygon 0x1b9588: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the numerator
 * is a local computed before the zero test, i = next at the loop bottom keeps points[i*2] indexed rather than a
 * walking pointer, and three register pins for the crossing count, 1/denom and second*inv).
 * crossing-number test of (x, z) against a
 * polygon of `count` (x, z) pairs: a ray of length 100000 - z from the
 * point is intersected with each edge by Cramer's rule; an odd number of crossings
 * is inside. Returns 0 or 1. */
#include "maths.h"
#include "path.h"

int region_point_in_polygon(float *points, int count, float x, float z)
{
    int i = 0;
    register int crossings asm("$7") = 0;   /* nudge: the original keeps the crossing count in a3 */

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
            float num = ex * dz - ez * dx;

            if (denom != 0.0f) {
                register float inv asm("$f2") = 1.0f / denom;   /* nudge: the original divides into denom's own register */
                float u = num * inv;
                register float v asm("$f3") = second * inv;   /* nudge: the original multiplies into second's own register */

                if (0.0f <= u && u < 1.0f && 0.0f <= v && v < 1.0f)
                    crossings++;
            }
            i = next;
        } while (i < count);
    }
    return crossings & 1;
}
