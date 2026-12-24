/* fx_static_node_instance 0x1817e0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * RenderWare's object set-up written with its do-while macros, as model_instance_setup is, and the phases are added
 * by its vector macro).
 * Steps the growth record of the atomic being drawn: each of the three phases adds its step and drops by 4 while it
 * is at 4 or more, then the gloss's and the highlight's offsets turn by their angles, taken as steps of the
 * 2048-entry sine and cosine tables. Then it binds the three passes' rasters and does model_instance_setup's body:
 * the mesh's instance cache, what changed since the last draw, the view matrix, the frustum test, the instance's
 * draw type, and applies the world lights. Returns 1. Verified from the words: the order of the steps, the two 4.0
 * wrapping tests, the table step's arithmetic and the two turns, the three raster binds, and the whole body after
 * them. The steps' roles and the textures are the port's biogrowth notes (inferred). The stepping runs only when a
 * record was found, but the raster binds after it do not test the record again, so they read it even when it is
 * missing (verified from the words). */
#include "fx_static.h"
#include "model_instance.h"
#include "light.h"
#include "door.h"
#include "renderware.h"
#include "maths.h"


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

static inline void v3_add_to(RwV3d *to, RwV3d *by)
{
    float x = to->x + by->x;
    float y = to->y + by->y;
    float z = to->z + by->z;

    to->x = x;
    to->y = y;
    to->z = z;
}

static inline void v3_sum(RwV3d *to, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    to->x = x;
    to->y = y;
    to->z = z;
}

static inline void wrap(float *phase)
{
    while (*phase >= 4.0f)
        *phase -= 4.0f;
}

static inline void view_transform(RwMatrix *to, RpAtomic *atomic)
{
    RwMatrix *view = &((RwCamera *)render_camera)->view_matrix;

    RwMatrixMultiply(to, RwFrameGetLTM(atomic->frame), view);
}

static inline void view_transform2(RwMatrix **to, RpAtomic *atomic)
{
    RwMatrix *view = &((RwCamera *)render_camera)->view_matrix;

    RwMatrixMultiply(*to, RwFrameGetLTM(atomic->frame), view);
}

static inline RwMatrix *camera_view(RwCamera *camera)
{
    return &camera->view_matrix;
}

int fx_static_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
{
    FxStaticInstance *growth;
    float x, y, s, c, nx, ny;
    int step;
    RpGeometry *geometry;
    MeshInstanceData *data;
    char *base;
    int count;
    unsigned int flags;
    unsigned int cached;
    float *sphere, *plane;
    int visible;
    int vis;
    unsigned int i;
    MeshChangeRecord *drec;
    ModelInstance *inst = instance;
    RwMatrix **out = matrix_out;
    RpAtomic *atom;
    int *visiblep;
    char *off;

    atom = inst->atomic;
    growth = fx_static_find_instance(atom);
    if (growth != 0) {
        do {
        growth->phase_x = growth->step_x + growth->phase_x;
        growth->phase_y = growth->step_y + growth->phase_y;
        growth->phase_z = growth->step_z + growth->phase_z;
        } while (0);
        while (growth->phase_x >= 4.0f)
            growth->phase_x -= 4.0f;
        while (growth->phase_y >= 4.0f)
            growth->phase_y -= 4.0f;
        while (growth->phase_z >= 4.0f)
            growth->phase_z -= 4.0f;
        {
            step = (int)(growth->gloss_turn * 2048.0f / 6.2831855f);
            x = growth->gloss_offset_x;
            y = growth->gloss_offset_y;
            c = cos_table[step & 0x7ff];
            s = sin_table[step & 0x7ff];
            growth->gloss_offset_x = c * x - s * y;
            growth->gloss_offset_y = s * x + c * y;
        }
        {
            step = (int)(growth->highlight_turn * 2048.0f / 6.2831855f);
            x = growth->highlight_offset_x;
            y = growth->highlight_offset_y;
            c = cos_table[step & 0x7ff];
            s = sin_table[step & 0x7ff];
            growth->highlight_offset_x = c * x - s * y;
            growth->highlight_offset_y = s * x + c * y;
        }
    }
    if (growth->gloss_texture)
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *growth->gloss_texture);
    if (growth->mask_texture)
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *growth->mask_texture);
    if (growth->highlight_texture)
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *growth->highlight_texture);
    do {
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
    } while (0);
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
        pf = inst->mesh->word6 | (((unsigned char)geometry->flags & 0x9f) << 16)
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
                if (drec->instance_b != crec->b)
                    inst->flags |= 4;
                else if (drec->instance_a != crec->a)
                    inst->flags |= 4;
            }
        }
    } } while (0);
    do {
        int mask = -2;
        geometry->lock_flags = 0;
        atom->instance_flags = (int)atom->instance_flags & mask;
    } while (0);
    inst->flags &= ~1u;
    do {
        RwMatrix *view = &((RwCamera *)render_camera)->view_matrix;
        RwMatrixMultiply(*out, RwFrameGetLTM(atom->frame), view);
    } while (0);
    /* nudge: a loop boundary before the visiblep copy lets the scheduler put visible = 2 in the call's delay
     * slot, as the original's */
    DEBUG_STUB();
    do {
    visiblep = &visible;
    visible = 2;
    sphere = rw_bounding_sphere_world(atom);
    plane = (float *)(render_camera + camera_frustum_offset + 0x60);
    for (i = 6; i--; plane += 5) {
        if (sphere[0] * plane[0] + sphere[1] * plane[1] + sphere[2] * plane[2] - plane[3] > -sphere[3]) {
            *visiblep = 1;
            break;
        }
    }
    } while (0);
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
