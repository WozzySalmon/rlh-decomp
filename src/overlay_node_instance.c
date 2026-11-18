/* overlay_node_instance 0x183f40: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since a fence
 * after the &visible assignment makes that copy depend on it, so sched2 schedules it before li v0,2 and the a0
 * copy).
 * Instance callback of the overlay pipeline: sets the capture raster and render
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
    instance->mesh = *(MeshHeader **)((char *)atomic->geometry + 0x60);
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
        char *scales = (char *)atomic + 76;   /* + 12 is atomic->scale_a, + 16 scale_b: read from this base, as the original does */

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
            /* entry + 16 is MeshInstanceData.packed, + 36 instance_a, + 40 instance_b; info is &atomic->instance_flags,
             * + 4 instance_a, + 6 instance_b (renderware.h, model_instance.h). Named field reads change the code: the
             * original addresses them from these two bases. */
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
    {
        register RpAtomic *ap asm("$4"); /* nudge: the original sets a0 from atomic before the visible store */
        visible_out = &visible;
        asm volatile("" ::: "memory"); /* nudge: the fence depends on &visible, so sched2 schedules that copy
                                         * first (priority 27) and leaves the a0 copy (24) after `li v0,2` */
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
    overlay_write_vu_constants();
    return 1;
}
