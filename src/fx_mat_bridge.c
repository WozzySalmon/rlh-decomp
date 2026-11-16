/* fx_mat_bridge 0x17f8f8: UNCHECKED (match_check.py: NO MATCH, 404 words differ, ours 537 words, original 553; the
 * push word is now in v0 and the cursor in v1 at every push as the original's are, and the constants build as its
 * dli does, but the original packs the second colour quad into a register (mfc1 / pexew / ppacw, asm this compiler
 * cannot emit from C) where ours goes through the stack, so every word after it shifts; the frame, the calls and
 * the branch layout are the same).
 * Material callback slot 5 of the effects material node: builds the VU1 packet of one effects-material object (verified from the words, roles inferred). Like fx_pipeline_node_render without the skin: a 20-quad packet (cnt tag; header quad; the colour quad, the material's four colour bytes as floats; three rows of the camera-relative matrix: the atomic's world matrix, its three axes normalised, times the transposed 3x3 of the camera's, with the material's first word and fx_matrix_word in the spare slots), then the draw state (alpha flag, GS quad with the instance's draw type, colour, vector and scale, the clipper-dependent mode quads, one of three tails by the instance's word at +0x40), the reference to the mesh's texture data when it changed, and closes the packet and counts a use of the buffer. Returns 1.
 * The 128-bit words are built with a pcpyld macro (GCC has no operator that joins two 64-bit halves, as gs_push_alpha_1 does). */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

typedef unsigned long long u64;

/* 128-bit words of the packet. GCC has no operator that joins two 64-bit halves (the game's code used a pcpyld
 * macro, as gs_push_alpha_1 does). The joined word is pinned to $2: that is the register the original keeps it in
 * at every one of its pushes, and no source form gives it (the allocator prefers the cursor's longer range); the
 * cursor then takes v1, as the original's (verified: the original's pushes are all pcpyld v0 / sq v0,0(v1)). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { register u128 _w asm("$2"); MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
#define PUSH_FLOATS(X, Y, Z, W) do { float _x = (X), _y = (Y), _z = (Z), _w = (W); float *_f = (float *)dma_cursor; _f[0] = _x; _f[1] = _y; _f[2] = _z; _f[3] = _w; dma_cursor += 2; } while (0)

/* The record the instance's pointer at +0x30 points at (offsets verified, roles open). */
typedef struct FxBufferOwner {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off */
    int count;                   /* +0x1c */
    unsigned int address;        /* +0x20 */
} FxBufferOwner;

typedef union FxQuad {
    unsigned int w[4];
    float f[4];
    BoltQuad q;
} FxQuad;

OWN(0x41006c, int fx_matrix_word);   /* stored in the spare slot of the matrix's up row (verified use; role open) */

int fx_mat_bridge(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    FxQuad head;
    RwMatrix m;
    RwMatrix ortho;
    float *data;
    RwMatrix *camera_ltm;
    RwMatrix *atomic_ltm;
    unsigned int mode;
    BoltQuad *src;
    unsigned char flags;
    char *shared;
    int ref;
    FxBufferOwner *owner;
    int *buffer;
    RpAtomic *atomic;
    unsigned int *gs_word;
    RwCamera *camera;

    rwsky_dma_open_packet(0x88000501, -23);
    PUSH_PAIR(0x10000014, 0);
    memset(&m, 0, 64);
    atomic = instance->atomic;
    data = fx_material_plugin_data(atomic);
    head.w[0] = 0;
    head.w[1] = 0;
    head.w[2] = 0x01000101;
    head.w[3] = 0x6c0403cc;
    PUSH_QUAD(&head.q);
    camera = (RwCamera *)render_camera;
    atomic_ltm = RwFrameGetLTM(atomic->frame);
    camera_ltm = RwFrameGetLTM(camera->frame);
    RwV3dNormalize(&ortho.right, &atomic_ltm->right);
    RwV3dNormalize(&ortho.up, &atomic_ltm->up);
    RwV3dNormalize(&ortho.at, &atomic_ltm->at);
    ortho.pos = atomic_ltm->pos;
    m.right.x = camera_ltm->right.x;
    m.right.y = camera_ltm->up.x;
    m.right.z = camera_ltm->at.x;
    m.up.x = camera_ltm->right.y;
    m.up.y = camera_ltm->up.y;
    m.up.z = camera_ltm->at.y;
    m.at.x = camera_ltm->right.z;
    m.at.y = camera_ltm->up.z;
    m.at.z = camera_ltm->at.z;
    RwMatrixMultiply(&m, &ortho, &m);
    *(float *)&m.flags = data[0];
    m.pad1 = fx_matrix_word;
    head.f[0] = ((unsigned char *)data)[4];
    head.f[1] = ((unsigned char *)data)[5];
    head.f[2] = ((unsigned char *)data)[6];
    head.f[3] = ((unsigned char *)data)[7];
    PUSH_QUAD(&head.q);
    PUSH_QUAD((BoltQuad *)&m.right);
    PUSH_QUAD((BoltQuad *)&m.up);
    PUSH_QUAD((BoltQuad *)&m.at);
    PUSH_HI(0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    PUSH_HI(0x6c0103fb01000404ULL);
    PUSH_FLOATS(((unsigned char *)instance)[0x44] * 0.0039215689f, ((unsigned char *)instance)[0x45] * 0.0039215689f, ((unsigned char *)instance)[0x46] * 0.0039215689f, ((unsigned char *)instance)[0x47] * 0.0019700117f);
    PUSH_HI(0x6c0103fc01000404ULL);
    PUSH_FLOATS((*(float **)((char *)instance + 0x3c))[0] * 255.00002f, (*(float **)((char *)instance + 0x3c))[1] * 255.00002f, (*(float **)((char *)instance + 0x3c))[2] * 255.00002f, instance->scale);
    PUSH_HI(0x6c0303fd01000404ULL);
    mode = instance->draw_flags & 7;
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_tables[2]);
        src = &bolt_draw_tables[3];
    } else {
        PUSH_QUAD(&bolt_draw_tables[0]);
        src = &bolt_draw_tables[1];
    }
    PUSH_QUAD(src);
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    PUSH_PAIR(mode, ((u64)draw_word_b << 32) | draw_word_a);
    if (*(int *)((char *)instance + 0x40) != 0) {
        PUSH_HI(0x5000000400000000ULL);
        PUSH_PAIR(0x1000000000008003ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
        PUSH_PAIR(draw_regs_c, 20);
        PUSH_PAIR(draw_regs_b, 8);
    } else if ((int)(draw_regs_a & 1)) {
        PUSH_PAIR(0, 0);
        PUSH_PAIR(0, 0);
        draw_regs_a &= ~1ULL;
        PUSH_HI(0x5000000200000000ULL);
        PUSH_PAIR(0x1000000000008001ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
    } else {
        PUSH_PAIR(0, 0);
        PUSH_PAIR(0, 0);
        PUSH_PAIR(0, 0);
        PUSH_PAIR(0, 0);
        PUSH_PAIR(0, 0);
    }
    flags = instance->draw_flags;
    ((unsigned char *)instance)[0x2b] = ((flags & 8) | (flags & 0x10)) >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + ((unsigned char)((unsigned char *)instance)[0x2b] << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(0, ((u64)(unsigned int)ref << 32) | 0x50000000);
        draw_dma_ref = ref;
    }
    owner = **(FxBufferOwner ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    PUSH_PAIR(((u64)owner->address << 32) | 0x50000000, ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000);
    PUSH_PAIR(0xf0000000, 0);
    rwsky_dma_open_packet(1, 0);
    DIntr();
    owner->uses++;
    EIntr();
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}
