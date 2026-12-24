/* static_bridge 0x182fe8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since each 16-byte word
 * is built in a block of its own with RenderWare's packet macros, the colour's products are temporaries of its
 * packing asm, and the two quads after the size loop are volatile).
 * Draws one material's mesh of the static overlay (static_pipeline_build hands it to
 * RenderWare as the callback for a whole mesh): it writes the DMA packet, then counts a use of the mesh's buffer
 * and returns 1. The packet, in order (verified from the words; what the words mean is inferred from the GS
 * packet format):
 *  - the opening tag and two header quads;
 *  - the overlay's size (16 doubled static_overlay_d times) with its third and fourth settings, then its two
 *    vectors;
 *  - the alpha blend and draw state words, with the instance's alpha forced to 254;
 *  - the instance's colour scaled to 0..1 (its alpha to 0..0.5) and its scale;
 *  - the clipper's mode and its two draw tables;
 *  - the texture, when it isn't the one already set, and a reference to the mesh's own packet.
 * static_node_instance (below) is in the same range of the export. */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

/* overlay.h names them; the original reaches them gp-relative, so they are this file's own for the match build */
OWN(0x410090, RwV2d static_overlay_a);
OWN(0x410098, RwV2d static_overlay_b);
OWN(0x4100a0, int static_overlay_c);
OWN(0x4100a4, int static_overlay_alpha);
OWN(0x4100a8, int static_overlay_d);

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* RenderWare's packet macros. MAKE128 joins two 64-bit halves; PACKET_ADD appends 16 bytes. */
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define PACKET_ADD(value) *((u128 *)dma_cursor)++ = (value)
#define PACKET_COPY(from) do { PACKET_ADD(*(u128 *)(from)); } while (0)
/* a tag in the high half, 0 in the low half */
#define PACKET_TAG(tag) do { \
    u128 _word; \
    u64 _hi = (tag), _lo = 0; \
    MAKE128(_word, _hi, _lo); \
    PACKET_ADD(_word); \
} while (0)

/* A 16-byte packet word. */
typedef union BridgeQuad {
    unsigned int w[4];
    float f[4];
    u64 d[2];
} BridgeQuad;

/* The record the instance's pointer at +0x30 points at (offsets verified from the words; roles inferred). */
typedef struct BridgeDmaBuffer {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off (verified use) */
    int count;                   /* +0x1c counted up; at 1 the buffer is registered (verified use) */
    unsigned int address;        /* +0x20 the packet's address, in the word that names the transfer (verified use) */
} BridgeDmaBuffer;

/* Each DEBUG_STUB() stands where a macro of RenderWare's ends (inferred: the original's instructions are never
 * moved across those places). */
