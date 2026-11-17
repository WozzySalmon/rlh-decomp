/* actor_segment_query 0x1944f8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, r1330's best4.c with the fraction read plain, not through a volatile pointer, so the compiler fills two branch delay slots with its load as the original does (lead, 2026-11-17)).
 * The nearest actor the segment p0 -> p1
 * meets, closer than `limit` (a share of the segment's length): returns it
 * and writes the hit point to `out`, else returns 0. `mode` bits: 1 and 2
 * and 0x20 widen what is skipped (the query's excluded categories), 4 asks
 * for category 0x20 only (else 0xa7), 8 lets water count, 0x10 skips actors
 * with no body or a dead one, 0x40 tests doors and the like by their own
 * state, not by line of sight (read from the disassembly; the meanings are
 * inferred). Actors with flags 0x100000d are skipped (verified). */
#include "path.h"
#include "actor_kind.h"
#include "collision.h"
#include "water.h"

Actor *actor_segment_query(float limit, Actor *ignore, RwV3d *p0, RwV3d *p1, RwV3d *out, unsigned int mode)
{
    Actor *result, *actor;
    RwV3d centre, hit;
    float scratch[8] __attribute__((aligned(16)));
    SegmentQuery query;
    float block[8] __attribute__((aligned(16)));
    float total, d;
    unsigned int excluded;
    int far, body_flag;
    int kind, group, query_mode;
    void *body;
    register RwV3d *p_from asm("$17");  /* nudge: p0 lives in s1 in the original */
    register float *pa asm("$2");   /* nudge: the original's first distance fills its block through v0 */
    register float *v asm("$18");
    register float *p2 asm("$2");   /* nudge: the water block's upper half is built in v0 */   /* nudge: the loop keeps the second block's base in s2 */
    float r;
    register float wx asm("$f1");   /* nudge: the water copy's p0.x */
    register float wy asm("$f2");
    register float wz asm("$f0");
    register float hx asm("$f3");   /* nudge: the water copy's hit.x */
    register float hy asm("$f4");
    register float hz asm("$f5");

#define VU0_DISTANCE_FIRST(INPUT_A, INPUT_B, STORE, LOAD, LOAD2)                          \
    ({                                                                     \
        STORE[0] = (INPUT_A).x; STORE[1] = (INPUT_A).y; STORE[2] = (INPUT_A).z; \
        STORE[4] = (INPUT_B).x; STORE[5] = (INPUT_B).y; STORE[6] = (INPUT_B).z; \
        LOAD[0] = STORE[0]; LOAD[1] = STORE[1]; LOAD[2] = STORE[2];          \
        LOAD[4] = STORE[4]; LOAD[5] = STORE[5]; LOAD[6] = STORE[6];          \
        __asm__ __volatile__(                                                \
            "lqc2 $vf4, 0(%1)\n\t"                                          \
            "lqc2 $vf5, 0(%2)\n\t"                                          \
            "vsub.xyz $vf5, $vf5, $vf4\n\t"                                 \
            "vmul.xyz $vf4, $vf5, $vf5\n\t"                                 \
            "vaddy.x $vf4, $vf4, $vf4\n\t"                                  \
            "vaddz.x $vf4, $vf4, $vf4\n\t"                                  \
            "vsqrt Q, $vf4x\n\t"                                            \
            "vwaitq\n\t"                                                    \
            "cfc2 $2, $vi22\n\t"                                            \
            "mtc1 $2, %0"                                                   \
            : "=f"(r) : "r"(LOAD), "r"(LOAD2) : "$2", "memory");       \
        r;                                                                 \
    })

#define VU0_DISTANCE_LOOP(INPUT_A, INPUT_B, STORE, LOAD, LOAD2)             \
    ({                                                                     \
        *(volatile float *)&LOAD[0] = (INPUT_A).x; STORE[0] = (INPUT_A).x; STORE[1] = (INPUT_A).y; \
        LOAD[0] = STORE[0]; STORE[4] = (INPUT_B).x; STORE[5] = (INPUT_B).y; \
        STORE[6] = (INPUT_B).z; STORE[2] = (INPUT_A).z; LOAD[1] = STORE[1]; \
        LOAD[2] = STORE[2]; LOAD[4] = STORE[4]; LOAD[5] = STORE[5]; \
        LOAD[6] = STORE[6]; \
        __asm__ __volatile__(                                                \
            "lqc2 $vf4, 0(%1)\n\t"                                          \
            "lqc2 $vf5, 0(%2)\n\t"                                          \
            "vsub.xyz $vf5, $vf5, $vf4\n\t"                                 \
            "vmul.xyz $vf4, $vf5, $vf5\n\t"                                 \
            "vaddy.x $vf4, $vf4, $vf4\n\t"                                  \
            "vaddz.x $vf4, $vf4, $vf4\n\t"                                  \
            "vsqrt Q, $vf4x\n\t"                                            \
            "vwaitq\n\t"                                                    \
            "cfc2 $2, $vi22\n\t"                                            \
            "mtc1 $2, %0"                                                   \
            : "=f"(r) : "r"(LOAD), "r"(LOAD2) : "$2", "memory");            \
        r;                                                                 \
    })

    pa = scratch;
    centre.x = p0->x; centre.y = p0->y; centre.z = p0->z;
    hit.x = p1->x; hit.y = p1->y; hit.z = p1->z;
    total = VU0_DISTANCE_FIRST(centre, hit, pa, pa, pa + 4);

    segment_query_init(&query, p0, p1);
    result = 0;
    if (!(mode & 4))
        segment_query_set_categories(&query, 167);
    else
        segment_query_set_categories(&query, 32);
    if (ignore)
        segment_query_set_ignore(&query, ignore);
    excluded = 1; if (mode & 2) excluded = 0;
    if (mode & 1)
        excluded |= 0x40;
    if (mode & 0x20)
        excluded |= 0x100;
    segment_query_set_field_44(&query, excluded);
    p_from = p0;
    far = mode & 0x40;
    far = far;
    body_flag = mode & 0x10;
    v = block;
    query_mode = 2;
    if (!body_flag)
        query_mode = 0;
    if (far)
        query_mode |= 8;
    query.mode = query_mode;
    while ((actor = actor_segment_iterate(&query)) != 0) {
        if (actor->flags & 0x100000d)
            continue;
        actor_model_center(actor, &centre);
        if (!far || ACTOR_KIND(actor) != KIND_DOOR) {
            if (!collision_line_clear(p_from, &centre))
                continue;
        }
        kind = ACTOR_KIND(actor);
        if (!far && (kind == KIND_DOOR || kind == KIND_IRIS_DOOR)) {
            if (OFS(actor, int, 0x190) == 2)
                continue;
        } else if (kind == KIND_WATER) {
            char *data = ACTOR_DATA(actor);
            if (OFS(data, int, 0x64) == 2 || OFS(data, int, 0xc) == 0x62 || !(mode & 8))
                continue;
            if (!water_segment_test(actor, p_from, p1, &hit))
                continue;
            p2 = block + 4;
            wx = p_from->x; wz = p_from->z; wy = p_from->y;
            hx = hit.x; hy = hit.y; hz = hit.z;
            asm volatile("" : "+f"(wx), "+f"(wy), "+f"(wz));  /* nudge: keep the six point loads together */
            asm volatile("" : "+f"(hx), "+f"(hy), "+f"(hz));
scratch[4] = hx;
            scratch[2] = wz;
            scratch[5] = hy;
            scratch[6] = hz;
            scratch[0] = wx;
            block[0] = wx;
            scratch[1] = wy;
            v[1] = wy;
            v[2] = *(volatile float *)&scratch[2];
            v[4] = *(volatile float *)&scratch[4];
            v[5] = *(volatile float *)&scratch[5];
            v[6] = *(volatile float *)&scratch[6];
            d = ({
                __asm__ __volatile__(
                    "lqc2 $vf4, 0(%1)\n\t"
                    "lqc2 $vf5, 0(%2)\n\t"
                    "vsub.xyz $vf5, $vf5, $vf4\n\t"
                    "vmul.xyz $vf4, $vf5, $vf5\n\t"
                    "vaddy.x $vf4, $vf4, $vf4\n\t"
                    "vaddz.x $vf4, $vf4, $vf4\n\t"
                    "vsqrt Q, $vf4x\n\t"
                    "vwaitq\n\t"
                    "cfc2 $2, $vi22\n\t"
                    "mtc1 $2, %0"
                    : "=f"(wz) : "r"(v), "r"(p2) : "$2", "memory");
                wz;
            }) / total;
            if (d < limit) {
                register float ox asm("$f2"), oy asm("$f1"), oz asm("$f0");  /* nudge: the original's hit components use f2, f1, f0 */
                limit = d;
                ox = hit.x; oy = hit.y; oz = hit.z;
                asm volatile("" ::: "memory");  /* nudge: keep the water hit stores separate from the query tail */
                result = actor;
                out->x = ox; out->y = oy; out->z = oz;
            }
            continue;
        } else {
            if (body_flag) {
                body = ACTOR_BODY(actor);
                if (!body || OFS(body, int, 0x154) < 0)
                    continue;
            }
            if (kind == KIND_INVISIBLE_DOOR) {
                struct DoorData { char pad[0x34]; int flag; } *d = (struct DoorData *)ACTOR_DATA(actor);
                if (far && d->flag)
                    continue;
            } else if (kind == KIND_DOOR) {
                struct DoorData2 { char pad[0x60]; int flag; } *d2 = (struct DoorData2 *)ACTOR_DATA(actor);
                if (far && d2->flag && OFS(actor, int, 0x270) == 2)
                    continue;
            } else {
                if (!actor->anim)
                    continue;
                group = actor->anim->group;
                if (!group)
                    continue;
                if ((unsigned int)(group - 0xa7) < 0x55)
                    continue;
            }
        }
        {
        float fraction = query.fraction;  /* nudge: the original leaves the fraction load out of the range test's delay slot */
        if (fraction < limit) {
            register float hx asm("$f2"), hy asm("$f1"), hz asm("$f0");  /* nudge: the original's hit components use f2, f1, f0 */
            hx = query.hit.x; hy = query.hit.y; hz = query.hit.z;
            limit = fraction;
            result = actor;
            out->x = hx; out->y = hy; out->z = hz;
            asm volatile("" ::: "memory");  /* nudge: the block stores come after the out stores in the original */
            block[0] = hx; block[1] = hy; block[2] = hz;
        }
        }
    }
    return result;
}
