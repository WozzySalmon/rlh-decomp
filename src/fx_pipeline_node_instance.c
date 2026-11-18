/* fx_pipeline_node_instance 0x1804e8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, a fence
 * after the &visible assignment makes that copy depend on it, as in overlay_node_instance).
 * Instance callback of the effects pipeline (callback slot 1 of the PS2 "all" node): as overlay_node_instance (and
 * model_instance_setup) without the VU constants, the lights and the clearing of the lock flags. Sets the capture
 * raster and render state 9; finds the mesh's cached data; notes what changed since the last draw; multiplies the
 * atomic's world matrix by the camera's view matrix into *matrix_out; builds the draw flags and type from the mesh
 * header and a frustum test of the atomic's sphere. Returns 0 for a mesh with no parts, else 1 (verified from the
 * words; roles inferred).
 * The cache lookup is the family's goto form: each arm loads the offset into `base` and then adds the structure's
 * address (`lw a0,sym` / `addu a0,...`), which is the original's shape, and the else arm's `goto` makes cc1 lay the
 * atomic arm out after the early `return 0`, jumping back to the jal as the original does (verified: the words from
 * +0x44 to +0xb0 are the original's apart from the two addu sums' operand order).
 * Nudges, none of which writes an instruction of its own: an empty `asm volatile("" ::: "memory")` after the cache
 * store keeps the store ahead of the mesh count load (the original's order); `mask` is a local pinned to $7 and set
 * to -2 before the change test, which puts the original's `addiu a3,zero,-2` in that test's delay slot and drops
 * the `lui` copy reorg otherwise puts there; `do { ... } while (0)` around the scale computation, around the
 * change `if`, around the draw-type-3 arm, and an empty `do { } while (0)` after the change `if` give the original's
 * four .p2align 3 nops (+0xd4, +0x164, +0x1dc, +0x30c); the change region needs two of those loops for its two pads,
 * and the draw-type-3 arm's loop also gives the original's second `li v1,3` in front of the shared store.
 * `hflags` is the draw chain's own local for the mesh word (the original keeps it in v1; sharing one variable with
 * the change block's `flags` puts the chain in a1 and shifts all of it). `sa`/`sb` in the scale block, declared and
 * read in that order, give the original's `lwc1 $f1,16(v0)` / `lwc1 $f0,12(v0)`.
 * r1804 (from overlay_node_instance's retry, which shares these words): a fence after the first RwRenderStateSet
 * gives the prologue's save order; an `off` local pinned to $4 in each cache arm gives the two addu operand
 * orders; named float locals sx/sy/sz/sr give the frustum loop's sphere registers; `atomic` copied into a separate
 * `ap` sets a0 above the visible store, so the store fills the jal's delay slot.
 * r1813: a memory fence right after `visible_out = &visible` makes that copy a dependency of the fence, so sched2
 * puts `move s0,sp` before `li v0,2` and the a0 copy of `atomic`, as the original has them. */
#include "overlay.h"
#include "renderware.h"
#include "door.h"

int fx_pipeline_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry;
    unsigned int flags, packed, cached;
    MeshHeader *mesh;
    unsigned short count;
    char *base;
    char *entry;
    float *sphere, *plane;
    char *info;
    RwMatrix *view;
    char *camera;
    int visible;
    int mc;
    register int mask asm("$7"); /* nudge: the original's -2 mask sits in a3 */
    unsigned int hflags;
    int vis;
    int *visible_out;
    unsigned int i;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    asm volatile("" ::: "memory"); /* nudge: the prologue saves come out in the original's order only with a fence here */
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    instance->mesh = *(MeshHeader **)((char *)atomic->geometry + (int)&((RpGeometry *)0)->mesh);
    if (atomic->geometry->morph_count == 1) {
        { register char *off asm("$4"); /* nudge: the offset loads into a0 and the sum is geometry + a0, as the original's */ off = (char *)geometry_instance_offset; base = (char *)((int)atomic->geometry + (int)off); }
        count = atomic->geometry->mesh->count;
cache_call:
        instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
        asm volatile("" ::: "memory"); /* nudge: the store must stay before the mesh count load */
    } else {
        count = atomic->geometry->mesh->count;
        { register char *off asm("$4"); /* nudge: the offset loads into a0 and the sum is atomic + a0, as the original's */ off = (char *)atomic_instance_offset; base = (char *)((int)atomic + (int)off); }
        goto cache_call;
    }
    mesh = instance->mesh;
    if (mesh->count == 0)
        return 0;
    geometry = atomic->geometry;
    mc = geometry->morph_count;
    instance->morph_count = mc;
    if (mc >= 2) {
        char *scales = (char *)atomic + 76;

        do {
            float sb = *(float *)((char *)scales + (int)&((RpAtomic *)0)->scale_b - 76);
            float sa = *(float *)((char *)scales + (int)&((RpAtomic *)0)->scale_a - 76);
            instance->scale = sa * sb;
        } while (0);
    }
    mask = -2;
    do { if (!(geometry->flags & 0x01000000)) {
        flags = (int)instance->flags & mask;
        packed = instance->mesh->word6 | (((unsigned char)geometry->flags & 0x9f) << 16) | ((unsigned char)geometry->morph_count << 24);
        instance->packed = packed;
        instance->flags = flags;
        if (instance->cache->data) {
            entry = (char *)instance->cache->data + 24;
            cached = *(unsigned int *)((char *)entry + (int)&((MeshInstanceData *)0)->packed - 24);
            info = (char *)atomic + 76;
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
            if (*(unsigned int *)((char *)info + (int)&((RpAtomic *)0)->instance_flags - 76) & 1) {
                if (*(int *)((char *)entry + (int)&((MeshInstanceData *)0)->instance_b - 24) != *(short *)((char *)info + (int)&((RpAtomic *)0)->instance_b - 76))
                    instance->flags |= 4;
                else if (*(int *)((char *)entry + (int)&((MeshInstanceData *)0)->instance_a - 24) != *(short *)((char *)info + (int)&((RpAtomic *)0)->instance_a - 76))
                    instance->flags |= 4;
            }
        }
        do { } while (0);
    } }
    while (0);
    do { } while (0);

    view = (RwMatrix *)((char *)render_camera + (int)&((RwCamera *)0)->view_matrix);
    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
    {
        RpAtomic *ap;
        visible_out = &visible;
        asm volatile("" ::: "memory"); /* nudge: the fence depends on &visible, so sched2 schedules that copy first */
        ap = atomic;
        visible = 2;
        sphere = rw_bounding_sphere_world(ap);
    }
    camera = render_camera + camera_frustum_offset;
    plane = (float *)(camera + 0x60);
    for (i = 6; i--; plane += 5) {
        float sx = sphere[0];
        float sy = sphere[1];
        float sz = sphere[2];
        float sr = sphere[3];
        if (-sr < sx * plane[0] + sy * plane[1] + sz * plane[2] - plane[3]) {
            *visible_out = 1;
            break;
        }
    }

    hflags = *(unsigned int *)instance->mesh;
    vis = visible;
    if (hflags & 1) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if ((hflags & 0xff) == 0 || (hflags & 2)) {
        do {
            instance->draw_type = 3;
            instance->draw_flags = instance_base_draw_flags | 4;
        } while (0);
    } else if (hflags & 0x10) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if (hflags & 8) {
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
