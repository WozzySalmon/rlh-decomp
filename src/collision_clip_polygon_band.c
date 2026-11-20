/* collision_clip_polygon_band 0x1a98d8: Sutherland-Hodgman clip of a closed polygon (16-byte vertices; height is
 * the second float) to the band low <= y <= high. Each edge, from the previous vertex to this one, adds the points
 * where it crosses the planes it passes and then this vertex when it is inside. Writes the points to `out` (x, y,
 * z only), the count to *out_count (kept up to date) and returns it (verified).
 * Written from the disassembly (match_check.py: 238 words differ, ours 248 words, original 254; was 254 of 144):
 * the original builds every point through stack temporaries (inferred: C++ vector code), so the edge and each
 * crossing go through small vector helpers and the scratch vectors `tmp` (sp+16) and `step` (sp+32), shared by
 * every crossing so that equal crossings share their code as in the original; the loop is a goto loop (the
 * original's loop is not strength-reduced: it indexes the vertices and the output afresh, the output address an
 * int sum with the multiply first); the count is stored with each new point. Open: the original stores the sum
 * to `tmp` before the output and reloads its z (it treats the output as able to overlap `tmp`; ours does not),
 * and from that the register choice. */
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
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[2];
}

/* out = prev + e * t, the point where the edge reaches the height `plane`; step and sum (tmp) are scratch */
#define CROSS(out, plane) do { \
    float t = (-prev[1] + (plane)) / e[1]; \
    v3_scale(step, e, t); \
    v3_add(sum, step, prev); \
    v3_copy((out), sum); } while (0)

int collision_clip_polygon_band(float (*vertices)[4], int count, float (*out)[4], int *out_count, float low, float high)
{
    float *prev;
    int prev_side, n, i;
    float e[4];
    float tmp[4];
    float step[4];
    float *sum = tmp;       /* the crossings write tmp through this pointer (closer to the original's code) */

    prev = vertices[count - 1];
    if (prev[1] < low)
        prev_side = 0;
    else if (high < prev[1])
        prev_side = 2;
    else
        prev_side = 1;
    *out_count = 0;
    n = 0;
    i = 0;
    if (count <= 0)
        return n;
again:
    {
        float *cur = vertices[i];
        int side;

        v3_sub(tmp, cur, prev);
        v3_copy(e, tmp);
        if (cur[1] < low) {
            side = 0;
            if (prev_side == 1) {
                float *o = (float *)(n * 16 + (int)out);

                n = *out_count = n + 1;
                CROSS(o, low);
            } else if (prev_side == 2) {
                float *o = (float *)(n * 16 + (int)out);
                float *o2 = (float *)((n + 1) * 16 + (int)out);

                n = *out_count = n + 2;
                CROSS(o, high);
                CROSS(o2, low);
            }
        } else if (high < cur[1]) {
            side = 2;
            if (prev_side == 0) {
                float *o = (float *)(n * 16 + (int)out);
                float *o2 = (float *)((n + 1) * 16 + (int)out);

                n = *out_count = n + 2;
                CROSS(o, low);
                CROSS(o2, high);
            } else if (prev_side == 1) {
                float *o = (float *)(n * 16 + (int)out);

                n = *out_count = n + 1;
                CROSS(o, high);
            }
        } else {
            side = 1;
            if (prev_side == 0) {
                float *o = (float *)(n * 16 + (int)out);

                n = *out_count = n + 1;
                CROSS(o, low);
            } else if (prev_side == 2) {
                float *o = (float *)(n * 16 + (int)out);

                n = *out_count = n + 1;
                CROSS(o, high);
            }
            {
                float *o = (float *)(n * 16 + (int)out);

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
    return n;
}
