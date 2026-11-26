/* collision_clip_polygon_band 0x1a98d8: UNCHECKED (match_check.py: NO MATCH, 180 words differ, ours 254 words,
 * original 254; loop head alignment nop at +0x54, o/o2/n+1 register choice and e/t float registers still differ).
 * Sutherland-Hodgman clip of a closed polygon (16-byte vertices; height is
 * the second float) to the band low <= y <= high. Each edge, from the previous vertex to this one, adds the points
 * where it crosses the planes it passes and then this vertex when it is inside. Writes the points to `out` (x, y,
 * z only), the count to *out_count (kept up to date) and returns it (verified).
 * Sharing the output pointers `o`/`o2` across arms lets GCC see that `o` may alias `tmp` and `e`, matching the
 * 24(sp) reloads, the `e` reloads and the 254-word length. */
#include "collision.h"

/* Small vector helpers on float triples (o may be a or b). */
static __inline__ void v3_sub(float *o, float *a, float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];

    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static __inline__ void v3_scale(float *o, float *v, float k)
{
    o[0] = k * v[0];
    o[1] = k * v[1];
    o[2] = k * v[2];
}

static __inline__ void v3_add(float *o, float *a, float *b)
{
    float x = a[0] + b[0], y = a[1] + b[1], z = a[2] + b[2];

    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static __inline__ void v3_copy(float *o, float *a)
{
    /* nudge: writing y then x before reading a[2] keeps only the a[2] reload from tmp */
    float y = a[1], x = a[0];

    o[1] = y;
    o[0] = x;
    o[2] = a[2];
}

/* out = prev + e * t, the point where the edge reaches the height `plane`; step and tmp are scratch */
#define CROSS(out, plane) do { \
    float t = (-prev[1] + (plane)) / e[1]; \
    v3_scale(step, e, t); \
    v3_add(tmp, step, prev); \
    v3_copy((out), tmp); } while (0)

int collision_clip_polygon_band(float (*vertices)[4], int count, float (*out)[4], int *out_count,
                                float low, float high)
{
    /* nudge: shared o/o2 across arms lets GCC treat o as aliasing tmp/e, matching the reloads and cross-jumps */
    float *prev, *o, *o2;
    int prev_side, n, i;
    float e[4];
    float tmp[4];
    float step[4];

    prev = vertices[count] - 4;
    if (prev[1] < low)
        prev_side = 0;
    else if (high < prev[1])
        prev_side = 2;
    else
        prev_side = 1;
    *out_count = 0;
    i = 0;
    if (count > 0) {
        n = 0;
again:
        {
            float *cur = vertices[i];
            int side;

            v3_sub(tmp, cur, prev);
            v3_copy(e, tmp);
            if (cur[1] < low) {
                side = 0;
                if (prev_side == 1) {
                    o = (float *)(n * 16 + (int)out);

                    n = *out_count = n + 1;
                    CROSS(o, low);
                } else if (prev_side == 2) {
                    o = (float *)(n * 16 + (int)out);
                    o2 = (float *)((n + 1) * 16 + (int)out);

                    n = *out_count = n + 2;
                    CROSS(o, high);
                    CROSS(o2, low);
                }
            } else if (high < cur[1]) {
                side = 2;
                if (prev_side == 0) {
                    o = (float *)(n * 16 + (int)out);
                    o2 = (float *)((n + 1) * 16 + (int)out);

                    n = *out_count = n + 2;
                    CROSS(o, low);
                    CROSS(o2, high);
                } else if (prev_side == 1) {
                    o = (float *)(n * 16 + (int)out);

                    n = *out_count = n + 1;
                    CROSS(o, high);
                }
            } else {
                side = 1;
                if (prev_side == 0) {
                    o = (float *)(n * 16 + (int)out);

                    n = *out_count = n + 1;
                    CROSS(o, low);
                } else if (prev_side == 2) {
                    o = (float *)(n * 16 + (int)out);

                    n = *out_count = n + 1;
                    CROSS(o, high);
                }
                {
                    o = (float *)(n * 16 + (int)out);

                    n = *out_count = n + 1;
                    o[0] = cur[0];
                    o[1] = cur[1];
                    o[2] = cur[2];
                }
            }
            prev_side = side;
            prev = cur;
        }
        if (++i < count)
            goto again;
    } else {
        n = 0;
    }
    return n;
}
