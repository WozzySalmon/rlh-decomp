/* particle_upload 0x152980: for each particle of the submitted list, writes its position, colour, rotation and
 * size and a packet tag with its texture's words into the pipeline's output arrays, then closes the draw with two
 * DMA packet calls and three quadwords in the packet buffer. Returns 1. */
#include "effect.h"
#include "renderware.h"
#include "shadow.h"
#include "system.h"

int particle_upload(ParticleUpload *upload)
{
    DepthEntry *entry = particle_submitted;
    unsigned int count = (*upload->header)->count;
    float *positions = upload->positions;
    float *colours = upload->colours;
    float *shapes = upload->shapes;
    unsigned long long *packets = upload->packets;
    unsigned int i;

    if (count != 0) {
        for (i = 0; i < count; i++, entry++, packets += 2) {
            Particle *p = entry->particle;
            ParticleDef *def = p->def;
            float life = 1.0f - p->life / p->life_total;
            float colour[3];
            float alpha, rotation;
            int angle;
            int *record;

            *positions++ = p->view_position[0];
            *positions++ = p->view_position[1];
            *positions++ = p->view_position[2];
            *(unsigned int *)positions++ = p->draw_bits & 3;
            curve_vector(&def->colour_curve, life, colour);
            alpha = curve_scalar(&def->alpha_curve, life);
            *colours++ = colour[0];
            *colours++ = colour[1];
            *colours++ = colour[2];
            *colours++ = alpha;
            rotation = curve_scalar(&def->rotation_curve, life);
            angle = (int)((rotation * p->rotation_scale + p->rotation_base) * 2048.0f / 360.0f);
            *shapes++ = particle_sin_table[(angle + 512) & 0x7ff];
            *shapes++ = particle_sin_table[angle & 0x7ff];
            *shapes++ = (float)(p->size * 0.5);
            *shapes++ = (float)(p->size * 0.5);
            record = (int *)((char *)effect_system.textures[p->frames->textures[p->frame]].raster + raster_gs_offset);
            ((int *)packets)[2] = record[2];
            ((int *)packets)[3] = record[3];
            packets[0] = (def->flags & 0xc00) ? 0x8000000048ULL : 0x8000000044ULL;
        }
    }
    particle_submitted = entry;
    rwsky_dma_open_packet(0x88000501, -3);
    if (dma_cursor) {
        unsigned long long *q = dma_cursor;

        q[0] = 0x10000001ULL;
        q[1] = 0x6c0103cf01000404ULL;
        dma_cursor = q + 2;
        q[2] = 0xb02e400000000000ULL;
        q[3] = 0x0000424242412e6ULL;
        dma_cursor = q + 4;
        q[4] = 0xf0000000ULL;
        q[5] = 0;
        dma_cursor = q + 6;
        rwsky_dma_open_packet(1, 0);
    }
    return 1;
}
