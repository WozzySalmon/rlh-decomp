/* ring_fx_draw_quads 0x1d1b70: UNCHECKED (match_check.py: NO MATCH, 177 words differ, ours 224 words, original
 * 224; the instruction count is the original's and every call, constant and store is there, but the four vertices'
 * colour bytes go through one array base with offsets where the original gives each vertex's colour pointer its
 * own %hi, so the init block's register allocation and store order differ, and the loop reaches the vertex
 * addresses from one base instead of four).
 * draws one ring-effect slot, a small quad (triangle strip) per particle, red fading with the slot's progress. The
 * first call fills the four vertices' uvs (a quarter-texture corner) and clears the pending flag. Every call sets
 * the red byte of all four vertices to red_start - (int)(progress * red_rate), the other colour bytes 0 and alpha
 * 255, sets the render states (flat shading, depth test off and depth write on, vertex alpha off, the source
 * and destination blends, linear filtering and texture 1 from bitmap slot 1, warning when that is missing),
 * then for each particle places the quad around origin + particle offset (y raised 0.1) with half-size
 * progress * progress * fade * particle size along x and z, and draws it when the immediate-mode transform
 * accepts it; it ends with depth testing on (verified from the words). The
 * colour bytes are written through a `colour` pointer per vertex (that is what makes the original build each
 * vertex's colour address: verified against its words), the uvs and positions through the vertex array; in the
 * per-particle loop the vertices are indexed directly (a particle pointer local made GCC strength-reduce the loop)
 * and the second to fourth corner vectors are assigned from `centre` as a whole struct, as the original copies
 * them. */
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
    unsigned char *c;
    float half;

    if (ring_fx_vertices_pending) {
        c = ring_fx_vertices[0].colour;
        c[0] = 192;
        c[1] = 0;
        c[2] = 0;
        c[3] = 255;
        ring_fx_vertices[0].u = 0.0f;
        ring_fx_vertices[0].v = 0.0f;
        c = ring_fx_vertices[1].colour;
        c[0] = 192;
        c[1] = 0;
        c[2] = 0;
        c[3] = 255;
        ring_fx_vertices[1].u = 0.25f;
        ring_fx_vertices[1].v = 0.0f;
        c = ring_fx_vertices[2].colour;
        c[0] = 192;
        c[1] = 0;
        c[2] = 0;
        c[3] = 255;
        ring_fx_vertices[2].u = 0.25f;
        ring_fx_vertices[2].v = 0.25f;
        c = ring_fx_vertices[3].colour;
        c[0] = 192;
        c[1] = 0;
        c[2] = 0;
        c[3] = 255;
        ring_fx_vertices[3].u = 0.0f;
        ring_fx_vertices[3].v = 0.25f;
        ring_fx_vertices_pending = 0;
    }
    red = ring_fx_red_start - (int)(slot->v.progress * ring_fx_red_rate);
    c = ring_fx_vertices[0].colour;
    c[0] = red;
    c[1] = 0;
    c[2] = 0;
    c[3] = 255;
    c = ring_fx_vertices[1].colour;
    c[0] = red;
    c[1] = 0;
    c[2] = 0;
    c[3] = 255;
    c = ring_fx_vertices[2].colour;
    c[0] = red;
    c[1] = 0;
    c[2] = 0;
    c[3] = 255;
    c = ring_fx_vertices[3].colour;
    c[0] = red;
    c[1] = 0;
    c[2] = 0;
    c[3] = 255;
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    if (bitmap_slots[1])
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int *)bitmap_slots[1]);
    else
        debug_printf("Warning!  Particles drawn without TEXTURE_PARTICLE_FX loaded.\n");
    for (i = 0; i < slot->v.count; i++) {
        half = slot->v.progress * slot->v.progress * slot->v.fade * slot->v.particles[i].size;
        centre.x = slot->v.origin[0] + slot->v.particles[i].x;
        centre.y = slot->v.origin[1] + 0.1f;
        centre.z = slot->v.origin[2] + slot->v.particles[i].z;
        corner.x = centre.x - half;
        corner.y = centre.y;
        corner.z = centre.z;
        ring_fx_vertices[0].position = corner;
        corner = centre;
        ring_fx_vertices[1].position = corner;
        corner = centre;
        corner.z = centre.z - half;
        ring_fx_vertices[2].position = corner;
        corner = centre;
        corner.x = centre.x - half;
        corner.z = centre.z - half;
        ring_fx_vertices[3].position = corner;
        if (rw_im3d_transform((Im3DVertex *)ring_fx_vertices, 4, 0, 1)) {
            RwIm3DRenderPrimitive(5);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}
