/* model_group_load 0x1bec18: byte for byte the original's (match_check.py: MATCH, 2026-12-24, the axis matrix built
 * by an inline function of three axis names, called in each group test, with its vectors in the function and set by
 * small helpers; the compiler merges the copies' ends by itself).
 * Loads one model group of the level (verified from the words; the port's match-log.md has the same account). The
 * record's word 0 is the model's path, word 2 the group number, words 10..12 a vector copied into the group record
 * (+0x68), word 9 the scale handed to model_group_measure. A group whose clump slot is full returns at once (the first
 * model loaded stays). The path goes through the path hook (a null pointer in the image: open) and is opened from the
 * level file's memory chunk when one is given, else from the disc. The clump is read inside render layer 9, the
 * group's record is filled (name from the path's file name without directory or extension, at most 19 characters;
 * animation callbacks; morph targets; hierarchy), then the axis matrix at record +0x80 is built by set_axes from three
 * axis names ("+r" ...) that depend on the group, and inverted; the original has that code once per group test, and the
 * compiler merged the ends (verified; an inline function of the original's: inferred, its vectors come out only so). Then
 * the box is measured (model_group_measure), the scale stored, three words
 * copied, the stream closed, the layer's size stored, the loaded count raised, and a per-group scale (2, 4, 5 or 1,
 * by a 49-entry jump table) passed to the atomics callback 0x1bebc8 (verified words; the callback's role is open). */
#include "level_data.h"
#include "model.h"
#include "mem.h"
#include "engine_init.h"
#include "system.h"

OWN(0x410508, int model_groups_loaded);   /* loaded model groups (verified: model_group_load adds 1, model_group_free takes 1) */

/* The group record's frame (record +0x80, 0x365140 + group x 0xc0) as RenderWare's matrix rows, each 16 bytes (verified). */
typedef struct AxisMatrix {
    RwV3d right; float pad0;
    RwV3d up;    float pad1;
    RwV3d at;    float pad2;
    RwV3d pos;   float pad3;
} AxisMatrix;

/* A vector as the original keeps one: 16 bytes, the last word unused (the frame's slots). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* Group g's axis matrix. */
#define AXES_OF(g) ((AxisMatrix *)model_groups[g].frame)

