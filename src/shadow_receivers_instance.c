/* shadow_receivers_instance 0x155080: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * index is pinned to $13 and the element stride kept in $2 so the multiply's own register holds 48, which is how
 * the original gets one register for the constant and the product together).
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
    register unsigned int i asm("$13");
    register u128 *src asm("$3");
    register u128 *p asm("$4");
    register u128 w asm("$2");

    rw_sky2_texcache_select_raster(shadow_state.target_c, 0);
    count = counts->count;
    for (i = 0; i < count / 3; i++) {
        register unsigned int stride asm("$2");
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
    asm volatile("");
    p = (u128 *)dma_cursor;
    asm volatile("" :: "r"(p));
    {
        register unsigned long long lo64 asm("$5") = 0x10000006ULL;
        MAKE128(w, 0x6c0603ca01000404ULL, lo64);
        p[0] = w;
        asm volatile("" ::: "memory");
        dma_cursor = (unsigned long long *)(p + 1);
        asm volatile("" ::: "memory");
        src = (u128 *)((char *)&shadow_state.projection);
        p[1] = src[0];
        asm volatile("" ::: "memory");
        dma_cursor = (unsigned long long *)(p + 2);
        asm volatile("" ::: "memory");
        p[2] = src[1];
        asm volatile("" ::: "memory");
        dma_cursor = (unsigned long long *)(p + 3);
        asm volatile("" ::: "memory");
        p[3] = src[2];
        asm volatile("" ::: "memory");
        dma_cursor = (unsigned long long *)(p + 4);
        asm volatile("" ::: "memory");
        p[4] = src[3];
        asm volatile("" ::: "memory");
        dma_cursor = (unsigned long long *)(p + 5);
        asm volatile("" ::: "memory");
        p[5] = src[4];
        asm volatile("" ::: "memory");
        dma_cursor = (unsigned long long *)(p + 6);
        asm volatile("" :: "r"(p));
        asm volatile("" ::: "memory");
        {
          register unsigned int page asm("$8") = SHADOW_PAGE_BASE;
          register unsigned int page2 asm("$8") = SHADOW_PAGE_BASE;
          asm volatile("" : "=r"(page) : "0"(page));
          {
            register int *atp asm("$7") = (int *)&shadow_state.look_at;
            /* the word 20 bytes before the slot table is shadow_state.look_at.x, the
               upload's first word; read off the table symbol as the original does */
            register int x asm("$5") = ((int *)shadow_slots)[-5];   /* shadow_state.look_at.x (0x2dae2c), reached as the original does, 0x14 below shadow_slots; named directly the compiler reuses atp and the words change */
            asm volatile("");
            {
            register unsigned int *upb asm("$6");
            asm volatile("" : "=&r"(atp) : "0"(atp));
            upb = (unsigned int *)(page + 13056);
            {
            register int y asm("$2") = atp[1];
            register int z asm("$3") = atp[2];
            asm volatile("" ::: "$4");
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
            asm volatile("" : "=r"(page2) : "0"(page2));
            { register u128 *qptr asm("$2") = (u128 *)(page2 + 13056);
              register u128 qv asm("$2");
              asm volatile("" : "=&r"(qptr) : "0"(qptr));
              qv = *qptr;
              asm volatile("" :: "r"(qv));
              *((u128 *)dma_cursor)++ = qv;
              asm volatile("" :: "r"(qv)); }
            }
            }
          }
        }
        { register unsigned long long lo2 asm("$5") = 0xf0000000ULL;
          MAKE128(w, 0, lo2); }
        *((u128 *)dma_cursor)++ = w;
    }
    asm volatile("" ::: "memory");
    rwsky_dma_open_packet(1, 0);
done:
    return 1;
}
