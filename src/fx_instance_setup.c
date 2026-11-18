/* fx_instance_setup 0x17f518: UNCHECKED (match_check.py: NO MATCH, 82 words differ, ours 248 words, original
   248).
   The frame, the two render-state calls, the size lookup (one shared call, the mesh loaded afresh in each arm),
   the changes block, the draw-type chain, the tail from the draw flags on and the whole frustum test with its
   loop body are the original's, word for word. The frustum's four sphere components only land in the original's
   $f7,$f6,$f5,$f8 with the sum written first (`sum > -sphere[3]`; the other order rotates them by one).
   Left: the prologue's save order (the original's `move s2,a0` sits in the first call's delay slot),
   `lw a2,24(s3)` before the `li v0,1` of the geometry read, the two branches into the change block's join (the
   original's are `beql` with the join's load in their slots, which is also what puts the 8-byte pad there),
   `addiu v1,zero,-2` before the `lock_flags` store, the loop's exit branch (a plain `beq` with `plane += 5` in
   its slot where ours annuls it from the target), and the two globals the original loads absolutely.
   The effects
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
    RpAtomic *atomic;
    RpGeometry *geometry;
    register RpGeometry *geom asm("$9"), *geom2 asm("$10");
    MeshHeader *mesh;
    unsigned int flags, packed, cached;
    char *base;
    int count;
    float *sphere, *plane;
    char *camera;
    RwMatrix *view;
    register int *arec asm("$6");
    unsigned char *change;
    int *visible_out;
    int visible, i, morphs;
    int lf;
    unsigned int df;
    int vis;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    atomic = instance->atomic;
    geometry = atomic->geometry;
    instance->mesh = geometry->mesh;
    if (geometry->morph_count != 1) {
        asm volatile("" ::: "memory");   /* nudge: the original does not CSE the mesh load into the arms */
        { register int off asm("$4"); off = atomic_instance_offset; base = (char *)atomic + off; }
        count = geometry->mesh->count;
        do { } while (0);   /* nudge: gives the original's 8-byte alignment nop before the other arm */
    } else {
        asm volatile("" ::: "memory");   /* nudge: the same in this arm */
        { register int off asm("$4"); off = geometry_instance_offset; base = (char *)geometry + off; }
        count = geometry->mesh->count;
    }
    instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
    asm volatile("" ::: "memory");   /* nudge: keep the cache store ahead of the geometry reload */
    geom = atomic->geometry;
    geom2 = geom;
    morphs = geom->morph_count;
    instance->morph_count = morphs;
    if (morphs >= 2) {
        float *scales = (float *)((char *)atomic + 0x4c);
        instance->scale = scales[3] * scales[4];
    }
    if (!(geom->flags & 0x01000000)) {
        register MeshInstanceCache *cache asm("$6");
        MeshInstanceData *data;
        mesh = instance->mesh;
        flags = (int)instance->flags & ~1;   /* the original masks with the signed -2 (addiu, not lui/ori) */
        packed = mesh->word6 | ((((unsigned char *)geom)[8] & 0x9f) << 16)
                 | ((((unsigned char *)geom)[24] & 0xff) << 24);
        instance->packed = packed;
        instance->flags = flags;
        cache = instance->cache;
        data = cache->data;
        if (data) {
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
    }
    asm volatile("");   /* nudge: alignment before the tail */
    lf = *(int *)((char *)atomic + 0x4c);
    do {   /* nudge: the loop head label the original's pad aligns */
        { register int m1 asm("$3"); m1 = -2; geom->lock_flags = 0; *(int *)((char *)atomic + 0x4c) = lf & m1; }
    } while (0);
    instance->flags &= ~1u;
    asm volatile("" ::: "memory");   /* nudge: keep the view address below the flags store */

    view = (RwMatrix *)(render_camera + 0x20);
    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
    visible_out = &visible;
    visible = 2;
    sphere = rw_bounding_sphere_world(atomic);
    camera = render_camera + camera_frustum_offset;
    plane = (float *)(camera + 0x60);
    i = 5;
    if (sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3] > -sphere[3]) {
        visible = 1;
    } else {
    again:
        i--;
        if (i == 0xffffffff)
            goto out;
        plane += 5;
        if (sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3] > -sphere[3]) {
            *visible_out = 1;
        } else
            goto again;
    }
    do { } while (0);   /* nudge: out alignment */
out:
    vis = visible;
    df = *(unsigned int *)instance->mesh;
    if (df & 1) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if ((df & 0xff) == 0 || (df & 2)) {
        do { } while (0);   /* nudge: the original's 8-byte alignment nop before this arm */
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
