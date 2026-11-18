/* model_instance_setup 0x152278: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the camera read is taken before the fence so the lui+load pair is free to fill clocks 7 and 8, and the frustum loop advances plane before its counter test so the first plane load outranks the neg.s).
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
    /* nudge: the reloaded geometry keeps the original's $9/$10 pair */
    register RpGeometry *geometry asm("$9");
    register RpGeometry *geom asm("$10");
    MeshInstanceData *data;
    char *base;
    int count;
    unsigned int flags;
    unsigned int cached;
    float *sphere, *plane;
    int visible;
    int vis;
    int i;
    register int neg2 asm("$7");     /* nudge: the clear mask, in the original's $7 */
    MeshChangeRecord *drec;
    ModelInstance *inst = instance;
    RwMatrix **out = matrix_out;
    register RpAtomic *atom asm("$19"); /* nudge: the atomic stays in the original's saved $19 */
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
        asm volatile("" ::: "memory"); /* nudge: hold the morph constant near the compare */
        one = 1;
        asm volatile("" ::: "memory"); /* nudge: hold the morph constant near the compare */
        lm = lg->mesh;
        lcnt = lg->morph_count;
        inst->mesh = lm;
        if (lcnt != one) {
            register int off asm("$4"); /* nudge: the offset, in the original's $4 */
            asm volatile("" ::: "memory"); /* nudge: reload the mesh in each arm */
            off = atomic_instance_offset;
            base = (char *)atom + off;
            count = lg->mesh->count;
        } else {
            register int off2 asm("$4"); /* nudge: the offset, in the original's $4 */
            asm volatile("" ::: "memory"); /* nudge: reload the mesh in each arm */
            off2 = geometry_instance_offset;
            base = (char *)lg + off2;
            count = lg->mesh->count;
        }
    }
    inst->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
    asm volatile("" ::: "memory"); /* nudge: load the cache slot before reloading the geometry */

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
                register unsigned int nf asm("$2"); /* nudge: the new flags, in the original's $2 */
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
      do { mask = -2; geometry->lock_flags = 0; asm volatile("" ::: "memory"); atom->instance_flags = fl & mask; } while (0); }
    cam = render_camera;
    asm volatile("" ::: "memory"); /* nudge: keep the camera load above the frame load */
    cam += 0x20;
    RwMatrixMultiply(*out, RwFrameGetLTM(atom->frame), cam);
    visiblep = &visible;
    asm volatile("" ::: "memory"); /* nudge: the pointer copy before the constant */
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
