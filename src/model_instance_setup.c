/* model_instance_setup 0x152278: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * RenderWare PS2 atomic pipeline callback that prepares a model instance for
 * drawing: finds its cached mesh data, notes what changed since the last draw, builds the draw flags and type from
 * the mesh header and a frustum test of the atomic's sphere, and applies the world lights. Returns 1. */
#include "model_instance.h"
#include "light.h"
#include "door.h"
#include "renderware.h"

/* The atomic's instance words as one record: the original builds the base
 * (atomic + 0x4c) once and reads all three fields off it (verified). */
typedef struct AtomicInstanceWords {
    unsigned int flags;          /* atomic->instance_flags */
    short a;                     /* atomic->start_morph_target */
    short b;                     /* atomic->end_morph_target */
} AtomicInstanceWords;

/* The mesh cache's change record as this function walks it: the original
 * builds the record's +0x18 base once and reads the fields off it (verified;
 * the header's MeshInstanceData names the same fields at its own offsets). */
typedef struct MeshChangeRecord {
    char unknown_18[0x10];       /* record +0x18..+0x27: the packet pointer, vertex count and RenderWare's words; not
                                  * read here (inferred) */
    unsigned int packed;         /* record +0x28 */
    char unknown_2c[0x10];       /* record +0x2c..+0x3b: batch size and RenderWare's words; not read here (inferred) */
    int start_morph_target;      /* record +0x3c the atomic's start_morph_target when last drawn (verified use) */
    int end_morph_target;        /* record +0x40 the atomic's end_morph_target when last drawn (verified use) */
} MeshChangeRecord;

int model_instance_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpGeometry *geometry;
    MeshInstanceData *data;
    char *base;
    int count;
    unsigned int flags;
    unsigned int cached;
    float *sphere, *plane;
    int visible;
    int vis;
    int i;
    MeshChangeRecord *drec;
    ModelInstance *inst = instance;
    RwMatrix **out = matrix_out;
    RpAtomic *atom;
    int *visiblep;
    char *off;

    atom = inst->atomic;
    /* nudge: RWFUNCTION/RWASSERT loop boundary keeps addiu v0,zero,1 beside the geometry load */
    DEBUG_STUB();
    {
        RpGeometry *lg = atom->geometry;
        inst->mesh = *(MeshHeader **)((char *)lg + (int)&((RpGeometry *)0)->mesh);
        if (lg->morph_count != 1) {
            off = (char *)atomic_instance_offset;
            base = (char *)((int)atom + (int)off);
            count = lg->mesh->count;
        } else {
            off = (char *)geometry_instance_offset;
            base = (char *)((int)lg + (int)off);
            count = lg->mesh->count;
        }
    }
    inst->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
    /* nudge: loop boundary keeps inst->cache store ahead of geometry/morph_count loads */
    DEBUG_STUB();

    geometry = atom->geometry;
    {
        int mc = geometry->morph_count;
        inst->morph_count = mc;
        if (mc >= 2) {
            int *srec = (int *)((char *)atom + 0x4c);
            inst->scale = ((float *)srec)[3] * ((float *)srec)[4];
        }
    }
    /* nudge: do/while(0) puts addiu a3,zero,-2 in the change-test delay slot */
    do { if (!(geometry->flags & 0x01000000)) {
        unsigned int of;
        unsigned int pf;
        MeshInstanceCache *cp;
        AtomicInstanceWords *crec;
        of = (int)inst->flags & -2;
        pf = inst->mesh->serial_num | (((unsigned char)geometry->flags & 0x9f) << 16)
             | ((unsigned char)geometry->morph_count << 24);
        cp = inst->cache;
        data = cp->data;
        inst->packed = pf;
        inst->flags = of;
        if (data) {
            /* nudge: one read of the geometry for the lock tests puts it in t2, as the original */
            RpGeometry *geom2 = atom->geometry;
            drec = (MeshChangeRecord *)((char *)data + 0x18);
            cached = drec->packed;
            crec = (AtomicInstanceWords *)&atom->instance_flags;
            if (pf != cached) {
                /* the two |8 stores share one block in the original (verified from its branches) */
                if (((pf >> 16) & 0xff) != ((cached >> 16) & 0xff))
                    inst->flags = of | 8;
                else if ((pf >> 24) != (cached >> 24))
                    inst->flags = of | 8;
                else
                    inst->flags = of | 4;
            }
            if (geom2->lock_flags) {
                if (geom2->lock_flags & 1)
                    inst->flags |= 8;
                else
                    inst->flags |= 2 | (geom2->lock_flags << 3);
            }
            if (crec->flags & 1) {
                if (drec->end_morph_target != crec->b)
                    inst->flags |= 4;
                else if (drec->start_morph_target != crec->a)
                    inst->flags |= 4;
            }
        }
    } } while (0);
    do {
        int mask = -2;
        geometry->lock_flags = 0;
        atom->instance_flags = (int)atom->instance_flags & mask;
    } while (0);
    {
        RwMatrix *view = &((RwCamera *)render_camera)->view_matrix;
        RwMatrixMultiply(*out, RwFrameGetLTM(atom->frame), view);
    }
    /* nudge: a loop boundary before the visiblep copy lets the scheduler put visible = 2 in the call's delay
     * slot, as the original's */
    DEBUG_STUB();
    visiblep = &visible;
    visible = 2;
    sphere = rw_bounding_sphere_world(atom);
    plane = (float *)(render_camera + camera_frustum_offset + 0x60);

    i = 5;
    if (sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3] > -sphere[3]) {
        visible = 1;
        goto flags_out;
    }
next:
    i--;
    plane += 5;
    if ((unsigned)i == 0xffffffff)
        goto flags_out;
    if (sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3] > -sphere[3]) {
        *visiblep = 1;
        goto flags_out;
    }
    goto next;

flags_out:
    flags = *(unsigned int *)inst->mesh;
    vis = visible;
    if (flags & 1) {
        inst->draw_type = 4;
        inst->draw_flags = instance_base_draw_flags;
    } else if ((flags & 0xff) == 0 || (flags & 2)) {
        DEBUG_STUB();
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
    if (vis != 2)
        inst->draw_flags |= 2;
    inst->bit6 = ((int)atom->geometry->flags >> 6) & 1;
    atomic_apply_world_lights(0, atom, 0);
    return 1;
}
