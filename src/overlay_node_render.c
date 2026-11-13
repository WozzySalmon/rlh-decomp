/* overlay_node_render 0x184390: material callback slot 5 of the shield-flash overlay's node: builds one overlay
 * object's VU1 packet and counts a use of its DMA buffer. The argument in a0 is the pipeline's instance record
 * (verified: it reads the same fields the effects bridge reads: the atomic at +8, the mesh at +0xc, the draw flag
 * byte at +0x28, the draw type at +0x29, the scale at +0x1c, the colour vector pointer at +0x3c, the word at +0x40,
 * the four colour bytes at +0x44 to +0x47 and the buffer owner pointer at +0x30). It returns 1 (verified: addiu
 * v0,zero,1 before jr ra).
 * It opens a packet of bone_quads + 24 quads (bone_quads = 4 x bones + 1, the bone matrices' one header quad and
 * four quads each) whose count tag holds bone_quads + 21, and pushes: the count tag; a header quad; the overlay
 * record's floats at +0x04 to +0x10 and a quad holding the floats at +0xb8 and +0; the camera's matrix transposed and
 * orthonormalised; for a skinned atomic the bone matrices; the draw state (the alpha flag and bit 6 of
 * draw_state_bits, the GS quad with the instance's draw type, its colour bytes as floats, its vector scaled to
 * 0-255 with its scale, the mode quads the clipper selection picks); one of three tails chosen by the instance's
 * word at +0x40 or draw_regs_a's bit 0; and last the reference to the mesh's texture data when that changed, the
 * buffer's address packet, the packet end and the close. Every offset, constant and call is from the disassembly
 * (verified); what the packet words mean is inferred from the GS packet format and the effects bridge.
 * The camera's frame matrix is transposed into the packet's matrix rows; the atomic's own frame matrix is what
 * RwMatrixOrthoNormalize makes the other factor from (verified: the first RwFrameGetLTM's result moves to s1 in the
 * second call's delay slot, and s0 takes the second call's).
 * The original builds the two float quads with mfc1 / pexew / ppacw, which this compiler has no operator for; they
 * are four float stores here, the same 16 bytes of the packet.
 * The 128-bit words are built with a pcpyld macro where the original uses one (GCC has no operator that joins two
 * 64-bit halves, as gs_push_alpha_1 does).
 * The overlay record (overlay_source, an OverlayFlashes): its head (+0 to +0x13) and the float at +0xb8 are read by
 * offset here, because overlay.h names only its count and words array.
 * The prototype: include/overlay.h's `void overlay_node_render(void)` is wrong twice: the original takes the
 * instance record in a0 (daddu s4,a0,zero at the top) and returns 1 (addiu v0,zero,1 before jr ra, both verified).
 * This version is the proposal (build/pass2/w15/proposal/); src/overlay_node_render.c keeps the header's
 * declaration there and so reads a0 with one move and writes no return value.
 * It does not match the original word for word: the two float quads are one mfc1 / pexew / ppacw quad each in the
 * original, which this compiler has no operator for, and the rest is register allocation and statement order
 * (ours is the original's 610-word length and frame size). */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

typedef unsigned long long u64;

/* 128-bit words of the packet (the game's own pcpyld macro; see gs_push_alpha_1). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
#define PUSH_ZERO() do { *((u128 *)dma_cursor)++ = zero; } while (0)
#define PUSH_QVAL(V) do { *((u128 *)dma_cursor)++ = (V); } while (0)
#define PUSH_FLOATS(X, Y, Z, W) do { float _x = (X), _y = (Y), _z = (Z), _w = (W); float *_f = (float *)dma_cursor; _f[0] = _x; _f[1] = _y; _f[2] = _z; _f[3] = _w; dma_cursor += 2; } while (0)

/* One quad of the packet, as four words, four floats or the two 64-bit halves BoltQuad names. */
typedef union OverlayQuad {
    unsigned int w[4];
    float f[4];
    BoltQuad q;
} OverlayQuad;

/* The record the instance's pointer at +0x30 points at (offsets verified, roles open). */
typedef struct OverlayBufferOwner {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off */
    int count;                   /* +0x1c */
    unsigned int address;        /* +0x20 */
} OverlayBufferOwner;

