/* shadow_receivers_instance 0x155080: MATCH (match_check.py).
 * Instance callback of the projected shadow's pipeline.
 * nudge: one variable, arg, holds the second argument of the raster call and of both packet calls (0, -8, 0). The loop's
 * first test then compares with that zero and not with i's own, which keeps the limit and the counter in the original's
 * registers (verified in the compiler's dumps; that the original had such a variable is inferred. Found by GPT-6.3
 * Astra, 2026-12-25). */
#include "shadow.h"

typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(lo))
/* nudge: loading into shared w with a DEBUG_STUB() barrier keeps each lq+sq ahead of the cursor addiu
 * so the cursor stays in a0 and the matrix pointer takes v1. */
#define PUSH_QUAD(SRC) do { w = *(u128 *)(SRC); DEBUG_STUB(); *((u128 *)dma_cursor)++ = w; } while (0)
#define ADDTOPKT(h, l) do { lo = (l); hi = (h); MAKE128(w, hi, lo); *((u128 *)dma_cursor)++ = w; } while (0)

int shadow_receivers_instance(ShadowInstance *instance)
{
    ShadowInstanceData *data = instance->data;
    ShadowInstanceCount *counts = data->counts;
    float *out = instance->vertices;
    unsigned int i;
    int arg;

    arg = 0;
    rw_sky2_texcache_select_raster(shadow_state.target_c, arg);
    for (i = 0; i < counts->count / 3; i++) {
        *out++ = shadow_triangles[i].position[0];
        *out++ = shadow_triangles[i].position[1];
        *out++ = shadow_triangles[i].position[2];
        *out++ = shadow_triangles[i].position[3];
        *out++ = shadow_triangles[i].position[4];
        *out++ = shadow_triangles[i].position[5];
        *out++ = shadow_triangles[i].position[6];
        *out++ = shadow_triangles[i].position[7];
        *out++ = shadow_triangles[i].position[8];
    }
    arg = -8;
    rwsky_dma_open_packet(0x88000501, arg);
    if (dma_cursor) {
        unsigned long lo, hi;
        u128 w;
        int *at;
        int *up;
        ADDTOPKT(0x6c0603ca01000404ULL, 0x10000006ULL);
        PUSH_QUAD((u128 *)&shadow_state.projection + 0);
        PUSH_QUAD((u128 *)&shadow_state.projection + 1);
        PUSH_QUAD((u128 *)&shadow_state.projection + 2);
        PUSH_QUAD((u128 *)&shadow_state.projection + 3);
        PUSH_QUAD((u128 *)&shadow_state.projection + 4);
        up = (int *)&shadow_upload;
        at = (int *)&shadow_state.look_at;
        up[0] = at[0];
        up[1] = at[1];
        up[2] = at[2];
        if (shadow_strength_fixed)
            up[3] = 0x200;
        else
            up[3] = at[3];
        PUSH_QUAD(&shadow_upload);
        ADDTOPKT(0ULL, 0xf0000000ULL);
        arg = 0;
        rwsky_dma_open_packet(1, arg);
    }
    return 1;
}
