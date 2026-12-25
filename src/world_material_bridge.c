/* world_material_bridge 0x151820: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * written with RenderWare's packet macros, its material state is pairs of floats sent as 64-bit halves, and the
 * texture filter is one block of assembly).
 * Draws one material's mesh of the world or a level model (the callback for a whole
 * mesh); a material whose name starts with "q_" is skipped (returns 1). It makes the material's texture resident,
 * sets the blend state when the raster changed, writes the DMA packet, then counts a use of the mesh's buffer and
 * returns 1. The packet, in order (verified from the words; what the words mean is inferred from the GS packet
 * format):
 *  - the opening tag and a header quad;
 *  - the ambient colour, or the marker colour (0, 1, 0, 1) while matanim_update_marker is this material's;
 *  - the material animation's state, cleared once it is sent;
 *  - the alpha blend and draw state words, the instance's colour, scale vector and scale (as bolt_node_render's);
 *  - the clipper's mode and its two draw tables;
 *  - the blend registers: set when the instance has a material (+0x40), put back when they were set, else padding;
 *  - the texture, when it isn't the one already set, and a reference to the mesh's own packet.
 * Counted as forced for its volatile scratch quad, but that is probably the original's own (inferred: the original
 * leaves an empty slot after a jump, which GCC does for a store to the stack only when it is volatile). A search of
 * about 8,000 versions without it came no closer (2026-12-25). */
#include "world.h"
#include "renderware.h"
#include "model_instance.h"
#include "model.h"
#include "matanim.h"
#include "light.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "packet.h"

/* Half a packet word: two floats, or the 64 bits they fill. */
typedef union WorldHalf {
    float f[2];
    u64 d;
} WorldHalf;

/* The material-animation state this bridge keeps, reached gp-relative, so of this file (verified: nothing else
 * reads or writes any of it). At load: the state is (0, 0, 1, 1) and the colour all zeros. */
OWN(0x40f940, WorldHalf world_bridge_state_xy);  /* pushed with the next, then cleared (role open) */
OWN(0x40f948, WorldHalf world_bridge_state_zw);
OWN(0x40f950, WorldHalf world_bridge_colour_xy); /* pushed with the next as the material's colour (role open) */
OWN(0x40f958, WorldHalf world_bridge_colour_zw);
OWN(0x40f968, int world_bridge_colour_tag);      /* with matanim_update_marker it picks the colour's two forms (role open) */

/* Each DEBUG_STUB() stands where a macro of RenderWare's ends (inferred: the original's instructions are never
 * moved across those places). */
