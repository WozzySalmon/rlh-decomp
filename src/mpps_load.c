/* mpps_load 0x17ce20: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Loads a particle pack (the MPPS format, version 3; the port's mpps.rs): checks the magic and version, copies the
 * pack into a tracked block inside memory layer 11, sets the effect system's table counts and pointers, relocates
 * every offset in the copy into a pointer (the parameter blocks' curves and flipbooks, the emitters' curves, the
 * effects' part lists), and builds a RenderWare raster for each texture from the original buffer (8-bit ones with
 * a 1024-byte palette first). The original returns 0 on success, 3 for a null or foreign buffer and 4 for another
 * version (verified from the words). */
#include "effect.h"
#include "mem.h"
#include "level_data.h"

/* The 48-byte header of a particle pack (the port's mpps.rs; offsets verified from the loads). */
typedef struct MppsHeader {
    unsigned int magic;          /* +0x00 "MPPS" */
    int version;                 /* +0x04 3 */
    int total_size;              /* +0x08 the whole pack's bytes, textures' pixels included (verified: equals the last
                                  * pixel's end in the disc's packs; no code reads it) */
    unsigned int particle_def_count;   /* +0x0c */
    unsigned int emitter_def_count;    /* +0x10 */
    unsigned int effect_count;         /* +0x14 */
    unsigned int texture_count;        /* +0x18 */
    int particle_defs;           /* +0x1c offsets from the pack's start */
    int emitter_defs;            /* +0x20 */
    int effects;                 /* +0x24 */
    int textures;                /* +0x28 */
    int size;                    /* +0x2c the pack's size in bytes */
} MppsHeader;

int mpps_load(char *data)
{
    MppsHeader header;
    char *base;
    char *copy;
    unsigned int i;
    int size;

    if (data == 0)
        return 3;
    {
        unsigned int n = 48;   /* a named size: GCC expands memcpy of a constant 48 inline as ldl/ldr pairs,
                                  the original calls memcpy (verified from its `jal memcpy` with a2 = 48) */
        memcpy(&header, data, n);
    }
    if (header.magic != 0x5350504d)
        return 3;
    if (header.version != 3)
        return 4;
    size = header.size;
    mem_layer_push(11, 0);
    copy = mem_alloc_tracked(size);
    effect_system.mpps_data = copy;
    memcpy(copy, data, size);
    base = effect_system.mpps_data;
    /* One table's pointer then its count, table by table: this order is what gives the original's registers for the
       seven header words (a0..a3 and v0,v1,t0 in load order); counts first gives a1,a2,a3,a0,t0,v0,v1 instead. */
    effect_system.particle_defs = (ParticleDef *)(base + header.particle_defs);
    effect_system.particle_def_count = header.particle_def_count;
    effect_system.emitter_defs = (EmitterDef *)(base + header.emitter_defs);
    effect_system.emitter_def_count = header.emitter_def_count;
    effect_system.effects = (EffectDef *)(base + header.effects);
    effect_system.effect_count = header.effect_count;
    effect_system.textures = (EffectTexture *)(base + header.textures);
    effect_system.texture_count = header.texture_count;
    for (i = 0; i < effect_system.particle_def_count; i++) {
        ParticleDef *def = &effect_system.particle_defs[i];
        int j;

        mpps_relocate_offset_a((int *)&def->size_curve, (int)base);
        mpps_relocate_offset_a((int *)&def->rotation_curve, (int)base);
        mpps_relocate_offset_a((int *)&def->alpha_curve, (int)base);
        mpps_relocate_offset_c((int *)&def->colour_curve, (int)base);
        def->frame_sets = (struct FrameSet *)(base + (int)def->frame_sets);
        for (j = 0; j < def->frame_set_count; j++)
            ((FrameSet *)def->frame_sets)[j].textures = (int *)(base + (int)((FrameSet *)def->frame_sets)[j].textures);
    }
    for (i = 0; i < effect_system.emitter_def_count; i++) {
        char *emitter = (char *)effect_system.emitter_defs + i * 172;

        mpps_relocate_offset_c((int *)(emitter + 44), (int)base);
        mpps_relocate_offset_b((int *)(emitter + 64), (int)base);
        mpps_relocate_offset_b((int *)(emitter + 96), (int)base);
        mpps_relocate_offset_b((int *)(emitter + 112), (int)base);
        mpps_relocate_offset_b((int *)(emitter + 120), (int)base);
        mpps_relocate_offset_b((int *)(emitter + 128), (int)base);
        mpps_relocate_offset_a((int *)(emitter + 136), (int)base);
        mpps_relocate_offset_c((int *)(emitter + 144), (int)base);
    }
    for (i = 0; i < effect_system.effect_count; i++)
        effect_system.effects[i].parts = (EffectPart *)(base + (int)effect_system.effects[i].parts);
    for (i = 0; i < effect_system.texture_count; i++) {
        EffectTexture *texture = &effect_system.textures[i];
        char *pixels = data + texture->raster;
        RwImage *image;
        void *raster;

        image = RwImageCreate(texture->width, texture->height, texture->depth);
        image->stride = texture->width * (texture->depth >> 3);
        if (texture->depth == 8) {
            image->palette = (unsigned char *)pixels;
            image->pixels = (unsigned char *)pixels + 1024;
            raster = RwRasterCreate(texture->width, texture->height, 8, 9476);
            RwRasterLockPalette(raster, 1);
        } else {
            image->pixels = (unsigned char *)pixels;
            raster = RwRasterCreate(texture->width, texture->height, texture->depth, 1284);
        }
        RwRasterLock(raster, 0, 1);
        RwRasterSetFromImage(raster, image);
        if (texture->depth == 8)
            RwRasterUnlockPalette(raster);
        RwRasterUnlock(raster);
        RwImageDestroy(image);
        /* The record's first word becomes the raster. Stored as the pointer it is: an int store is
           another alias set, and GCC then hoists effect_system.textures out of the loop and fills the
           loop branch's delay slot with the reload, where the original reloads it at the loop head
           and puts this store in the delay slot (verified from the words). */
        *(void **)&texture->raster = raster;
    }
    mem_layer_pop(11);
    return 0;
}
