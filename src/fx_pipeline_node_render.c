/* fx_pipeline_node_render 0x180930: UNCHECKED (match_check.py: NO MATCH, 548 words differ, ours 581 words, original 631; the right order of calls and the right stack frame (320), but the quad pushes: the original's every push is a pcpyld / sq or lq / sq with the cursor stored after it, ours leaves the cursor's add between the halves so the assembler cannot fuse them; the float quads and the tail were not reached).
 * Material callback slot 5 of the effects pipelines' nodes: builds the VU1 packet of one effects-material object (verified from the words, roles inferred).
 * It opens a DMA packet sized for the object (20 quads, and 4 per bone plus 1 when the atomic is skinned: the instance's word at +0x2c is the mesh's own data), then pushes: a cnt tag; a header quad; the colour quad (the material's four colour bytes as floats); three rows of the camera-relative matrix (the atomic's orthonormalised world matrix times the transposed 3x3 of the camera's, its flags word replaced by the material's first word); for a skinned atomic the bone matrices; then the draw state: the alpha flag and draw_state_bits (bit 6), the GS quad with the instance's draw type, the instance's colour bytes scaled to 0-1 (alpha by another factor), its vector scaled to 0-255 and its scale, the clipper-dependent mode quads (as bolt_node_write_draw_params), and one of three tails picked by the instance's word at +0x40; last it refers to the mesh's texture data in the packet when that changed, closes the packet and counts a use of the buffer. Returns 1.
 * The packet words are 128-bit quads. The game's assembler fuses two adjacent 64-bit stores (upper half first) into pcpyld / sq and an ld / sd / ld / sd copy into lq / sq (verified: bolt_node_write_draw_params), so they are written as 64-bit stores and structure copies. */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

typedef unsigned long long u64;

/* One quad of the packet. The game's assembler (ps2eeas) fuses two adjacent 64-bit stores, the upper half first, into a pcpyld and sq (verified:
 * bolt_node_write_draw_params), and a 16-byte structure copy is lq / sq. */
#define PUSH_PAIR(LO, HI) do { u64 *_p = dma_cursor; _p[1] = (HI); _p[0] = (LO); dma_cursor = _p + 2; } while (0)
#define PUSH_QUAD(SRC) do { u64 *_p = dma_cursor; *(BoltQuad *)_p = *(SRC); dma_cursor = _p + 2; } while (0)
#define PUSH_FLOATS(X, Y, Z, W) do { float *_f = (float *)dma_cursor; _f[0] = (X); _f[1] = (Y); _f[2] = (Z); _f[3] = (W); dma_cursor += 2; } while (0)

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

int fx_pipeline_node_render(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry = atomic->geometry;
    int extra = 0;
    int bones = 0;
    void *skin;
    int quads;
    FxQuad head;
    RwMatrix m;
    RwMatrix ortho;
    float *data;
    float *bone;
    RwMatrix *camera_ltm;
    RwMatrix *atomic_ltm;
    int i;
    unsigned int mode;
    BoltQuad *src;
    unsigned char flags;
    char *shared;
    int ref;
    FxBufferOwner *owner;
    int *buffer;

    skin = *(void **)((char *)geometry + rp_skin_geometry_offset);
    if (*(void **)((char *)instance + 0x2c) == (char *)instance->mesh + (instance->mesh->record_offset + 16)) {
        bones = RpSkinGetNumBones(skin);
        extra = bones * 4 + 1;
    }
    quads = extra + 20;
    rwsky_dma_open_packet(0x88000501, -(extra + 23));
    if (quads != 0)
        PUSH_PAIR((unsigned int)(quads | 0x10000000), 0);
    memset(&m, 0, 64);
    data = fx_material_plugin_data(instance->atomic);
    head.w[0] = 0;
    head.w[1] = 0;
    head.w[2] = 0x01000101;
    head.w[3] = 0x6c0403cc;
    PUSH_QUAD(&head.q);
    atomic_ltm = RwFrameGetLTM(instance->atomic->frame);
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
    *(float *)&m.flags = data[0];
    head.f[0] = ((unsigned char *)data)[4];
    head.f[1] = ((unsigned char *)data)[5];
    head.f[2] = ((unsigned char *)data)[6];
    head.f[3] = ((unsigned char *)data)[7];
    PUSH_QUAD(&head.q);
    PUSH_QUAD((BoltQuad *)&m.right);
    PUSH_QUAD((BoltQuad *)&m.up);
    PUSH_QUAD((BoltQuad *)&m.at);
    if (extra != 0) {
        bone = rw_skin_compute_bone_matrices(atomic, skin);
        PUSH_PAIR(0, ((u64)(unsigned int)((((bones << 2) & 0xff) << 16) | 0x6c0002cc) << 32) | 0x01000404);
        for (i = 0; i < bones; i++, bone += 16) {
            PUSH_QUAD((BoltQuad *)bone);
            PUSH_QUAD((BoltQuad *)(bone + 4));
            PUSH_QUAD((BoltQuad *)(bone + 8));
            PUSH_QUAD((BoltQuad *)(bone + 12));
        }
    }
    PUSH_PAIR(0, 0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    if (draw_alpha_flag || draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
    draw_gs_quad[1] &= 0xfc007fff;
    draw_gs_quad[1] |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD((BoltQuad *)draw_gs_quad);
    PUSH_PAIR(0, 0x6c0103fb01000404ULL);
    {
        float *f = (float *)dma_cursor;

        f[0] = ((unsigned char *)instance)[0x44] * 0.0039215689f;
        f[1] = ((unsigned char *)instance)[0x45] * 0.0039215689f;
        f[2] = ((unsigned char *)instance)[0x46] * 0.0039215689f;
        f[3] = ((unsigned char *)instance)[0x47] * 0.0019700117f;
        dma_cursor += 2;
    }
    PUSH_PAIR(0, 0x6c0103fc01000404ULL);
    data = *(float **)((char *)instance + 0x3c);
    PUSH_FLOATS(data[0] * 255.00002f, data[1] * 255.00002f, data[2] * 255.00002f, instance->scale);
    PUSH_PAIR(0, 0x6c0303fd01000404ULL);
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
        PUSH_PAIR(0, 0x5000000400000000ULL);
        PUSH_PAIR(0x1000000000008003ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
        PUSH_PAIR(draw_regs_c, 20);
        PUSH_PAIR(draw_regs_b, 8);
    } else if ((int)(draw_regs_a & 1)) {
        PUSH_PAIR(0, 0);
        PUSH_PAIR(0, 0);
        draw_regs_a &= ~1ULL;
        PUSH_PAIR(0, 0x5000000200000000ULL);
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
    PUSH_PAIR(((u64)buffer[2] << 32) | 0x50000000, ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000);
    PUSH_PAIR(0xf0000000, 0);
    rwsky_dma_open_packet(1, 0);
    DIntr();
    owner->uses++;
    EIntr();
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}
