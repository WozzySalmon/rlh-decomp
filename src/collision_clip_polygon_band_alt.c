/* collision_clip_polygon_band_alt 0x1a9cd0: clips the closed polygon (16-byte vertices, height at +4) to low <= y
 * <= high edge by edge as collision_clip_polygon_band does, but flattens each clipped point to y = 0 and keeps
 * only the two extreme points along the first segment found: *a and *b. Returns 0 (no point), 1 (one point, in *a,
 * or all within 1e-5 squared) or 2 (a segment a-b) (verified from the disassembly; the empty loop at the start
 * does nothing). */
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

int collision_clip_polygon_band_alt(float *vertices_in, int count, float low, float high, float *a, float *b)
{
    float (*vertices)[4] = (float (*)[4])vertices_in;
    float out[4][4];
    float *prev;
    float d[3];
    int state = 0;      /* the result: how many points a and b hold */
    int prev_side, i, n;

    prev = vertices[count - 1];
    prev_side = band_side(prev[1], low, high);
    for (i = 0; i < count; i++) {
        float *cur = vertices[i];
        float e[3];
        int side;

        e[0] = cur[0] - prev[0];
        e[1] = cur[1] - prev[1];
        e[2] = cur[2] - prev[2];
        n = 0;
        side = band_side(cur[1], low, high);
        if (side == 0) {
            if (prev_side == 1) {
                cross(out[n++], prev, e, low);
            } else if (prev_side == 2) {
                cross(out[n++], prev, e, high);
                cross(out[n++], prev, e, low);
            }
        } else if (side == 2) {
            if (prev_side == 0) {
                cross(out[n++], prev, e, low);
                cross(out[n++], prev, e, high);
            } else if (prev_side == 1) {
                cross(out[n++], prev, e, high);
            }
        } else {
            if (prev_side == 0)
                cross(out[n++], prev, e, low);
            else if (prev_side == 2)
                cross(out[n++], prev, e, high);
            out[n][0] = cur[0];
            out[n][1] = cur[1];
            out[n][2] = cur[2];
            n++;
        }
        while (n > 0) {
            float *p;

            n--;
            p = out[n];
            p[1] = 0.0f;
            if (state == 0) {
                a[0] = p[0]; a[1] = p[1]; a[2] = p[2];
                state = 1;
            } else if (state == 1) {
                float lenq;

                b[0] = p[0]; b[1] = p[1]; b[2] = p[2];
                d[0] = p[0] - a[0];
                d[1] = p[1] - a[1];
                d[2] = p[2] - a[2];
                lenq = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
                if (1e-5f < lenq)
                    state = 2;
            } else {
                float ax = p[0] - a[0], ay = p[1] - a[1], az = p[2] - a[2];

                if (ax * d[0] + ay * d[1] + az * d[2] < 0.0f) {
                    a[0] = p[0]; a[1] = p[1]; a[2] = p[2];
                } else {
                    float bx = p[0] - b[0], by = p[1] - b[1], bz = p[2] - b[2];

                    if (0.0f < bx * d[0] + by * d[1] + bz * d[2]) {
                        b[0] = p[0]; b[1] = p[1]; b[2] = p[2];
                    }
                }
            }
        }
        prev_side = side;
        prev = cur;
    }
    return state;
}
