/* fx_instance_setup 0x17f518: byte for byte the original's (match_check.py: MATCH, 2026-11-17, a fence right after
 * reading the global into a block-local holds the multiply argument's frame load one clock back, so sched2 issues
 * the view load before it).
   The effects pipeline's per-atomic instance callback: model_instance_setup's body, preceded by
   RwRenderStateSet(rwRENDERSTATETEXTURERASTER, the capture raster) and
   RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR), and without the world-lights call (verified from
   the words, the common part by comparison with model_instance_setup). Returns 1.
   The frame, the two render-state calls, the size lookup (one shared call, the mesh loaded afresh in each arm),
   the changes block (both of its `beql` branches into the join, with the join's load in their annulled slots and
   the 8-byte pad before it), the mask block, the draw-type chain, the tail from the draw flags on, the whole
   frustum test with its loop body and the epilogue are the original's, word for word (r1828: 82 words to 7).
   The frustum's four sphere components only land in the original's $f7,$f6,$f5,$f8 with the sum written first
   (`sum > -sphere[3]`; the other order rotates them by one).
   The view load's order (r1844, 2 words): the original issues `lw s0,%lo(render_camera)` (the view) before the
   frame load `lw a0,4(s3)` of the multiply's argument; the global is read into the block-local `cam` and a fence
   placed after that statement delays the frame load by one clock, so the view load, ready a clock earlier, wins
   its memory slot (fence1 alone left both in one clock and the loads swapped; a tied asm on `view` needs the
   addiu, which is two clocks late).
   Nudges, none of which writes an instruction of its own: an empty `asm volatile("" ::: "memory")` between the
   two RwRenderStateSet calls gives the prologue's save order and the original's `daddu s2,a0` in the first
   call's delay slot; `mask` is a local pinned to $7 and set to -2 before the change test, which puts the
   original's `addiu a3,zero,-2` in that test's delay slot (without it reorg annuls the branch and takes the
   join's load, which costs the pad and 60 words); the tail's mask is written as a read-modify-write of the
   0x4c word, which puts the original's `sh zero,12(t1)` of the lock flag between the `addiu` and the `and`;
   a fence right after `visible_out = &visible` makes that copy depend on it, so sched2 issues it first, as
   in overlay_node_instance (r1813), and an `ap` local pinned to $4 holds the call's argument; a fence right
   after `atomic = instance->atomic` puts the morph test's `addiu v0,zero,1` beside the geometry load; fences in the two cache arms, after the cache store and after
   `instance->flags &= ~1u` keep the original's load and store order; `off` locals pinned to $4 give the cache
   arms' `addu` operand order; the `do { } while (0)` around one cache arm and at the end of the frustum loop
   give two of the original's .p2align 3 nops. */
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
    register int mask asm("$7");
    unsigned char *change;
    int *visible_out;
    int visible, morphs;
    unsigned int i;
    unsigned int df;
    int vis;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    asm volatile("" ::: "memory");   /* nudge: the prologue saves come out in the original's order only with a fence here */
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    atomic = instance->atomic;
    asm volatile("" ::: "memory");   /* nudge: the fence holds the atomic load first, so the morph test's li 1 issues beside the geometry load (lead, r1828) */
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
    mask = -2;
    if (!(geom->flags & 0x01000000)) {
        register MeshInstanceCache *cache asm("$6");
        MeshInstanceData *data;
        mesh = instance->mesh;
        flags = (int)instance->flags & mask;   /* the original masks with the signed -2 (addiu, not lui/ori) */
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
    do {   /* nudge: the loop head label the original's pad aligns */
        { int m1; m1 = -2; geom->lock_flags = 0;
          *(int *)((char *)atomic + 0x4c) = *(int *)((char *)atomic + 0x4c) & m1; }
    } while (0);
    instance->flags &= ~1u;
    asm volatile("" ::: "memory");   /* nudge: keep the view address below the flags store */

    { char *cam;
      cam = render_camera;
      asm volatile("" ::: "memory");   /* nudge: the fence holds the frame load of the multiply's argument
                                        * below the cam load, so sched2 issues the view load (one clock
                                        * earlier) before it, as the original does */
      view = (RwMatrix *)(cam + 0x20); }
    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
    {
        register RpAtomic *ap asm("$4");   /* nudge: the original sets a0 from atomic before the visible store */
        visible_out = &visible;
        asm volatile("" ::: "memory"); /* nudge: the fence depends on &visible, so sched2 schedules that copy first */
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
    do { } while (0);   /* nudge: out alignment */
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