static __inline__ void set_vec(RwV3d *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void copy_vec(RwV3d *out, RwV3d *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void negate_vec(RwV3d *out, RwV3d *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void add_vec(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void scale_vec(RwV3d *out, RwV3d *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

/* The unit vector of a two-character axis name into V: the letter picks r = (0,0,1), b = (0,1,0), g = (-1,0,0) (any other
 * letter leaves V as it was), then a leading '-' negates it, through R (inferred from the words). */
#define AXIS_LETTER(V, name) \
    if ((name)[1] == 'r') { \
        set_vec(&V.v, 0.0f, 0.0f, 1.0f); \
    } else if ((name)[1] == 'b') { \
        set_vec(&V.v, 0.0f, 1.0f, 0.0f); \
    } else if ((name)[1] == 'g') { \
        set_vec(&V.v, -1.0f, 0.0f, 0.0f); \
    }
#define AXIS_NEG(V, R, name) \
    if ((name)[0] == '-') { \
        negate_vec(&R.v, &V.v); \
        copy_vec(&V.v, &R.v); \
    }

/* Inverts a rotation and a position: the rotation transposed, the position row -(p R); the rows' last words 0, 0, 0, 1. */
static __inline__ void invert_rigid(AxisMatrix *m)
{
    PaddedVec c0, c1, c2, n, s2, s1, p0, p1, p2;

    set_vec(&c0.v, m->right.x, m->up.x, m->at.x);
    set_vec(&c1.v, m->right.y, m->up.y, m->at.y);
    set_vec(&c2.v, m->right.z, m->up.z, m->at.z);
    scale_vec(&p0.v, &c0.v, m->pos.x);
    scale_vec(&p1.v, &c1.v, m->pos.y);
    add_vec(&s1.v, &p0.v, &p1.v);
    scale_vec(&p2.v, &c2.v, m->pos.z);
    add_vec(&s2.v, &s1.v, &p2.v);
    negate_vec(&n.v, &s2.v);
    copy_vec(&m->right, &c0.v);
    copy_vec(&m->up, &c1.v);
    copy_vec(&m->at, &c2.v);
    copy_vec(&m->pos, &n.v);
    m->pad0 = 0.0f;
    m->pad1 = 0.0f;
    m->pad2 = 0.0f;
    m->pad3 = 1.0f;
}

/* A matrix whose rows are three named axes (the third negated into right) at no position, inverted. */
static __inline__ void set_axes(AxisMatrix *m, const char *at, const char *up, const char *right)
{
    PaddedVec t, v, r, w, wr;

    AXIS_LETTER(v, at)
    AXIS_NEG(v, r, at)
    copy_vec(&t.v, &v.v);
    copy_vec(&m->at, &t.v);
    AXIS_LETTER(v, up)
    AXIS_NEG(v, r, up)
    copy_vec(&t.v, &v.v);
    copy_vec(&m->up, &t.v);
    AXIS_LETTER(w, right)
    AXIS_NEG(w, wr, right)
    copy_vec(&v.v, &w.v);
    negate_vec(&t.v, &v.v);
    copy_vec(&m->right, &t.v);
    set_vec(&m->pos, 0.0f, 0.0f, 0.0f);
    invert_rigid(m);
}

void model_group_load(LevelRecord *record, int a1, LevelChunk *chunk)
{
    int g;
    ModelRecord *rec;
    char path[208];
    float scale;
    void *stream;
    unsigned int layer_before;
    void *clump;
    char *p;
    char *base;
    int len;                     /* the name's length; then counts the vector's words */
    void *frame;
    float rscale;
    float *src;
    float *dst;

    g = record->word[2];
    rec = &model_records[g];
    if (rec->clump != 0)
        return;
    strcpy(path, (char *)record->word[0]);
    if (model_path_hook(path, model_file_extension) != 0)
        return;
    if (chunk != 0)
        stream = RwStreamOpen(3, 1, chunk);
    else
        stream = stream_open_cdrom_path(path, 1);
    if (stream == 0)
        return;
    layer_before = mem_layer_push(9, 0);
    RwStreamFindChunk(stream, 16, 0, 0);
    RwImageSetPath("Textures/");
    rec->clump = clump = RpClumpStreamRead(stream);
    rec->start_record = record;
    if (g >= 149 && g <= 166)
        RpMaterialSetTexture(model_first_material(clump), 0);

    base = path;
    for (p = path; *p != 0 && *p != '.'; p++)
        if (*p == '/' || *p == '\\')
            base = p + 1;
    if (*p == '.')
        len = p - base;
    else
        len = strlen(base);
    if (len > 19)
        len = 19;
    memcpy(rec->name, base, len);
    model_load_anim.clump = clump;
    rec->name[len] = 0;
    model_load_anim.group = g;
    rec->frame_anims = anim_setup_callbacks(&model_load_anim);
    rec->interp = 0;
    rec->multi_morph = model_clump_max_morph_targets(clump) >= 2;
    frame = anim_find_frame_by_id(&model_load_anim, 0x11);
    rec->root_motion = 0;
    if (frame != 0)
        rec->root_motion = rw_frame_hanim_hierarchy(frame) != 0;
    *(int *)rec->unknown_58 = 0;

    if (g == 0x86 || g == 0x2b4 || g == 0x7f)
        set_axes(AXES_OF(g), model_axis_pos_r, model_axis_pos_b, model_axis_pos_g);
    else if (g == 0x3b)
        set_axes(AXES_OF(g), model_axis_neg_r, model_axis_neg_b, model_axis_pos_g);
    else if (g == 0x4e)
        set_axes(AXES_OF(g), model_axis_neg_g, model_axis_pos_r, model_axis_pos_b);
    else if (g >= 0x4f && g <= 0x50)
        set_axes(AXES_OF(g), model_axis_pos_b, model_axis_pos_r, model_axis_neg_g);
    else if (g >= 0x2cf && g <= 0x2d1)
        set_axes(AXES_OF(g), model_axis_pos_b, model_axis_pos_r, model_axis_pos_g);
    else if (rec->root_motion != 0)
        set_axes(AXES_OF(g), model_axis_neg_b, model_axis_pos_r, model_axis_pos_g);
    else if (g == 0x66 || g == 0x236 || g == 0x237 || g == 0x6f || g == 0x230 || (g >= 0xa7 && g <= 0xfb))
        set_axes(AXES_OF(g), model_axis_neg_b, model_axis_pos_r, model_axis_pos_g);
    else if (g == 0xe || g == 0x52 || g == 0xf || g == 0x41)
        set_axes(AXES_OF(g), model_axis_neg_r, model_axis_pos_b, model_axis_neg_g);
    else if (g == 0x7c)
        set_axes(AXES_OF(g), model_axis_pos_b, model_axis_pos_r, model_axis_pos_g);
    else if (g == 0x2c3)
        set_axes(AXES_OF(g), model_axis_neg_b, model_axis_pos_r, model_axis_pos_g);
    else
        set_axes(AXES_OF(g), model_axis_pos_r, model_axis_pos_b, model_axis_pos_g);

    rscale = *(float *)&record->word[9];
    model_group_measure(rec, stream, rscale);
    if (g == 0x5c)
        rec->centre.z = 0.0f;
    rec->scale = rscale;
    dst = (float *)rec->unknown_68;
    src = (float *)&record->word[10];
    for (len = 0; len < 3; len++)
        dst[len] = src[len];
    RwStreamClose(stream, chunk);
    *(int *)((char *)&rec->load_bytes) = mem_layer_pop(9) - layer_before;
    model_groups_loaded++;

    scale = 1.0f;
    switch (g) {
    case 0x28: case 0x3d: case 0x3e: case 0x3f: case 0x47: case 0x48: case 0x49: case 0x4a:
    case 0x4b: case 0x4c: case 0x57: case 0x58:
        scale = 2.0f;
        break;
    case 0x36: case 0x37: case 0x38:
        scale = 4.0f;
        break;
    case 0x2e:
        scale = 5.0f;
        break;
    default:
        scale = 1.0f;
        break;
    }
    RpClumpForAllAtomics(clump, model_scale_atomic_cb, &scale);
}
