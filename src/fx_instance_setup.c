/* fx_instance_setup 0x17f518: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 248 words, original 248;
 * rw_bounding_sphere_world puts atomic copy instead of visible store in its delay slot).
 * The effects pipeline's per-atomic instance callback: model_instance_setup's body, preceded by
 * RwRenderStateSet(rwRENDERSTATETEXTURERASTER, the capture raster) and
 * RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR), and without the world-lights call (verified from
 * the words, the common part by comparison with model_instance_setup). Returns 1.
 * The frustum's four sphere components only land in the original's $f7,$f6,$f5,$f8 with the sum written first
 * (`sum > -sphere[3]`; the other order rotates them by one). */
#include "model_instance.h"
#include "light.h"
#include "door.h"
#include "renderware.h"

int fx_instance_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic;
    RpGeometry *geometry;
    RpGeometry *geom, *geom2;
    MeshHeader *mesh;
    unsigned int flags, packed, cached;
    char *base;
    int count;
    float *sphere, *plane;
    char *camera;
    RwMatrix *view;
    int *arec;
    unsigned char *change;
    int *visible_out;
    int visible, morphs;
    unsigned int i;
    unsigned int df;
    int vis;
    char *off;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    atomic = instance->atomic;
    /* nudge: RWFUNCTION/RWASSERT loop boundary keeps addiu v0,zero,1 beside the geometry load */
    DEBUG_STUB();
    geometry = atomic->geometry;
    instance->mesh = *(MeshHeader **)((char *)geometry + (int)&((RpGeometry *)0)->mesh);
    if (geometry->morph_count != 1) {
        off = (char *)atomic_instance_offset;
        base = (char *)((int)atomic + (int)off);
        count = geometry->mesh->count;
        DEBUG_STUB();   /* nudge: gives the original's 8-byte alignment nop before the other arm */
    } else {
        off = (char *)geometry_instance_offset;
        base = (char *)((int)geometry + (int)off);
        count = geometry->mesh->count;
    }
    instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
    /* nudge: loop boundary keeps instance->cache store ahead of geometry/morph_count loads */
    DEBUG_STUB();
    geom = atomic->geometry;
    morphs = geom->morph_count;
    instance->morph_count = morphs;
    if (morphs >= 2) {
        float *scales = (float *)((char *)atomic + 0x4c);
        instance->scale = scales[3] * scales[4];
    }
    /* nudge: do/while(0) puts addiu a3,zero,-2 in the change-test delay slot */
    do { if (!(geom->flags & 0x01000000)) {
        MeshInstanceCache *cache;
        MeshInstanceData *data;
        mesh = instance->mesh;
        flags = (int)instance->flags & -2;   /* the original masks with the signed -2 (addiu, not lui/ori) */
        packed = mesh->word6 | ((((unsigned char *)geom)[8] & 0x9f) << 16)
                 | ((((unsigned char *)geom)[24] & 0xff) << 24);
        instance->packed = packed;
        instance->flags = flags;
        cache = instance->cache;
        data = cache->data;
        if (data) {
            /* nudge: reading atomic->geometry here keeps lock_flags in t2 as in the original */
            geom2 = atomic->geometry;
            arec = (int *)((char *)atomic + 0x4c);
            change = (unsigned char *)data + 0x18;
            cached = *(unsigned int *)(change + 0x10);
            if (packed != cached) {
                if (((packed >> 16) & 0xff) != ((cached >> 16) & 0xff))
                    instance->flags = flags | 8;
                else if ((packed >> 24) != (cached >> 24))
                    instance->flags = flags | 8;
                else
                    instance->flags = flags | 4;
            }
            if (geom2->lock_flags) {
                if (geom2->lock_flags & 1)
                    instance->flags |= 8;
                else
                    instance->flags |= 2 | (geom2->lock_flags << 3);
            }
            if (arec[0] & 1) {
                if (*(int *)(change + 0x28) != ((short *)arec)[3])
                    instance->flags |= 4;
                else if (*(int *)(change + 0x24) != ((short *)arec)[2])
                    instance->flags |= 4;
            }
        }
    } } while (0);
    do {   /* nudge: the loop head label the original's pad aligns */
        { int m1; m1 = -2; geom->lock_flags = 0;
          *(int *)((char *)atomic + 0x4c) = *(int *)((char *)atomic + 0x4c) & m1; }
    } while (0);
    instance->flags &= ~1u;
    /* nudge: loop boundary keeps instance->flags store ahead of render_camera load */
    DEBUG_STUB();

    { char *cam;
      cam = render_camera;
      view = (RwMatrix *)(cam + 0x20); }
    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
    {
        RpAtomic *ap;
        visible_out = &visible;
        /* nudge: loop boundary keeps visible_out copy ahead of visible = 2 */
        DEBUG_STUB();
        ap = atomic;
        visible = 2;
        sphere = rw_bounding_sphere_world(ap);
    }
    camera = render_camera + camera_frustum_offset;
    plane = (float *)(camera + 0x60);
    for (i = 6; i--; plane += 5) {
        if (sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3] > -sphere[3]) {
            *visible_out = 1;
            break;
        }
    }
    DEBUG_STUB();   /* nudge: out alignment */
out:
    vis = visible;
    df = *(unsigned int *)instance->mesh;
    if (df & 1) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if ((df & 0xff) == 0 || (df & 2)) {
        instance->draw_type = 3;
        instance->draw_flags = instance_base_draw_flags | 4;
    } else if (df & 0x10) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if (df & 8) {
        instance->draw_type = 2;
        instance->draw_flags = instance_base_draw_flags | 0x10;
    } else {
        instance->draw_type = 1;
        instance->draw_flags = instance_base_draw_flags | 0x14;
    }
    if (vis != 2)
        instance->draw_flags |= 2;
    instance->bit6 = ((int)atomic->geometry->flags >> 6) & 1;
    return 1;
}
