/* fx_pipeline_node_instance 0x1804e8: UNCHECKED (match_check.py: NO MATCH, 170 words differ, ours 241 words,
 * original 242; the flow, the frame (112) and nearly every instruction are the original's, but the original's
 * cache-lookup if/else is laid out differently (its atomic arm is placed after the early `return 0` and jumps back
 * to the shared call, ours before the call), the registers of the temporaries rotate from there, and ours is one
 * word short).
 * Instance callback of the effects pipeline (callback slot 1 of the PS2 "all" node): as overlay_node_instance (and model_instance_setup) without the VU constants, the lights and the clearing of the lock flags. Sets the capture raster and render state 9; finds the mesh's cached data; notes what changed since the last draw; multiplies the atomic's world matrix by the camera's view matrix into *matrix_out; builds the draw flags and type from the mesh header and a frustum test of the atomic's sphere. Returns 0 for a mesh with no parts, else 1 (verified from the words; roles inferred). */
#include "overlay.h"
#include "renderware.h"
#include "door.h"

int fx_pipeline_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry;
    unsigned int flags, packed, cached;
    char *entry;
    float *sphere, *plane;
    char *info;
    RwMatrix *view;
    char *camera;
    int visible;
    int *visible_out;
    unsigned int i;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    instance->mesh = *(MeshHeader **)((char *)atomic->geometry + 0x60);
    if (atomic->geometry->morph_count != 1)
        instance->cache = *rwsky_mesh_instance_cache_ensure_size((char *)atomic + atomic_instance_offset, (*(MeshHeader **)((char *)atomic->geometry + 0x60))->count);
    else
        instance->cache = *rwsky_mesh_instance_cache_ensure_size((char *)atomic->geometry + geometry_instance_offset, (*(MeshHeader **)((char *)atomic->geometry + 0x60))->count);
    if (instance->mesh->count == 0)
        return 0;
    geometry = atomic->geometry;
    instance->morph_count = geometry->morph_count;
    if (geometry->morph_count >= 2) {
        char *scales = (char *)atomic + 76;

        instance->scale = *(float *)(scales + 12) * *(float *)(scales + 16);
    }
    if (!(geometry->flags & 0x01000000)) {
        info = (char *)atomic + 76;
        flags = (int)instance->flags & -2;
        packed = instance->mesh->word6 | (((unsigned char)geometry->flags & 0x9f) << 16) | ((unsigned char)geometry->morph_count << 24);
        instance->packed = packed;
        instance->flags = flags;
        if (instance->cache->data) {
            entry = (char *)instance->cache->data + 24;
            cached = *(unsigned int *)(entry + 16);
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
            if (*(unsigned int *)info & 1) {
                if (*(int *)(entry + 40) != *(short *)(info + 6))
                    instance->flags |= 4;
                else if (*(int *)(entry + 36) != *(short *)(info + 4))
                    instance->flags |= 4;
            }
        }
    }

    view = (RwMatrix *)(render_camera + 0x20);
    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
    visible_out = &visible;
    visible = 2;
    sphere = rw_bounding_sphere_world(atomic);
    camera = render_camera + camera_frustum_offset;
    plane = (float *)(camera + 0x60);
    for (i = 6; i--; plane += 5) {
        if (-sphere[3] < sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3]) {
            *visible_out = 1;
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
