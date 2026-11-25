/* ring_fx_draw_quads 0x1d1b70: byte for byte the original's (match_check.py: MATCH).
 * Draws one ring-effect slot, a small quad (triangle strip) per particle, red fading with the slot's progress.
 * The first call fills the four vertices' uvs (a quarter-texture corner) and clears the pending flag. Every
 * call sets the red byte of all four vertices to red_start - (int)(progress * red_rate), the other colour
 * bytes 0 and alpha 255, sets the render states (flat shading, depth test off and depth write on, vertex alpha
 * off, the source and destination blends, linear filtering and texture 1 from bitmap slot 1, warning when that
 * is missing), then for each particle places the quad around origin + particle offset (y raised 0.1) with
 * half-size progress * progress * fade * particle size along x and z, and draws it when the immediate-mode
 * transform accepts it; it ends with depth testing on (verified from the words). */
#include "screenfx.h"
#include "bitmap.h"
#include "renderware.h"
#include "system.h"

OWN(0x41067c, int ring_fx_vertices_pending);   /* 1 until the vertices' uvs are filled (verified) */
OWN(0x410680, int ring_fx_red_start);          /* red byte at progress 0 (value 120; inferred from initial data) */
OWN(0x410684, float ring_fx_red_rate);         /* red lost by progress 1 (value 100.0; inferred) */

/* nudge: RenderWare's RwIm3DVertexSetRGBA and RwIm3DVertexSetPos do/while(0) macro shapes keep each vertex's
 * address setup separate and reload centre for each corner. */
#define SET_RGBA(vert, r, g, b, a) do { \
    unsigned char *_c = (vert)->colour; \
    _c[0] = (r); \
    _c[1] = (g); \
    _c[2] = (b); \
    _c[3] = (a); \
} while (0)

#define SET_POS(vert, _x, _y, _z) do { \
    corner.x = (_x); \
    corner.y = (_y); \
    corner.z = (_z); \
    (vert)->position = corner; \
} while (0)

void ring_fx_draw_quads(RingFx *slot)
{
    int i, red;
    RwV3d centre, corner;
    float half;

    if (ring_fx_vertices_pending) {
        SET_RGBA(&ring_fx_vertices[0], 192, 0, 0, 255);
        (&ring_fx_vertices[0])->u = 0.0f;
        (&ring_fx_vertices[0])->v = 0.0f;
        SET_RGBA(&ring_fx_vertices[1], 192, 0, 0, 255);
        (&ring_fx_vertices[1])->u = 0.25f;
        (&ring_fx_vertices[1])->v = 0.0f;
        SET_RGBA(&ring_fx_vertices[2], 192, 0, 0, 255);
        (&ring_fx_vertices[2])->u = 0.25f;
        (&ring_fx_vertices[2])->v = 0.25f;
        SET_RGBA(&ring_fx_vertices[3], 192, 0, 0, 255);
        (&ring_fx_vertices[3])->u = 0.0f;
        (&ring_fx_vertices[3])->v = 0.25f;
        ring_fx_vertices_pending = 0;
    }
    red = ring_fx_red_start - (int)(slot->v.progress * ring_fx_red_rate);
    SET_RGBA(&ring_fx_vertices[0], red, 0, 0, 255);
    SET_RGBA(&ring_fx_vertices[1], red, 0, 0, 255);
    SET_RGBA(&ring_fx_vertices[2], red, 0, 0, 255);
    SET_RGBA(&ring_fx_vertices[3], red, 0, 0, 255);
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
        RingFxParticle *p = (RingFxParticle *)slot + i;

        half = slot->v.progress * slot->v.progress * slot->v.fade * p[1].size;
        centre.x = slot->v.origin[0] + p[1].x;
        centre.z = slot->v.origin[2] + p[1].z;
        centre.y = slot->v.origin[1] + 0.1f;
        SET_POS(&ring_fx_vertices[0], centre.x - half, centre.y, centre.z);
        SET_POS(&ring_fx_vertices[1], centre.x, centre.y, centre.z);
        SET_POS(&ring_fx_vertices[2], centre.x, centre.y, centre.z - half);
        SET_POS(&ring_fx_vertices[3], centre.x - half, centre.y, centre.z - half);
        if (rw_im3d_transform((Im3DVertex *)ring_fx_vertices, 4, 0, 1)) {
            RwIm3DRenderPrimitive(5);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}
