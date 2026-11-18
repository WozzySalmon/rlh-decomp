/* fx_pipeline_node_instance 0x1804e8: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 242 words,
 * original 242).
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
 * What is left (21 words, measured with scripts/cmp.py --show): the prologue's saves in another order (+0x10..+0x1c:
 * ours ra, s1, s0; the original s1, s0, ra); the two addu sums with their operands the other way round (+0x6c,
 * +0xac: ours `addu a0,a0,a2`, the original `addu a0,a2,a0`, registers already right); where `visible = 2` sits
 * against the sphere call's a0 setup (+0x200..+0x210: ours stores before the jal and leaves the a0 copy in its delay
 * slot, the original stores in the delay slot); and the twelve words of the frustum loop's sphere registers (ours
 * f6,f5,f8,f7 for x,y,z,radius where the original has f7,f6,f5,f8; loads, products and adds are in its order). */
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
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    instance->mesh = *(MeshHeader **)((char *)atomic->geometry + 0x60);
    if (atomic->geometry->morph_count == 1) {
        base = (char *)geometry_instance_offset;
        base = (char *)((int)atomic->geometry + (int)base);
        count = (*(MeshHeader **)((char *)atomic->geometry + 0x60))->count;
cache_call:
        instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
        asm volatile("" ::: "memory"); /* nudge: the store must stay before the mesh count load */
    } else {
        count = (*(MeshHeader **)((char *)atomic->geometry + 0x60))->count;
        base = (char *)atomic_instance_offset;
        base = (char *)((int)atomic + (int)base);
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
            float sb = *(float *)(scales + 16);
            float sa = *(float *)(scales + 12);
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
            cached = *(unsigned int *)(entry + 16);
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
            if (*(unsigned int *)info & 1) {
                if (*(int *)(entry + 40) != *(short *)(info + 6))
                    instance->flags |= 4;
                else if (*(int *)(entry + 36) != *(short *)(info + 4))
                    instance->flags |= 4;
            }
        }
        do { } while (0);
    } }
    while (0);
    do { } while (0);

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
