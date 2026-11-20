/* model_instance_setup 0x152278: UNCHECKED (match_check.py: NO MATCH, 116 words differ, ours 238 words, original
 * 238; without the two pins the geometry pointers take a0 and a1 where the original has t1 and t2, and the 1 is
 * made at the start where the original makes it later; 2026-11-20: was a forced match, its six register pins and
 * eight empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the camera read is taken
 * before the fence so the lui+load pair is free to fill clocks 7 and 8, and the frustum loop advances plane before
 * its counter test so the first plane load outranks the neg.s.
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
    short a;                     /* atomic->instance_a */
    short b;                     /* atomic->instance_b */
} AtomicInstanceWords;

/* The mesh cache's change record as this function walks it: the original
 * builds the record's +0x18 base once and reads the fields off it (verified;
 * the header's MeshInstanceData names the same fields at its own offsets). */
typedef struct MeshChangeRecord {
    char unknown_18[0x10];
    unsigned int packed;         /* record +0x28 */
    char unknown_2c[0x10];
    int instance_a;              /* record +0x3c */
    int instance_b;              /* record +0x40 */
} MeshChangeRecord;

int model_instance_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry;
    RpGeometry *geom;
    MeshInstanceData *data;
    char *base;
    int count;
    unsigned int flags;
    unsigned int cached;
    float *sphere, *plane;
    int visible;
    int vis;
    int i;
    int neg2;
    MeshChangeRecord *drec;
    ModelInstance *inst = instance;
    RwMatrix **out = matrix_out;
    RpAtomic *atom;
    char *cam;
    int *visiblep;

    atom = inst->atomic;
    {
        /* the mesh lookup's temporaries; the two fences below keep the morph
         * constant next to the compare it is tested against */
        RpGeometry *lg;
        MeshHeader *lm;
        int lcnt;
        int one;
        lg = atom->geometry;
        one = 1;
        lm = lg->mesh;
        lcnt = lg->morph_count;
        inst->mesh = lm;
        if (lcnt != one) {
            int off;
            off = atomic_instance_offset;
            base = (char *)atom + off;
            count = lg->mesh->count;
        } else {
            int off2;
            off2 = geometry_instance_offset;
            base = (char *)lg + off2;
            count = lg->mesh->count;
        }
    }
    inst->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);

    geometry = atom->geometry;
    { int mc = geometry->morph_count;
      geom = geometry;
      inst->morph_count = mc;
      if (mc >= 2) {
        int *srec = (int *)((char *)atom + 0x4c);
        inst->scale = ((float *)srec)[3] * ((float *)srec)[4];
    }
    }
    neg2 = -2;
    if (!(geometry->flags & 0x01000000)) {
        int gf;
        int mc;
        unsigned int w6;
        unsigned int of;
        unsigned int pf;
        MeshInstanceCache *cp;
        AtomicInstanceWords *crec;
        gf = *(unsigned char *)&geometry->flags & 0x9f;
        mc = geometry->morph_count & 0xff;
        w6 = inst->mesh->word6;
        of = inst->flags & (unsigned int)neg2;
        pf = w6 | ((unsigned int)gf << 16) | ((unsigned int)mc << 24);
        cp = inst->cache;
        data = cp->data;
        inst->packed = pf;
        inst->flags = of;
        if (data) {
            drec = (MeshChangeRecord *)((char *)data + 0x18);
            cached = drec->packed;
            crec = (AtomicInstanceWords *)&atom->instance_flags;
            if (pf != cached) {
                unsigned int nf;
                if (((pf >> 16) & 0xff) != ((cached >> 16) & 0xff))
                    nf = of | 8;
                else {
                    unsigned int p24;
                    unsigned int c24;
                    p24 = pf >> 24;
                    c24 = cached >> 24;
                    if (p24 != c24)
                        nf = of | 8;
                    else
                        nf = of | 4;
                }
                inst->flags = nf;
            }
            if (geom->lock_flags) {
                if (geom->lock_flags & 1)
                    inst->flags |= 8;
                else
                    inst->flags |= 2 | (geom->lock_flags << 3);
            }
            if (crec->flags & 1) {
                if (drec->instance_b != crec->b)
                    inst->flags |= 4;
                else if (drec->instance_a != crec->a)
                    inst->flags |= 4;
            }
        }
    }
    { int fl;
      int mask;
      fl = atom->instance_flags;
      do { mask = -2; geometry->lock_flags = 0;  atom->instance_flags = fl & mask; } while (0); }
    cam = render_camera;
    cam += 0x20;
    RwMatrixMultiply(*out, RwFrameGetLTM(atom->frame), cam);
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
        do { } while (0);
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
