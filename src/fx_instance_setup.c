/* fx_instance_setup 0x17f518: UNCHECKED (match_check.py: NO MATCH, 246 words differ, ours 234 words, original 248; the register allocation differs from the first instruction (the original keeps the instance in s2, the atomic in s3), and the original reloads fields ours keeps in registers: it reads the instance and the RenderWare records through one word type, so GCC cannot assume its stores leave them alone (a word-typed rewrite did not close it either)). The effects pipeline's per-atomic instance callback: model_instance_setup's body, preceded by RwRenderStateSet(1, the capture raster) and RwRenderStateSet(9, 2) and without the world-lights call (verified from the words, the common part by comparison with model_instance_setup). Returns 1. */
#include "model_instance.h"
#include "light.h"
#include "door.h"
#include "renderware.h"

int fx_instance_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry = atomic->geometry;
    MeshHeader *mesh;
    MeshInstanceData *data;
    unsigned int flags, packed, cached;
    void **slot;
    float *sphere, *plane;
    char *camera;
    int visible, i;

    RwRenderStateSet(1, capture_get_raster());
    RwRenderStateSet(9, 2);
    instance->mesh = geometry->mesh;
    if (geometry->morph_count != 1)
        slot = rwsky_mesh_instance_cache_ensure_size((char *)atomic + atomic_instance_offset, geometry->mesh->count);
    else
        slot = rwsky_mesh_instance_cache_ensure_size((char *)geometry + geometry_instance_offset, geometry->mesh->count);
    instance->cache = *slot;
    geometry = atomic->geometry;
    instance->morph_count = geometry->morph_count;
    if (geometry->morph_count >= 2)
        instance->scale = atomic->scale_a * atomic->scale_b;
    if (!(geometry->flags & 0x01000000)) {
        mesh = instance->mesh;
        flags = instance->flags & ~1u;
        packed = mesh->word6 | ((geometry->flags & 0x9f) << 16) | ((geometry->morph_count & 0xff) << 24);
        instance->packed = packed;
        instance->flags = flags;
        if (instance->cache->data) {
            data = instance->cache->data;
            cached = data->packed;
            if (packed != cached) {
                if (((packed >> 16) & 0xff) != ((cached >> 16) & 0xff))
                    instance->flags = flags | 8;
                else if ((packed >> 24) != (cached >> 24))
                    instance->flags = flags | 8;
                else
                    instance->flags = flags | 4;
            }
            if (geometry->lock_flags) {
                if (geometry->lock_flags & 1)
                    instance->flags |= 8;
                else
                    instance->flags |= 2 | (geometry->lock_flags << 3);
            }
            if (atomic->instance_flags & 1) {
                if (data->instance_b != atomic->instance_b)
                    instance->flags |= 4;
                else if (data->instance_a != atomic->instance_a)
                    instance->flags |= 4;
            }
        }
    }
    geometry->lock_flags = 0;
    atomic->instance_flags &= ~1u;

    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), render_camera + 0x20);
    visible = 2;
    sphere = rw_bounding_sphere_world(atomic);
    camera = render_camera + camera_frustum_offset;
    plane = (float *)(camera + 0x60);
    for (i = 0; i < 6; i++, plane += 5) {
        if (-sphere[3] < sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3]) {
            visible = 1;
            break;
        }
    }

    flags = *(unsigned int *)instance->mesh;
    if (flags & 1) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if ((flags & 0xff) == 0 || (flags & 2)) {
        instance->draw_type = 3;
        instance->draw_flags = instance_base_draw_flags | 4;
    } else if (flags & 0x10) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if (flags & 8) {
        instance->draw_type = 2;
        instance->draw_flags = instance_base_draw_flags | 0x10;
    } else {
        instance->draw_type = 1;
        instance->draw_flags = instance_base_draw_flags | 0x14;
    }
    if (visible != 2)
        instance->draw_flags |= 2;
    instance->bit6 = ((int)atomic->geometry->flags >> 6) & 1;
    return 1;
}
