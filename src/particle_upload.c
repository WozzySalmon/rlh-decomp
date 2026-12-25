/* particle_upload 0x152980: byte for byte the original's (match_check.py: MATCH, 2026-11-19).
 * For each particle of the submitted list, writes its position, colour, rotation and size and a packet tag with its
 * texture's words into the pipeline's output arrays, then closes the draw with two DMA packet calls and three
 * quadwords in the packet buffer. Returns 1 (verified: disassembly).
 *
 * What the match needed (each verified by match_check):
 * - particle_submitted is this file's own gp-relative global (OWN), as in particle_pipeline_submit.c: probably one
 *   original file (inferred).
 * - The flip bits as unsigned int bit-fields of an 8-aligned Particle (effect.h): the original's 64-bit ld at +0x50.
 * - The two raster words written through a volatile pointer: a volatile access between an instruction and a branch
 * stops GCC filling the branch's delay slot from before it, and the original's slot there is a nop. It is the stores
 * that must be volatile, not the reads (verified: each tried alone), so the packet memory was probably declared so in
 * the original (inferred).
 * - The packet words built in do { } while (0) blocks, as RenderWare's own macros are (MACRO_START/MACRO_STOP;
 *   inferred): GCC aligns the first label inside a loop to 8 bytes, which gives the original's nop before the return.
 * - The halves of each quadword in variables of the enclosing block, the low half set first. */
#include "effect.h"
#include "renderware.h"
#include "shadow.h"
#include "system.h"

/* 128-bit packet words (the game's own pcpyld macro; see gs_push_alpha_1). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(lo))
/* One quadword on the packet at dma_cursor: high half h, low half l (uses the caller's lo, hi and w). */
#define ADDTOPKT(h, l) do { lo = (l); hi = (h); MAKE128(w, hi, lo); *((u128 *)dma_cursor)++ = w; } while (0)

OWN(0x40f974, DepthEntry *particle_submitted);

int particle_upload(ParticleUpload *upload)
{
    DepthEntry *entry = particle_submitted;
    ParticleCount *header = *upload->header;
    float *positions = upload->positions;
    float *colours = upload->colours;
    float *shapes = upload->shapes;
    unsigned long long *packets = upload->packets;
    unsigned int i = 0;

    if (header->count != 0) {
        do {
            Particle *p = entry->particle;
            ParticleDef *def = p->def;
            float life;
            float colour[3];
            float alpha, rotation, cosine, sine;
            int angle;
            int *record;
            EffectTexture *texture;

            *positions++ = p->view_position[0];
            *positions++ = p->view_position[1];
            *positions++ = p->view_position[2];
            {   /* the fourth word: the flip bits (the pointer steps before life is computed, as the original's) */
                unsigned int *bits = (unsigned int *)positions++;
                life = 1.0f - p->life / p->life_total;
                *bits = p->flip_v << 1 | p->flip_u;
            }
            curve_vector(&def->colour_curve, life, colour);
            alpha = curve_scalar(&def->alpha_curve, life);
            *colours++ = colour[0];
            *colours++ = colour[1];
            *colours++ = colour[2];
            *colours++ = alpha;
            rotation = curve_scalar(&def->rotation_curve, life);
            angle = (int)((rotation * p->rotation_scale + p->rotation_base) * 2048.0f / 360.0f);
            cosine = particle_sin_table[(angle + 512) & 0x7ff];
            sine = particle_sin_table[angle & 0x7ff];
            *shapes++ = cosine;
            *shapes++ = sine;
            *shapes++ = (float)(p->size * 0.5);
            *shapes++ = (float)(p->size * 0.5);
            texture = &effect_system.textures[p->frames->textures[p->frame]];
            record = (int *)((char *)texture->raster + raster_gs_offset);
            ((volatile int *)packets)[2] = record[2];
            ((volatile int *)packets)[3] = record[3];
            if ((def->flags & 0xc00) == 0)
                packets[0] = 0x8000000044ULL;
            else
                packets[0] = 0x8000000048ULL;
            packets += 2;
            entry++;
        } while (++i < header->count);
    }
    particle_submitted = entry;
    rwsky_dma_open_packet(0x88000501, -3);
    if (dma_cursor) {
        unsigned long lo, hi;
        u128 w;

        ADDTOPKT(0x6c0103cf01000404ULL, 0x10000001ULL);
        ADDTOPKT(0x0000424242412e6ULL, 0xb02e400000000000ULL);
        ADDTOPKT(0ULL, 0xf0000000ULL);
        rwsky_dma_open_packet(1, 0);
    }
    return 1;
}
