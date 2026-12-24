/* bolt_node_render 0x1851a0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the colour's
 * packing asm isn't volatile, each arm stores the draw state, and the low and high halves go to MAKE128 in
 * RenderWare's order).
 * Draws one bolt: the render callback of the bolt's pipeline node (slot 5). It writes the
 * bolt's DMA packet, then counts a use of its buffer and returns 1. The packet, in order (verified from the words;
 * what the words mean is inferred from the GS packet format):
 *  - the opening tag and two header quads;
 *  - the camera's view window, with the word at 0x4100c0 (its role is open);
 *  - the alpha blend and draw state words, with the instance's alpha forced to 254;
 *  - the instance's colour scaled to 0..1 (its alpha to 0..0.5), then its scale vector and scale;
 *  - bolt_node_write_draw_params' own words;
 *  - the texture, when it isn't the one already set, and a reference to the bolt's own packet. */
#include "bolt.h"
#include "renderware.h"
#include "model_instance.h"
#include "system.h"
#include "shadow.h"
#include "packet.h"

/* The word the packet's view-window quad carries beside the camera's window (0x4100c0, reached gp-relative only
 * here: this file's own data; what it is is open). */
OWN(0x4100c0, unsigned int bolt_object_word);

/* Each DEBUG_STUB() stands where a macro of RenderWare's ends (inferred: the original's instructions are never
 * moved across those places). */
int bolt_node_render(struct ModelInstance *instance)
{
    PacketQuad quad;
    char *shared;
    PacketBuffer *owner;
    int *buffer;
    unsigned int flags;
    int texture, old_texture;

    do { rwsky_dma_open_packet(0x88000501, -16); } while (0);
    do {
        u128 tag;
        u64 low, zero;

        low = 0x1000000d;
        zero = 0;
        MAKE128(tag, zero, low);
        PACKET_ADD(tag);
    } while (0);
    {
        u64 tag = 0x10000002;

        quad.w[2] = 0x1000404;
        quad.d[0] = tag;
        quad.w[3] = 0x6c0203ce;
        PACKET_COPY(&quad);
    }
    {
        quad.d[1] = 0x414141414141ULL;
        quad.d[0] = 0xc026400000000000ULL;
        PACKET_COPY(&quad);
    }
    {
        RwCamera *camera = render_camera;
        unsigned int object = bolt_object_word;

        quad.f[0] = camera->view_window_x;
        quad.f[1] = camera->view_window_y;
        quad.w[2] = 0;
        do { quad.w[3] = object; } while (0);
        PACKET_COPY(&quad);
    }

    ((unsigned char *)instance)[0x47] = 254;
    PACKET_TAG(0x6c0103fa01000404ULL);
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

    PACKET_TAG(0x6c0103fc01000404ULL);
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

    bolt_node_write_draw_params(instance);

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
            u64 low, zero;

            low = ((u64)(unsigned int)texture << 32) | 0x50000000;
            zero = 0;
            MAKE128(tag, zero, low);
            PACKET_ADD(tag);
        }
        DEBUG_STUB();
        draw_dma_ref = texture;
    }

    owner = **(PacketBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    {
        u128 word;
        u64 high, low, zero = 0;

        low = ((u64)(unsigned int)buffer[2] << 32) | 0x50000000;
        high = ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000;
        MAKE128(word, high, low);
        PACKET_ADD(word);
        DEBUG_STUB();
        low = 0xf0000000UL;
        high = zero;
        MAKE128(word, high, low);
        PACKET_ADD(word);
    }
    do { rwsky_dma_open_packet(1, 0); } while (0);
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
