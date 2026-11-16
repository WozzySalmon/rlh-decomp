/* fx_instance_setup 0x17f518: UNCHECKED (match_check.py: NO MATCH, 235 words differ, ours 244 words, original 248;
 * the
   frame (112 bytes, `visible` in a stack slot) and the main registers now start right (instance s2, atomic s3, matrix_out
   s4, &visible s0, the two RwRenderStateSet calls first), but the instruction order through the body still differs: the
   original keeps the geometry in two registers and reads the instance's fields at other points than ours do). The effects
   pipeline's per-atomic instance callback: model_instance_setup's body, preceded by
   RwRenderStateSet(rwRENDERSTATETEXTURERASTER, the capture raster) and
   RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR), and without the world-lights call (verified from
   the words, the common part by comparison with model_instance_setup). Returns 1. */
#include "model_instance.h"
#include "light.h"
#include "door.h"
#include "renderware.h"

int fx_instance_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    register ModelInstance *inst asm("$18") = instance;   /* the original keeps these in s2, s3, s4 and s0;
                                                             no source shape gave them (see the note below) */
    register RpAtomic *atom asm("$19");
    register RwMatrix **out asm("$20") = matrix_out;
    register int *visiblep asm("$16");
    RpGeometry *geometry;
    MeshHeader *mesh;
    MeshInstanceData *data;
    unsigned int flags, packed, cached;
    void **slot;
    float *sphere, *plane;
    char *camera;
    int visible;
    int i;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    atom = inst->atomic;
    geometry = atom->geometry;
    inst->mesh = geometry->mesh;
    if (geometry->morph_count != 1)
        slot = rwsky_mesh_instance_cache_ensure_size((char *)atom + atomic_instance_offset, geometry->mesh->count);
    else
        slot = rwsky_mesh_instance_cache_ensure_size((char *)geometry + geometry_instance_offset, geometry->mesh->count);
    inst->cache = *slot;
    geometry = atom->geometry;
    inst->morph_count = geometry->morph_count;
    if (geometry->morph_count >= 2)
        inst->scale = atom->scale_a * atom->scale_b;
    if (!(geometry->flags & 0x01000000)) {
        mesh = inst->mesh;
        flags = inst->flags & ~1u;
        packed = mesh->word6 | ((geometry->flags & 0x9f) << 16) | ((geometry->morph_count & 0xff) << 24);
        inst->packed = packed;
        inst->flags = flags;
        if (inst->cache->data) {
            data = inst->cache->data;
            cached = data->packed;
            if (packed != cached) {
                if (((packed >> 16) & 0xff) != ((cached >> 16) & 0xff))
                    inst->flags = flags | 8;
                else if ((packed >> 24) != (cached >> 24))
                    inst->flags = flags | 8;
                else
                    inst->flags = flags | 4;
            }
            if (geometry->lock_flags) {
                if (geometry->lock_flags & 1)
                    inst->flags |= 8;
                else
                    inst->flags |= 2 | (geometry->lock_flags << 3);
            }
            if (atom->instance_flags & 1) {
                if (data->instance_b != atom->instance_b)
                    inst->flags |= 4;
                else if (data->instance_a != atom->instance_a)
                    inst->flags |= 4;
            }
        }
    }
    geometry->lock_flags = 0;
    atom->instance_flags &= ~1u;
    inst->flags &= ~1u;

    RwMatrixMultiply(*out, RwFrameGetLTM(atom->frame), render_camera + 0x20);
    visiblep = &visible;
    *visiblep = 2;
    sphere = rw_bounding_sphere_world(atom);
    camera = render_camera + camera_frustum_offset;
    plane = (float *)(camera + 0x60);
    for (i = 0; i < 6; i++, plane += 5) {
        if (-sphere[3] < sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3]) {
            *visiblep = 1;
            break;
        }
    }

    flags = *(unsigned int *)inst->mesh;
    if (flags & 1) {
        inst->draw_type = 4;
        inst->draw_flags = instance_base_draw_flags;
    } else if ((flags & 0xff) == 0 || (flags & 2)) {
        inst->draw_type = 3;
        inst->draw_flags = instance_base_draw_flags | 4;
    } else if (flags & 0x10) {
        inst->draw_type = 4;
        inst->draw_flags = instance_base_draw_flags;
    } else if (flags & 8) {
        inst->draw_type = 2;
        inst->draw_flags = instance_base_draw_flags | 0x10;
    } else {
        inst->draw_type = 1;
        inst->draw_flags = instance_base_draw_flags | 0x14;
    }
    if (*visiblep != 2)
        inst->draw_flags |= 2;
    inst->bit6 = ((int)atom->geometry->flags >> 6) & 1;
    return 1;
}
