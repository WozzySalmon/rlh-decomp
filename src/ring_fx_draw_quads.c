/* ring_fx_draw_quads 0x1d1b70: UNCHECKED (match_check.py: NO MATCH, 220 words differ, ours 194 words, original 224; the logic and calls are the original's, but the original reaches each vertex's colour bytes and uvs through its own address registers, which no spelling tried reproduced). draws one ring-effect slot, a small quad (triangle strip) per particle, red fading with the slot's progress. The first call fills the four vertices' uvs (a quarter-texture corner) and clears the pending flag. Every call sets the red byte of all four vertices to red_start - (int)(progress * red_rate), the other colour bytes 0 and alpha 255, sets the render states (7, 6, 8, 12, 10, 11, 9 and texture 1 from bitmap slot 1, warning when that is missing), then for each particle places the quad around origin + particle offset (y raised 0.1) with half-size progress * progress * fade * particle size along x and z, and draws it when the immediate-mode transform accepts it; it ends with render state 6 set to 1. Verified from the words; the state numbers' meanings are open. */
#include "screenfx.h"
#include "bitmap.h"
#include "renderware.h"
#include "system.h"

OWN(0x41067c, int ring_fx_vertices_pending);   /* 1 until the vertices' uvs are filled (verified) */
OWN(0x410680, int ring_fx_red_start);          /* the red byte at progress 0 (value 120; inferred from the initial data) */
OWN(0x410684, float ring_fx_red_rate);         /* red lost by progress 1 (value 100.0; inferred) */

void ring_fx_draw_quads(RingFx *slot)
{
    int i, red;
    RwV3d centre, corner;
    float half;
    RingFxParticle *p;

    if (ring_fx_vertices_pending) {
        ring_fx_vertices[0].colour[0] = 192;
        ring_fx_vertices[0].colour[1] = 0;
        ring_fx_vertices[0].colour[2] = 0;
        ring_fx_vertices[0].colour[3] = 255;
        ring_fx_vertices[0].u = 0.0f;
        ring_fx_vertices[0].v = 0.0f;
        ring_fx_vertices[1].colour[0] = 192;
        ring_fx_vertices[1].colour[1] = 0;
        ring_fx_vertices[1].colour[2] = 0;
        ring_fx_vertices[1].colour[3] = 255;
        ring_fx_vertices[1].u = 0.25f;
        ring_fx_vertices[1].v = 0.0f;
        ring_fx_vertices[2].colour[0] = 192;
        ring_fx_vertices[2].colour[1] = 0;
        ring_fx_vertices[2].colour[2] = 0;
        ring_fx_vertices[2].colour[3] = 255;
        ring_fx_vertices[2].u = 0.25f;
        ring_fx_vertices[2].v = 0.25f;
        ring_fx_vertices[3].colour[0] = 192;
        ring_fx_vertices[3].colour[1] = 0;
        ring_fx_vertices[3].colour[2] = 0;
        ring_fx_vertices[3].colour[3] = 255;
        ring_fx_vertices[3].u = 0.0f;
        ring_fx_vertices[3].v = 0.25f;
        ring_fx_vertices_pending = 0;
    }
    red = ring_fx_red_start - (int)(slot->v.progress * ring_fx_red_rate);
    ring_fx_vertices[0].colour[0] = red;
    ring_fx_vertices[0].colour[1] = 0;
    ring_fx_vertices[0].colour[2] = 0;
    ring_fx_vertices[0].colour[3] = 255;
    ring_fx_vertices[1].colour[0] = red;
    ring_fx_vertices[1].colour[1] = 0;
    ring_fx_vertices[1].colour[2] = 0;
    ring_fx_vertices[1].colour[3] = 255;
    ring_fx_vertices[2].colour[0] = red;
    ring_fx_vertices[2].colour[1] = 0;
    ring_fx_vertices[2].colour[2] = 0;
    ring_fx_vertices[2].colour[3] = 255;
    ring_fx_vertices[3].colour[0] = red;
    ring_fx_vertices[3].colour[1] = 0;
    ring_fx_vertices[3].colour[2] = 0;
    ring_fx_vertices[3].colour[3] = 255;
    RwRenderStateSet(7, 1);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(12, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(9, 2);
    if (bitmap_slots[1])
        RwRenderStateSet(1, *(int *)bitmap_slots[1]);
    else
        debug_printf("Warning!  Particles drawn without TEXTURE_PARTICLE_FX loaded.\n");
    for (i = 0; i < slot->v.count; i++) {
        p = &slot->v.particles[i];
        half = slot->v.progress * slot->v.progress * slot->v.fade * p->size;
        centre.x = slot->v.origin[0] + p->x;
        centre.y = slot->v.origin[1] + 0.1f;
        centre.z = slot->v.origin[2] + p->z;
        corner.x = centre.x - half;
        corner.y = centre.y;
        corner.z = centre.z;
        ring_fx_vertices[0].position = corner;
        corner.x = centre.x;
        corner.y = centre.y;
        corner.z = centre.z;
        ring_fx_vertices[1].position = corner;
        corner.x = centre.x;
        corner.y = centre.y;
        corner.z = centre.z - half;
        ring_fx_vertices[2].position = corner;
        corner.x = centre.x - half;
        corner.y = centre.y;
        corner.z = centre.z - half;
        ring_fx_vertices[3].position = corner;
        if (rw_im3d_transform((Im3DVertex *)ring_fx_vertices, 4, 0, 1)) {
            RwIm3DRenderPrimitive(5);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(6, 1);
}
