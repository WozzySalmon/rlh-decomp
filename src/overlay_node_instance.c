/* overlay_node_instance 0x183f40: instance callback of the overlay pipeline: sets the capture raster and render
 * state 9, finds the mesh's cached data (as model_instance_setup does) and notes what changed since the last draw,
 * builds the draw flags and type from the mesh header and a frustum test of the atomic's sphere, then writes the
 * VU constants; returns 0 for a mesh with no parts, else 1. (Unlike model_instance_setup it does not clear the
 * geometry's lock flags or the atomic's instance flag, and applies no world lights.) */
#include "overlay.h"
#include "renderware.h"
#include "door.h"

int overlay_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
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

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    geometry = atomic->geometry;
    instance->mesh = geometry->mesh;
    if (geometry->morph_count != 1)
        slot = rwsky_mesh_instance_cache_ensure_size((char *)atomic + atomic_instance_offset, geometry->mesh->count);
    else
        slot = rwsky_mesh_instance_cache_ensure_size((char *)geometry + geometry_instance_offset, geometry->mesh->count);
    instance->cache = *slot;
    if (instance->mesh->count == 0)
        return 0;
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
    overlay_write_vu_constants();
    return 1;
}
