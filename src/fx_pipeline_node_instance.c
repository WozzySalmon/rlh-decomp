/* fx_pipeline_node_instance 0x1804e8: UNCHECKED (match_check.py: NO MATCH, 121 words differ, ours 240 words,
 * original 242).
 * Instance callback of the effects pipeline (callback slot 1 of the PS2 "all" node): as overlay_node_instance (and
 * model_instance_setup) without the VU constants, the lights and the clearing of the lock flags. Sets the capture
 * raster and render state 9; finds the mesh's cached data; notes what changed since the last draw; multiplies the
 * atomic's world matrix by the camera's view matrix into *matrix_out; builds the draw flags and type from the mesh
 * header and a frustum test of the atomic's sphere. Returns 0 for a mesh with no parts, else 1 (verified from the
 * words; roles inferred).
 * The cache lookup is the family's goto form: both arms set base/count and reach one labelled call, and the else
 * arm's `goto` makes cc1 lay the atomic arm out after the early `return 0`, jumping back to the jal as the original
 * does (verified: the words from +0x44 to +0xb0 are the original's, bar two register names).
 * Three nudges, none of which writes an instruction of its own: an empty `asm volatile("" ::: "memory")` after the
 * cache store keeps the store ahead of the mesh count load (the original's order; without it sched1 hoists both the
 * count load and the atomic arm's geometry reload into it); a `do { } while (0)` around the scale computation gives
 * the original's .p2align 3 nop at +0xd4; an empty `do { } while (0)` as the change block's last statement gives the
 * one at +0x1dc (verified in our .s: .p2align 3 before $L10 and before the block after the change block).
 * `vis = visible;` before the draw-flags chain (no nudge: a plain copy the chain then tests) puts the original's
 * `lw a0,0(sp)` in the first branch's delay slot at +0x2ec, where reading `visible` after the chain loads it late
 * into another register (r1483 found the same in overlay_node_instance; worth 1 word at match_check).
 * What is left (measured: with every register name masked, 222 of the original's 242 words are the same word in the
 * same order): the original has two more 8-byte alignment nops, at +0x164 (in front of the packed change word's
 * shared `flags` store) and at +0x30c (in front of the draw-type 3 store). Wrapping a block of the change if in a
 * do/while (0) moves the alignment onto that flags store exactly as the original has it, but it then drops the
 * +0x1dc one, so the two did not come out together from any shape tried (the whole change if, the cache-data if,
 * the packed-compare chain, the lock-flags if, the info&1 if, an empty do/while (0) before each of those, and each
 * pair of them). Also: our `render_camera` %hi is CSE'd into s1 at the change block's entry, where the original
 * rematerializes it twice near its uses (+0x1a8 and +0x1d8, the second in the nop's place); the `info` base's
 * `addiu` is built at the block's start where the original builds it in the `beq`'s delay slot; `packed`/`flags`
 * are a0/a1 where the original has a1/a0; and the prologue's three saves come in another order (ours ra, s1, s0;
 * the original s1, s0, ra). The two missing nops are length, not shape: our change block is one word longer than
 * the original's (the extra `lui`), so its store label is already 8-aligned and needs no pad, and the draw-type 3
 * arm is two words shorter (the original has a second `li v1,3` in the arm, because the `(flags & 0xff) == 0` branch
 * is `beqzl` there and plain `beq` in ours). */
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
    int vis;
    int *visible_out;
    unsigned int i;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    instance->mesh = *(MeshHeader **)((char *)atomic->geometry + 0x60);
    if (atomic->geometry->morph_count == 1) {
        base = (char *)atomic->geometry + geometry_instance_offset;
        count = (*(MeshHeader **)((char *)atomic->geometry + 0x60))->count;
cache_call:
        instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
        asm volatile("" ::: "memory"); /* nudge: the store must stay before the mesh count load */
    } else {
        count = (*(MeshHeader **)((char *)atomic->geometry + 0x60))->count;
        base = (char *)atomic + atomic_instance_offset;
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
            instance->scale = *(float *)(scales + 16) * *(float *)(scales + 12);
        } while (0);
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
        do { } while (0);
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
    vis = visible;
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
    if (vis != 2)
        instance->draw_flags |= 2;
    instance->bit6 = ((int)atomic->geometry->flags >> 6) & 1;
    return 1;
}
