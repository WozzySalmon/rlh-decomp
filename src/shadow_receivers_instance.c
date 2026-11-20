/* shadow_receivers_instance 0x155080: UNCHECKED (match_check.py: NO MATCH, 87 words differ, ours 146 words,
 * original 161; without the pins the loop index and the two packet pointers take other registers (t5 and t4 swap)
 * and the copy loop is scheduled differently (15 words shorter); 2026-11-20: was a forced match, its 16 register
 * pins and 24 empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the index is pinned
 * to $13 and the element stride kept in $2 so the multiply's own register holds 48, which is how the original gets
 * one register for the constant and the product together.
 * Instance callback of the projected shadow's pipeline. */
#include "shadow.h"

enum { SHADOW_PAGE_BASE = 0x410000 };

typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))

int shadow_receivers_instance(ShadowInstance *instance)
{
    ShadowInstanceData *data = instance->data;
    ShadowInstanceCount *counts = data->counts;
    float *out = instance->vertices;
    unsigned int count;
    unsigned int i;
    u128 *src;
    u128 *p;
    u128 w;

    rw_sky2_texcache_select_raster(shadow_state.target_c, 0);
    count = counts->count;
    for (i = 0; i < count / 3; i++) {
        unsigned int stride;
        unsigned int off;
        stride = 48;
        off = i * stride;
        *out++ = *(float *)((char *)shadow_triangles + off + 0);
        *out++ = *(float *)((char *)shadow_triangles + off + 4);
        *out++ = *(float *)((char *)shadow_triangles + off + 8);
        *out++ = *(float *)((char *)shadow_triangles + off + 12);
        *out++ = *(float *)((char *)shadow_triangles + off + 16);
        *out++ = *(float *)((char *)shadow_triangles + off + 20);
        *out++ = *(float *)((char *)shadow_triangles + off + 24);
        *out++ = *(float *)((char *)shadow_triangles + off + 28);
        *out++ = *(float *)((char *)shadow_triangles + off + 32);
    }
    rwsky_dma_open_packet(0x88000501, -8);
    if (!dma_cursor)
        goto done;
    p = (u128 *)dma_cursor;
    {
        unsigned long long lo64 = 0x10000006ULL;
        MAKE128(w, 0x6c0603ca01000404ULL, lo64);
        p[0] = w;
        dma_cursor = (unsigned long long *)(p + 1);
        src = (u128 *)((char *)&shadow_state.projection);
        p[1] = src[0];
        dma_cursor = (unsigned long long *)(p + 2);
        p[2] = src[1];
        dma_cursor = (unsigned long long *)(p + 3);
        p[3] = src[2];
        dma_cursor = (unsigned long long *)(p + 4);
        p[4] = src[3];
        dma_cursor = (unsigned long long *)(p + 5);
        p[5] = src[4];
        dma_cursor = (unsigned long long *)(p + 6);
        {
          unsigned int page = SHADOW_PAGE_BASE;
          unsigned int page2 = SHADOW_PAGE_BASE;
          {
            int *atp = (int *)&shadow_state.look_at;
            /* the word 20 bytes before the slot table is shadow_state.look_at.x, the
               upload's first word; read off the table symbol as the original does */
            int x = ((int *)shadow_slots)[-5];   /* shadow_state.look_at.x (0x2dae2c), reached as the original does, 0x14 below shadow_slots; named directly the compiler reuses atp and the words change */
            {
            unsigned int *upb;
            upb = (unsigned int *)(page + 13056);
            {
            int y = atp[1];
            int z = atp[2];
            upb[0] = x;
            { int fixed = shadow_strength_fixed;
              upb[1] = y; upb[2] = z;
              if (!fixed) goto weak;
            upb[3] = 0x200;
            goto at_done;
        do { } while (0);
        weak: upb[3] = atp[3];
        at_done:
            }
            { u128 *qptr = (u128 *)(page2 + 13056);
              u128 qv;
              qv = *qptr;
              *((u128 *)dma_cursor)++ = qv;
               }
            }
            }
          }
        }
        { unsigned long long lo2 = 0xf0000000ULL;
          MAKE128(w, 0, lo2); }
        *((u128 *)dma_cursor)++ = w;
    }
    rwsky_dma_open_packet(1, 0);
done:
    return 1;
}
