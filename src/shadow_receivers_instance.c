/* shadow_receivers_instance 0x155080: instance callback of the projected shadow's pipeline: selects the third
 * shadow target's raster, copies the gathered triangles' positions (9 floats each, from 0x30-byte records) into
 * the instance's vertex buffer, then writes the DMA packet that uploads the projection matrix, the caster's
 * position, `at` and the strength (0x200 while shadow_strength_fixed); returns 1. */
#include "shadow.h"

int shadow_receivers_instance(ShadowInstance *instance)
{
    ShadowInstanceData *data = instance->data;
    float *out = instance->vertices;
    unsigned int triangles;
    unsigned int i;
    unsigned long long *p;
    unsigned long long *q;

    rw_sky2_texcache_select_raster(shadow_state.target_c, 0);
    triangles = data->counts->count / 3;
    for (i = 0; i < triangles; i++) {
        ShadowTriangle *t = &shadow_triangles[i];
        int k;

        for (k = 0; k < 9; k++)
            *out++ = t->position[k];
    }
    rwsky_dma_open_packet(0x88000501, -8);
    p = dma_cursor;
    if (p == 0)
        return 1;
    p[0] = 0x10000006;
    p[1] = 0x6c0603ca01000404ULL;
    q = (unsigned long long *)&shadow_state.projection;
    p[2] = q[0]; p[3] = q[1];
    p[4] = q[2]; p[5] = q[3];
    p[6] = q[4]; p[7] = q[5];
    p[8] = q[6]; p[9] = q[7];
    q = (unsigned long long *)&shadow_state.caster_position;
    p[10] = q[0]; p[11] = q[1];
    dma_cursor = p + 12;
    shadow_upload.at = shadow_state.look_at;
    if (shadow_strength_fixed)
        shadow_upload.strength = 0x200;
    else
        shadow_upload.strength = shadow_state.strength;
    q = (unsigned long long *)&shadow_upload;
    p[12] = q[0]; p[13] = q[1];
    p[14] = 0xf0000000ULL;
    p[15] = 0;
    dma_cursor = p + 16;
    rwsky_dma_open_packet(1, 0);
    return 1;
}
