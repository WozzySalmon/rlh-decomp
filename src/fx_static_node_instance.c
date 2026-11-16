/* fx_static_node_instance 0x1817e0: instance callback of the growth effect's pipeline (it is callback slot 1 of
 * the PS2
 * all node that fx_static_pipeline_build builds). Steps the growth record of the atomic being drawn: each of the three
 * phases adds its step and drops by 4 while it is at 4 or more, then the gloss's and the highlight's offsets turn by
 * their angles, taken as steps of the 2048-entry sine and cosine tables. Then it binds the three passes' rasters and
 * does model_instance_setup's body: the mesh's instance cache, what changed since the last draw, the view matrix, the
 * frustum test, the instance's draw type, and applies the world lights. Returns 1.
 * Verified from the words: the order of the steps, the two 4.0 wrapping tests, the table step's arithmetic and the two
 * turns, the three raster binds, and the whole body after them. The steps' roles and the textures are the port's
 * biogrowth notes (inferred). The stepping runs only when a record was found, but the raster binds after it do not
 * test the record again, so they read it even when it is missing (verified from the words). */
#include "fx_static.h"
#include "model_instance.h"
#include "light.h"
#include "door.h"
#include "renderware.h"
#include "maths.h"

int fx_static_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    FxStaticInstance *growth = fx_static_find_instance(atomic);
    RpGeometry *geometry;
    MeshHeader *mesh;
    MeshInstanceData *data;
    unsigned int flags, packed, cached;
    void **slot;
    float *sphere, *plane;
    char *camera;
    int visible, i;
    float x, y, z;
    int step;
    float s, c;

    if (growth != 0) {
        growth->phase_x += growth->step_x;
        growth->phase_y += growth->step_y;
        growth->phase_z += growth->step_z;
        if (growth->phase_x >= 4.0f) {
            do {
                growth->phase_x -= 4.0f;
            } while (growth->phase_x >= 4.0f);
        }
        if (growth->phase_y >= 4.0f) {
            do {
                growth->phase_y -= 4.0f;
            } while (growth->phase_y >= 4.0f);
        }
        if (growth->phase_z >= 4.0f) {
            do {
                growth->phase_z -= 4.0f;
            } while (growth->phase_z >= 4.0f);
        }
        x = growth->gloss_offset_x;
        y = growth->gloss_offset_y;
        step = (int)(growth->gloss_turn * 2048.0f / 6.2831855f) & 0x7ff;
        s = sin_table[step];
        c = cos_table[step];
        growth->gloss_offset_y = s * x + c * y;
        growth->gloss_offset_x = c * x - s * y;
        x = growth->highlight_offset_x;
        y = growth->highlight_offset_y;
        step = (int)(growth->highlight_turn * 2048.0f / 6.2831855f) & 0x7ff;
        s = sin_table[step];
        c = cos_table[step];
        growth->highlight_offset_y = s * x + c * y;
        growth->highlight_offset_x = c * x - s * y;
    }
    if (growth->gloss_texture != 0)
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *growth->gloss_texture);
    if (growth->mask_texture != 0)
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *growth->mask_texture);
    if (growth->highlight_texture != 0)
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *growth->highlight_texture);

    geometry = atomic->geometry;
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
                else if ((packed >> 24) != ((cached >> 24) & 0xff))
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
    instance->flags &= ~1u;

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
    atomic_apply_world_lights(0, atomic, 0);
    return 1;
}