int world_material_bridge(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    volatile PacketQuad quad;
    RpMaterial *material;
    RwRasterInfo *raster;
    int mode;
    u128 word;
    u128 packed;
    u64 hi;
    u64 count, value;
    u64 address;
    u64 tex1;
    char *shared;
    PacketBuffer *owner;
    int *buffer;
    unsigned int flags;
    int texture, old_texture;

    if (model_name_has_q_prefix(*(void **)(instance->mesh_record + 8)))
        return 1;
    if (*(RpMaterial **)((char *)instance + 0x40) != 0)
        rw_sky2_texcache_ensure_resident((*(RpMaterial **)((char *)instance + 0x40))->texture);
    do {
        material = *(RpMaterial **)((char *)instance + 0x40);
        raster = 0;
        if (material != 0)
            raster = (RwRasterInfo *)material->texture;
    } while (0);
    if ((void *)raster != draw_last_raster) {
        u64 bits;

        draw_last_raster = raster;
        draw_state_a = 0;
        if (raster != 0) {
            int format = raster->format_high & 0xf;

            draw_state_a = (format == 1) | (format == 5);
            bits = draw_state_bits | 0x10;
            draw_state_bits = bits;
            rw_sky2_texcache_select_raster(raster, 0);
        } else {
            bits = draw_state_bits & ~0x10ULL;
            draw_state_bits = bits;
        }
        if (draw_state_a)
            draw_regs_a |= 1;
        else
            draw_regs_a &= ~1ULL;
        if (material != 0) {
            tex1 = draw_regs_c & ~0x1e0ULL;
            GS_TEX1_FILTER(tex1, *(int *)((char *)material + 0x54));
            draw_regs_c = tex1;
            draw_regs_b = 0;
            {
                int wrap;

                DEBUG_STUB();
                wrap = 3;
                if (*(int *)((char *)material + 0x58) == wrap)
                    draw_regs_b = 1;
                if (*(int *)((char *)material + 0x5c) == wrap)
                    draw_regs_b |= 4;
            }
        }
    }
    rwsky_dma_open_packet(0x88000501, -21);
    do {
        u128 out;
        u64 low;
        u64 high;

        low = 0x10000012;
        high = 0;
        MAKE128(out, high, low);
        PACKET_ADD(out);
    } while (0);
    {
        quad.w[0] = 0;
        quad.w[1] = 0;
        quad.w[2] = 0x01000101;
        quad.w[3] = 0x6c0203ce;
        PACKET_COPY(&quad);
    }
    if (world_bridge_colour_tag != 0 && matanim_update_marker == world_bridge_colour_tag) {
        world_bridge_colour_xy.f[0] = 0.0f;
        world_bridge_colour_xy.f[1] = 1.0f;
        world_bridge_colour_zw.f[0] = 0.0f;
        world_bridge_colour_zw.f[1] = 1.0f;
    } else {
        world_bridge_colour_zw.f[1] = 0.0f;
        world_bridge_colour_xy.f[0] = room_ambient_colour[0];
        world_bridge_colour_xy.f[1] = room_ambient_colour[1];
        world_bridge_colour_zw.f[0] = room_ambient_colour[2];
    }
    do {
        u128 out;
        u64 low;

        low = world_bridge_colour_xy.d;
        MAKE128(out, (u64)(world_bridge_colour_zw.d), low);
        PACKET_ADD(out);
    } while (0);
    {
        float zero = 0.0f;
        u64 low;
        u64 high;
        u128 out;

        low = world_bridge_state_xy.d;
        world_bridge_state_xy.f[1] = zero;
        world_bridge_state_xy.f[0] = zero;
        DEBUG_STUB();
        high = world_bridge_state_zw.d;
        MAKE128(out, high, low);
        PACKET_ADD(out);
    }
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
    {
        unsigned int *gs_word = &draw_gs_quad[1];

        *gs_word &= 0xfc007fff;
        *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
        PACKET_COPY(gs_word - 1);
    }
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
    {
        u128 out;
        u64 high;

        high = 0x6c0103fc01000404ULL;
        MAKE128(out, high, (u64)(0));
        PACKET_ADD(out);
    }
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
    if (*(int *)((char *)instance + 0x40) != 0) {
        {
            count = 0x5000000400000000ULL;
            MAKE128(packed, count, (u64)(0));
            PACKET_ADD(packed);
        }
        DEBUG_STUB();
        {
            value = 0x1000000000008003ULL;
            count = 14;
            MAKE128(packed, count, value);
            PACKET_ADD(packed);
        }
        DEBUG_STUB();
        {
            value = draw_regs_a;
            count = 71;
            MAKE128(packed, count, value);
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
        PACKET_ZERO();
        PACKET_ZERO();
        draw_regs_a &= ~1ULL;
        {
            count = 0x5000000200000000ULL;
            MAKE128(packed, count, (u64)(0));
            PACKET_ADD(packed);
        }
        DEBUG_STUB();
        {
            value = 0x1000000000008001ULL;
            count = 14;
            MAKE128(packed, count, value);
            PACKET_ADD(packed);
        }
        DEBUG_STUB();
        {
            value = draw_regs_a;
            count = 71;
            MAKE128(packed, count, value);
            PACKET_ADD(packed);
        }
        DEBUG_STUB();
    } else {
        PACKET_ZERO();
        PACKET_ZERO();
        PACKET_ZERO();
        PACKET_ZERO();
        PACKET_ZERO();
    }
    do {
        flags = instance->draw_flags;
        instance->texture_index = ((flags & 0x10) >> 2) | ((flags & 8) >> 2) | ((flags & 0x20) >> 5);
    } while (0);
    shared = (char *)instance->shared_record;
    old_texture = draw_dma_ref;
    texture = (*(int **)(shared + 0x24))[instance->texture_index];
    if (old_texture != texture) {
        {
            u128 out;
            u64 low;

            low = ((u64)(unsigned int)texture << 32) | 0x50000000;
            MAKE128(out, (u64)(0), low);
            PACKET_ADD(out);
        }
        DEBUG_STUB();
        draw_dma_ref = texture;
    }
    owner = **(PacketBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    {
        u64 high;

        address = ((u64)(unsigned int)buffer[2] << 32) | 0x50000000;
        high = ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000;
        MAKE128(word, high, address);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    {
        u64 high;

        address = 0xf0000000UL;
        high = 0;
        MAKE128(word, high, address);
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
