/* collision_clip_polygon_band 0x1a98d8: Sutherland-Hodgman clip of a closed polygon (16-byte vertices; height is
 * the second float) to the band low <= y <= high. Each edge, from the previous vertex to this one, adds the points
 * where it crosses the planes it passes and then this vertex when it is inside. Writes the points to `out` (x, y,
 * z only), the count to *out_count (kept up to date) and returns it (verified). */
#include "collision.h"

/* 0 below the band, 1 inside, 2 above */
static int band_side(float y, float low, float high)
{
    if (y < low)
        return 0;
    if (high < y)
        return 2;
    return 1;
}

/* the point where the edge prev + t*e reaches the height `plane` */
static void cross(float *out, float *prev, float *e, float plane)
{
    float t = (plane - prev[1]) / e[1];

    out[0] = t * e[0] + prev[0];
    out[1] = t * e[1] + prev[1];
    out[2] = t * e[2] + prev[2];
}

int collision_clip_polygon_band(float (*vertices)[4], int count, float (*out)[4], int *out_count, float low, float high)
{
    float *prev;
    int prev_side, n, i;

    prev = vertices[count - 1];
    prev_side = band_side(prev[1], low, high);
    *out_count = 0;
    n = 0;
    for (i = 0; i < count; i++) {
        float *cur = vertices[i];
        float e[3];
        int side;

        e[0] = cur[0] - prev[0];
        e[1] = cur[1] - prev[1];
        e[2] = cur[2] - prev[2];
        side = band_side(cur[1], low, high);
        if (side == 0) {
            if (prev_side == 1) {
                cross(out[n], prev, e, low);
                *out_count = ++n;
            } else if (prev_side == 2) {
                cross(out[n], prev, e, high);
                *out_count = ++n;
                cross(out[n], prev, e, low);
                *out_count = ++n;
            }
        } else if (side == 2) {
            if (prev_side == 0) {
                cross(out[n], prev, e, low);
                *out_count = ++n;
                cross(out[n], prev, e, high);
                *out_count = ++n;
            } else if (prev_side == 1) {
                cross(out[n], prev, e, high);
                *out_count = ++n;
            }
        } else {
            if (prev_side == 0) {
                cross(out[n], prev, e, low);
                *out_count = ++n;
            } else if (prev_side == 2) {
                cross(out[n], prev, e, high);
                *out_count = ++n;
            }
            out[n][0] = cur[0];
            out[n][1] = cur[1];
            out[n][2] = cur[2];
            *out_count = ++n;
        }
        prev_side = side;
        prev = cur;
    }
    return n;
}
