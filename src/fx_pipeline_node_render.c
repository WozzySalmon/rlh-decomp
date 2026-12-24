/* fx_pipeline_node_render 0x180930: UNCHECKED (match_check.py: NO MATCH, 38 words differ, ours 631 words, original
 * 631; the packet pointer's register across the blend registers' part, and the order of the pointer's steps in the
 * five zero words after them).
 * Draws one mesh of an effects atomic, with or without bones (the callback for a
 * whole mesh, slot 5 of the effects pipeline's node): it writes the DMA packet, then counts a use of the mesh's
 * buffer and returns 1. It is overlay_node_render with the effects material's words in place of the overlay's
 * settings (verified: every other word of the two is the same). The packet, in order (verified from the words; what
 * the words mean is inferred from the GS packet format):
 *  - the opening tag (its size counts the bones), a header quad and the material's four bytes as floats;
 *  - the atomic's matrix, its rows made square to each other, times the camera's turned over (its transpose), with
 *    the material's first float in a spare word;
 *  - for a mesh with bones, a tag and each bone's matrix;
 *  - the alpha blend and draw state words, the instance's colour, scale vector and scale (as bolt_node_render's);
 *  - the clipper's mode and its two draw tables;
 *  - the blend registers: set when the instance asks for it (+0x40), put back when they were set, else padding;
 *  - the texture, when it isn't the one already set, and a reference to the mesh's own packet. */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "packet.h"

typedef int s128 __attribute__((mode(TI)));
/* Each DEBUG_STUB() stands where a macro of RenderWare's ends (inferred: the original's instructions are never
 * moved across those places). */