int overlay_node_render(ModelInstance *instance)
{
    RpAtomic *atomic;
    int bone_quads = 0;
    unsigned int bones = 0;
    void *skin;
    int quads;
    OverlayQuad head;
    RwMatrix m;
    RwMatrix ortho;
    RwMatrix *atomic_ltm;
    RwMatrix *camera_ltm;
    float *data;
    float *bone;
    int i;
    unsigned int mode;
    BoltQuad *src;
    unsigned char flags;
    char *shared;
    int ref;
    OverlayBufferOwner *owner;
    int *buffer;
    unsigned int *gs_word;
    OverlayFlashes *source;
    u128 zero = 0;

    atomic = instance->atomic;
    if (*(void **)((char *)instance + 0x2c) == (char *)instance->mesh + (instance->mesh->record_offset + 16)) {
        skin = *(void **)((char *)atomic->geometry + rp_skin_geometry_offset);
        bones = RpSkinGetNumBones(skin);
        bone_quads = bones * 4 + 1;
    }
    quads = bone_quads + 21;
    rwsky_dma_open_packet(0x88000501, -(bone_quads + 24));
    if (quads != 0)
        PUSH_PAIR((unsigned int)(quads | 0x10000000), 0);
    memset(&m, 0, 64);
    head.w[0] = 0;
    head.w[1] = 0;
    head.w[2] = 0x01000101;
    head.w[3] = 0x6c0503cb;
    PUSH_QUAD(&head.q);
    atomic_ltm = RwFrameGetLTM(atomic->frame);
    camera_ltm = RwFrameGetLTM(((RwCamera *)render_camera)->frame);
    RwMatrixOrthoNormalize(&ortho, atomic_ltm);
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
    source = overlay_source;
    head.f[0] = *(float *)((char *)source + 0x04);
    head.f[1] = *(float *)((char *)source + 0x08);
    head.f[2] = *(float *)((char *)source + 0x0c);
    head.f[3] = *(float *)((char *)source + 0x10);
    PUSH_QUAD(&head.q);
    head.w[0] = 0;
    head.w[1] = 0;
    head.f[2] = *(float *)((char *)source + 0xb8);
    head.f[3] = *(float *)source;
    PUSH_QUAD(&head.q);
    PUSH_QUAD((BoltQuad *)&m.right);
    PUSH_QUAD((BoltQuad *)&m.up);
    PUSH_QUAD((BoltQuad *)&m.at);
    if (bone_quads != 0) {
        bone = rw_skin_compute_bone_matrices(atomic, skin);
        PUSH_PAIR(0, ((u64)(unsigned int)((((bones << 2) & 0xff) << 16) | 0x6c0002cb) << 32) | 0x01000404);
        for (i = 0; i < bones; i++, bone += 16) {
            u128 q0 = *(u128 *)(bone + 0);
            u128 q1 = *(u128 *)(bone + 4);
            u128 q2 = *(u128 *)(bone + 8);
            u128 q3 = *(u128 *)(bone + 12);
            PUSH_QVAL(q0);
            PUSH_QVAL(q1);
            PUSH_QVAL(q2);
            PUSH_QVAL(q3);
        }
    }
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
    data = *(float **)((char *)instance + 0x3c);
    PUSH_FLOATS(data[0] * 255.00002f, data[1] * 255.00002f, data[2] * 255.00002f, instance->scale);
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
        PUSH_ZERO();
        PUSH_ZERO();
        draw_regs_a &= ~1ULL;
        PUSH_HI(0x5000000200000000ULL);
        PUSH_PAIR(0x1000000000008001ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
    } else {
        PUSH_ZERO();
        PUSH_ZERO();
        PUSH_ZERO();
        PUSH_ZERO();
        PUSH_ZERO();
    }
    flags = instance->draw_flags;
    ((unsigned char *)instance)[0x2b] = (flags & 8) >> 2 | (flags & 0x10) >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + ((unsigned char)((unsigned char *)instance)[0x2b] << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)(unsigned int)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    owner = **(OverlayBufferOwner ***)((char *)instance + 0x30);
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
