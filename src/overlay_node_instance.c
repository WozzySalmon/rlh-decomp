/* overlay_node_instance 0x183f40: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * RenderWare's empty debug macros stand after the render states, after the cache store and before the frustum test).
 * Instance callback of the overlay pipeline: sets the capture raster and render state 9, finds the mesh's cached
 * data (as model_instance_setup does) and notes what changed since the last draw, builds the draw flags and type
 * from the mesh header and a frustum test of the atomic's sphere, then writes the VU constants; returns 0 for a mesh
 * with no parts, else 1. (Unlike model_instance_setup it does not clear the geometry's lock flags or the atomic's
 * instance flag, and applies no world lights.) */
#include "overlay.h"
#include "renderware.h"
#include "door.h"

static inline int mesh_ready(ModelInstance *instance)
{
    return instance->mesh->count;
}

int overlay_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry;
    unsigned int flags, packed, cached;
    MeshHeader *mesh;
    unsigned short count;
    char *base;
    char *off;
    char *entry;
    float *sphere, *plane;
    char *info;
    RwMatrix *view;
    char *camera;
    int visible;
    int mc;
    unsigned int hflags;
    int vis;
    int *visible_out;
    unsigned int i;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, capture_get_raster());
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    /* The DEBUG_STUB()s here are RenderWare's debug macros, empty in a release build, as in model_instance_setup
     * (inferred: each one is a boundary the original's order of loads and stores shows). */
    DEBUG_STUB();
    instance->mesh = *(MeshHeader **)((char *)&atomic->geometry->mesh);
    if (atomic->geometry->morph_count == 1) {
        off = (char *)geometry_instance_offset;
        base = (char *)((int)atomic->geometry + (int)off);
        count = atomic->geometry->mesh->count;
cache_call:
        instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
        DEBUG_STUB();
    } else {
        count = atomic->geometry->mesh->count;
        off = (char *)atomic_instance_offset;
        base = (char *)((int)atomic + (int)off);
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
            float sb = ((RpAtomic *)(scales - 76))->scale_b;
            float sa = ((RpAtomic *)(scales - 76))->scale_a;
            instance->scale = sa * sb;
        } while (0);
    }
    do { if (!(geometry->flags & 0x01000000)) {
        flags = (int)instance->flags & -2;
        packed = instance->mesh->word6 | (((unsigned char)geometry->flags & 0x9f) << 16) | ((unsigned char)geometry->morph_count << 24);
        instance->packed = packed;
        instance->flags = flags;
        if (instance->cache->data) {
            /* entry starts 24 bytes before MeshInstanceData; info starts at the atomic's instance_flags.
             * Subtracting those bases keeps the original's address arithmetic while reading named fields. */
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
            if (((RpAtomic *)(info - 76))->instance_flags & 1) {
                if (((MeshInstanceData *)(entry - 24))->instance_b != ((RpAtomic *)(info - 76))->instance_b)
                    instance->flags |= 4;
                else if (((MeshInstanceData *)(entry - 24))->instance_a != ((RpAtomic *)(info - 76))->instance_a)
                    instance->flags |= 4;
            }
        }
        DEBUG_STUB();
    } }
    while (0);
    DEBUG_STUB();

    view = &((RwCamera *)render_camera)->view_matrix;
    RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
    DEBUG_STUB();
    visible_out = &visible;
    visible = 2;
    sphere = rw_bounding_sphere_world(atomic);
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

    hflags = instance->mesh->flags;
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