int fx_pipeline_node_render(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    unsigned int bone_quads = 0;
    unsigned int bones = 0;
    RpAtomic *atomic = instance->atomic;
    void *skin = *(void **)((char *)atomic->geometry + rp_skin_geometry_offset);
    volatile PacketQuad quad;
    RwMatrix m;
    RwMatrix ortho;
    RpAtomic *object;
    RwMatrix *camera_ltm;
    RwMatrix *atomic_ltm;
    float *data;
    u128 *bone;
    int quads;
    unsigned int i;
    int mode;
    u128 word;
    u128 packed;
    u64 hi;
    u64 count, value;
    u64 address;
    char *shared;
    PacketBuffer *owner;
    int *buffer;
    unsigned int flags;
    int texture, old_texture;

    if (instance->mesh_record == (char *)instance->mesh + (instance->mesh->record_offset + 16)) {
        bones = RpSkinGetNumBones(skin);
        bone_quads = bones * 4 + 1;
    }
    quads = bone_quads + 20;
    do { rwsky_dma_open_packet(0x88000501, -(bone_quads + 23)); } while (0);
    if (quads != 0) {
        do {
            u128 out;
            u64 low;

            low = (unsigned int)(quads | 0x10000000);
            MAKE128(out, (u64)(0), low);
            PACKET_ADD(out);
        } while (0);
    }
    memset(&m, 0, 64);
    object = instance->atomic;
    data = fx_material_plugin_data(object);
    {
        quad.w[0] = 0;
        quad.w[1] = 0;
        quad.w[2] = 0x01000101;
        quad.w[3] = 0x6c0403cc;
        PACKET_COPY(&quad);
    }
    {
        RwCamera *camera = render_camera;

        atomic_ltm = RwFrameGetLTM(object->frame);
        camera_ltm = RwFrameGetLTM(camera->frame);
    }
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
    DEBUG_STUB();
    {
        quad.f[0] = ((unsigned char *)data)[4];
        quad.f[1] = ((unsigned char *)data)[5];
        quad.f[2] = ((unsigned char *)data)[6];
        quad.f[3] = ((unsigned char *)data)[7];
        PACKET_COPY(&quad);
    }
    do {
        u128 out;

        out = *(u128 *)&m.right;
        PACKET_ADD(out);
    } while (0);
    do {
        u128 out;

        out = *(u128 *)&m.up;
        PACKET_ADD(out);
    } while (0);
    do {
        u128 out;

        out = *(u128 *)&m.at;
        PACKET_ADD(out);
    } while (0);
    if (bone_quads != 0) {
        bone = (u128 *)rw_skin_compute_bone_matrices(atomic, skin);
        do {
            u128 out;
            u64 low;

            low = 0;
            MAKE128(out, (u64)(((u64)(unsigned int)((((bones << 2) & 0xff) << 16) | 0x6c0002cc) << 32) | 0x01000404), low);
            PACKET_ADD(out);
        } while (0);
        for (i = 0; i < bones; i++) {
            u128 q0, q1, q2, q3;

            do {
                q0 = bone[0];
                q1 = bone[1];
                q2 = bone[2];
                q3 = bone[3];
                do { PACKET_ADD(q0); } while (0);
                do { PACKET_ADD(q1); } while (0);
                do { PACKET_ADD(q2); } while (0);
                do { PACKET_ADD(q3); } while (0);
            } while (0);
            bone += 4;
        }
    }
    {
        hi = 0x6c0103fa01000404ULL;
        address = 0;
        MAKE128(word, hi, address);
        PACKET_ADD(word);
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
    do {
        u128 out;
        u64 high;

        high = 0x6c0103fb01000404ULL;
        MAKE128(out, high, (u64)(0));
        PACKET_ADD(out);
    } while (0);
    do {
        float x, y, z, w;
        float scale, alpha_scale;
        u128 quad;

        scale = 0.0039215689f;
        DEBUG_STUB();
        x = ((unsigned char *)instance)[0x44];
        alpha_scale = 0.0019700117f;
        y = ((unsigned char *)instance)[0x45];
        z = ((unsigned char *)instance)[0x46];
        w = ((unsigned char *)instance)[0x47];
        FLOATS_SCALED(quad, x, y, z, w, scale, alpha_scale);
        do { PACKET_ADD(quad); } while (0);
    } while (0);
    {
        u128 out;

        MAKE128(out, (u64)(0x6c0103fc01000404ULL), (u64)(0));
        PACKET_ADD(out);
    }
    DEBUG_STUB();
    do {
        float *data = *(float **)((char *)instance + 0x3c);
        float scale = 255.00002f;
        float x, y, z, w;
        u128 quad;

        x = data[0];
        y = data[1];
        z = data[2];
        w = instance->scale;
        FLOATS_SCALED_W(quad, x, y, z, w, scale);
        do { PACKET_ADD(quad); } while (0);
    } while (0);
    mode = instance->draw_flags & 7;
    {
        u64 low;

        low = 0;
        hi = 0x6c0303fd01000404ULL;
        MAKE128(packed, hi, low);
        PACKET_ADD(packed);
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
    {
        hi = ((u64)draw_word_b << 32) | draw_word_a;
        MAKE128(packed, hi, (mode));
        PACKET_ADD(packed);
    }
    do {
        if (*(int *)((char *)instance + 0x40) != 0) {
            {
                count = 0x5000000400000000ULL;
                MAKE128(packed, count, (u64)(0));
                PACKET_ADD(packed);
            }
            do {
                value = 0x1000000000008003ULL;
                count = 14;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            } while (0);
            {
                u64 low;
                u64 high;

                low = draw_regs_a;
                high = 71;
                MAKE128(packed, high, low);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = draw_regs_c;
                count = 20;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = draw_regs_b;
                count = 8;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
        } else if ((int)(draw_regs_a & 1)) {
            do {
                u128 z = 0;
                PACKET_ADD(z);
            } while (0);
            do {
                u128 z = 0;
                PACKET_ADD(z);
            } while (0);
            draw_regs_a &= ~1ULL;
            {
                u64 low;

                count = 0x5000000200000000ULL;
                low = 0;
                MAKE128(packed, count, low);
                PACKET_ADD(packed);
            }
            do {
                value = 0x1000000000008001ULL;
                count = 14;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            } while (0);
            {
                u64 low;
                u64 high;

                low = draw_regs_a;
                high = 71;
                MAKE128(packed, high, low);
                PACKET_ADD(packed);
            }
        } else {
            do {
                u128 z = 0;
                PACKET_ADD(z);
            } while (0);
            {
                u128 z = 0;
                PACKET_ADD(z);
            }
            {
                u128 z = 0;
                PACKET_ADD(z);
            }
            {
                u128 z = 0;
                PACKET_ADD(z);
            }
            do {
                u128 z = 0;
                PACKET_ADD(z);
            } while (0);
        }
    } while (0);
    do {
        flags = instance->draw_flags;
        instance->texture_index = ((flags & 0x10) >> 2) | ((flags & 8) >> 2) | ((flags & 0x20) >> 5);
    } while (0);
    shared = (char *)instance->shared_record;
    old_texture = draw_dma_ref;
    texture = (*(int **)(shared + 0x24))[instance->texture_index];
    if (old_texture != texture) {
        do {
            u128 out;
            u64 low;
            u64 high;

            low = ((u64)(unsigned int)texture << 32) | 0x50000000;
            high = 0;
            MAKE128(out, high, low);
            PACKET_ADD(out);
        } while (0);
        draw_dma_ref = texture;
    }
    owner = **(PacketBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    {
        address = ((u64)(unsigned int)buffer[2] << 32) | 0x50000000;
        MAKE128(word, (u64)(((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000), address);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    {
        address = 0xf0000000UL;
        MAKE128(word, (u64)(0), address);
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
        do { rwsky_dma_register_buffer(buffer); } while (0);
    return 1;
}