int static_bridge(void *arg)
{
    ModelInstance *instance = arg;
    char *shared;
    BridgeDmaBuffer *owner;
    int *buffer;
    unsigned int flags;
    int texture, old_texture;
    int size, i, mode;
    u128 word;
    u64 hi, lo, address;

    do { rwsky_dma_open_packet(0x88000501, -17); } while (0);
    {
        u128 tag;
        u64 zero;

        lo = 0x1000000e;
        zero = 0;
        MAKE128(tag, zero, lo);
        PACKET_ADD(tag);
    }
    DEBUG_STUB();
    {
        BridgeQuad quad;
        u64 tag = 0x10000003;

        quad.w[2] = 0x1000404;
        quad.d[0] = tag;
        quad.w[3] = 0x6c0303cd;
        PACKET_COPY(&quad);
    }
    {
        BridgeQuad quad;

        quad.d[1] = 0x41;
        quad.d[0] = 0x2020400000000000ULL;
        PACKET_COPY(&quad);
    }
    size = 16;
    for (i = 0; i < static_overlay_d; i++)
        size <<= 1;
    /* these two are volatile in the original as well (inferred: its four stores keep their order, and the jump
     * before them leaves its delay slot empty, which GCC does only for a volatile store) */
    {
        volatile BridgeQuad quad;

        quad.w[0] = size;
        quad.w[1] = 0;
        quad.w[2] = static_overlay_c;
        quad.w[3] = static_overlay_alpha;
        PACKET_COPY(&quad);
    }
    {
        volatile BridgeQuad quad;

        quad.f[0] = static_overlay_a.x;
        quad.f[1] = static_overlay_a.y;
        quad.f[2] = static_overlay_b.x;
        quad.f[3] = static_overlay_b.y;
        PACKET_COPY(&quad);
    }

    ((unsigned char *)instance)[0x47] = 254;
    DEBUG_STUB();
    {
        u128 tag;
        u64 blend = 0x6c0103fa01000404ULL;

        lo = 0;
        MAKE128(tag, blend, lo);
        PACKET_ADD(tag);
    }
    DEBUG_STUB();
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    {
        u64 bits;

        if (draw_alpha_flag | draw_state_a) {
            bits = draw_state_bits | 0x40;
            draw_state_bits = bits;
        } else {
            bits = draw_state_bits & ~0x40ULL;
            draw_state_bits = bits;
        }
    }
    do {
        unsigned int *gs_word = &draw_gs_quad[1];

        *gs_word &= 0xfc007fff;
        *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
        PACKET_COPY(gs_word - 1);
    } while (0);

    PACKET_TAG(0x6c0103fb01000404ULL);
    do {
        float x, y, z, w;
        float scale, alpha_scale;
        float t1, t2;
        u128 quad, pair;

        scale = 0.0039215689f;
        DEBUG_STUB();
        x = ((unsigned char *)instance)[0x44];
        alpha_scale = 0.0019700117f;
        y = ((unsigned char *)instance)[0x45];
        z = ((unsigned char *)instance)[0x46];
        w = ((unsigned char *)instance)[0x47];
        __asm__("mul.s %2,%7,%9\n\tmul.s %3,%5,%8\n\t"
                "mfc1 %0,%2\n\tmfc1 %1,%3\n\tpexew %0,%0\n\tpexew %1,%1\n\t"
                "mul.s %2,%6,%8\n\tmul.s %3,%4,%8\n\t"
                "mfc1 %0,%2\n\tmfc1 %1,%3\n\tppacw %0,%0,%1"
                : "=&r"(quad), "=&r"(pair), "=&f"(t1), "=&f"(t2)
                : "f"(x), "f"(y), "f"(z), "f"(w), "f"(scale), "f"(alpha_scale));
        PACKET_ADD(quad);
    } while (0);

    PACKET_TAG(0x6c0103fc01000404ULL);
    do {
        float *data = *(float **)((char *)instance + 0x3c);
        float scale = 255.00002f;
        float x, y, z, w;
        float t1, t2;
        u128 quad, pair;

        x = data[0];
        y = data[1];
        z = data[2];
        w = instance->scale;
        __asm__("mul.s %3,%5,%8\n\t"
                "mfc1 %0,%7\n\tmfc1 %1,%3\n\tpexew %0,%0\n\tpexew %1,%1\n\t"
                "mul.s %2,%6,%8\n\tmul.s %3,%4,%8\n\t"
                "mfc1 %0,%2\n\tmfc1 %1,%3\n\tppacw %0,%0,%1"
                : "=&r"(quad), "=&r"(pair), "=&f"(t1), "=&f"(t2)
                : "f"(x), "f"(y), "f"(z), "f"(w), "f"(scale));
        PACKET_ADD(quad);
    } while (0);

    mode = instance->draw_flags & 7;
    {
        u64 zero = 0;

        hi = 0x6c0303fd01000404ULL;
        MAKE128(word, hi, zero);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PACKET_COPY(&bolt_draw_table_2);
        PACKET_COPY(&bolt_draw_table_3);
    } else {
        PACKET_COPY(&bolt_draw_table_0);
        PACKET_COPY(&bolt_draw_table_1);
    }
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    hi = ((u64)draw_word_b << 32) | draw_word_a;
    MAKE128(word, hi, mode);
    PACKET_ADD(word);

    do {
        flags = instance->draw_flags;
        instance->texture_index = ((flags & 0x10) >> 2) | ((flags & 8) >> 2) | ((flags & 0x20) >> 5);
    } while (0);
    shared = (char *)instance->shared_record;
    old_texture = draw_dma_ref;
    texture = (*(int **)(shared + 0x24))[instance->texture_index];
    if (old_texture != texture) {
        {
            u128 tag;
            u64 zero;

            lo = ((u64)(unsigned int)texture << 32) | 0x50000000;
            zero = 0;
            MAKE128(tag, zero, lo);
            PACKET_ADD(tag);
        }
        DEBUG_STUB();
        draw_dma_ref = texture;
    }

    owner = **(BridgeDmaBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    {
        u64 state;

        address = ((u64)(unsigned int)buffer[2] << 32) | 0x50000000;
        state = ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000;
        MAKE128(word, state, address);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    {
        u64 zero;

        address = 0xf0000000UL;
        zero = 0;
        MAKE128(word, zero, address);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    rwsky_dma_open_packet(1, 0);
    {
        int uses;

        DIntr();
        uses = owner->uses + 1;
        owner->uses = uses;
        EIntr();
    }
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}

/* static_node_instance 0x183618 (no export entry: the export folds it into static_bridge's range): the static
 * overlay's callback for a mesh's texture coordinates (static_pipeline_build): the overlay's two vectors for each
 * of the mesh's vertices, the second one's y in place of its x (verified from the words; roles open). Returns 1. */
int static_node_instance(void *instance, float **out_array)
{
    unsigned int count = *(unsigned int *)(((ModelInstance *)instance)->mesh_record + 4);
    float *out = *out_array;
    unsigned int i;

    for (i = 0; i < count; i++) {
        *out++ = static_overlay_a.x;
        *out++ = static_overlay_a.y;
        *out++ = static_overlay_b.y;
        *out++ = static_overlay_b.y;
    }
    return 1;
}
