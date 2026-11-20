/* region_point_in_polygon 0x1b9588: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 62 words, original
 * 62; the points pointer and the crossing count swap registers (ours a3 and t0, the original t0 and a3); the
 * reciprocal is now kept in denom and the two products in num and second, which gives the original's float
 * registers (the declaration order, unsigned, % 2, a for loop and pointer reads don't change the swap);
 * 2026-11-20: was a forced match, its three register pins dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the numerator is a local computed before the zero test, i = next at the loop bottom keeps
 * points[i*2] indexed rather than a walking pointer, and three register pins for the crossing count, 1/denom and
 * second*inv.
 * crossing-number test of (x, z) against a
 * polygon of `count` (x, z) pairs: a ray of length 100000 - z from the
 * point is intersected with each edge by Cramer's rule; an odd number of crossings
 * is inside. Returns 0 or 1. */
#include "maths.h"
#include "path.h"

int region_point_in_polygon(float *points, int count, float x, float z)
{
    int i = 0;
    int crossings = 0;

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
                denom = 1.0f / denom;
                num *= denom;
                second *= denom;

                if (0.0f <= num && num < 1.0f && 0.0f <= second && second < 1.0f)
                    crossings++;
            }
            i = next;
        } while (i < count);
    }
    return crossings & 1;
}
