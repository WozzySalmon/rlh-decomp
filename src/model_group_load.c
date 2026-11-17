/* model_group_load 0x1bec18: UNCHECKED (match_check.py: NO MATCH, 1359 words differ, ours 1780 words, original
 * 1910; the pieces are the original's shape (axis parse, rows, rigid inverse, scale switch) and everything up to
 * +0x3c8 is the original's instruction for instruction apart from the record->clump load, three src/dst spill
 * slots and the branches' offsets. What is left (open): the original keeps a copy of the first two rows' whole name
 * parse per group branch and merges only the third name's (33 letter tests: 3 per branch), and its register
 * allocation rotates per branch, so GCC shares more of the second row's parse here than the original does; ours is
 * 130 words short, and the rigid inverse's schedule differs).
 * Loads one model group of the level (verified from the words; the port's match-log.md has the same account). The
 * record's word 0 is the model's path, word 2 the group number, words 10..12 a vector copied into the group record
 * (+0x68), word 9 the scale handed to model_group_measure. A group whose clump slot is full returns at once (the first
 * model loaded stays). The path goes through the path hook (a null pointer in the image: open) and is opened from the
 * level file's memory chunk when one is given, else from the disc. The clump is read inside render layer 9, the
 * group's record is filled (name from the path's file name without directory or extension, at most 19 characters;
 * animation callbacks; morph targets; hierarchy), then the axis matrix at record +0x80 is built from three of the
 * two-character axis names ("+r" ...) that depend on the group (the three names are read as an axis vector each; the
 * third is negated into the right row, the position row is zero) and inverted as a rigid transform (transposed
 * rotation, the position row -(p R)); then the box is measured (model_group_measure), the scale stored, three words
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

/* The axis vector of a two-character name into V (R is the scratch the negation goes through): the letter picks r = (0,0,1),
 * b = (0,1,0), g = (-1,0,0) (any other letter leaves V as it was), a leading '-' negates (inferred from the words). */
#define AXIS_LETTER(V, name) \
    if ((name)[1] == 'r') { \
        V.x = 0.0f; V.z = 1.0f; V.y = 0.0f; \
    } else if ((name)[1] == 'b') { \
        V.x = 0.0f; V.y = 1.0f; V.z = 0.0f; \
    } else if ((name)[1] == 'g') { \
        V.y = 0.0f; V.x = -1.0f; V.z = 0.0f; \
    }

#define AXIS_NEG(V, R, name) \
    if ((name)[0] == '-') { \
        R.x = -V.x; R.y = -V.y; R.z = -V.z; \
        V.x = R.x; V.y = R.y; V.z = R.z; \
    }

#define AXIS_PARSE(V, R, name) \
    { AXIS_LETTER(V, name) AXIS_NEG(V, R, name) }

/* The three names of a group: the first two become the at and up rows (parsed and signed in the arm), the third
 * (in third) its letter only, its sign and the right row after the chain (verified: the original tests each name's
 * letter three times per branch, its sign only once after the chain). */
#define AXES(A, B, C) \
    { const char *sa = A; const char *sb = B; third = C; \
      ROW(m->at, sa) \
      ROW(m->up, sb) \
      AXIS_LETTER(w, third) }

/* One row of the matrix from a name. */
#define ROW(row, name) \
    { AXIS_PARSE(v, r, name) \
      t.x = v.x; t.y = v.y; t.z = v.z; \
      { RwV3d *d = &row; d->x = t.x; d->y = t.y; d->z = t.z; } }

void model_group_load(LevelRecord *record, int a1, LevelChunk *chunk)
{
    int g;
    register unsigned int rec_at asm("$4");  /* pinned: a0 is the original's g x the record's size, the same
                                             * register its mult writes; here as the address offset */
    register ModelRecord *rec asm("$20");   /* pinned: the original keeps the record in s4 and the group array's
                                             * base in s3; the allocator's priority order hands s3 to the record
                                             * otherwise, and every use of either is then wrong */
    char path[208];
    RwV3d t, v, r, w, wr;
    RwV3d c0, c1, c2, n, s2, s1, p0, p1, p2;
    float scale;
    void *stream;
    unsigned int layer_before;
    void *clump;
    char *p;
    char *base;
    int len;
    void *frame;
    float rscale;
    float *src;
    float *dst;
    int i;
    register AxisMatrix *m asm("$5");       /* pinned: the original keeps the matrix pointer in a1 and the three
                                             * axis strings behind it in a3/t0/t1; unpinned, the allocator puts the
                                             * matrix in a3 and the strings one register later (a4/t0/t1/t2) */
    const char *third;

    g = record->word[2];
    rec_at = g * sizeof(ModelRecord);
    rec = (ModelRecord *)((char *)model_records + rec_at);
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
    clump = RpClumpStreamRead(stream);
    rec->start_record = record;
    rec->clump = clump;
    if ((unsigned int)(g - 149) < 18U)
        RpMaterialSetTexture(model_first_material(clump), 0);

    base = path;
    p = path;
    if (*p != 0 && *p != '.') {
        do {
            if (*p == '/' || *p == '\\')
                base = p + 1;
            p++;
            if (*p == 0)
                break;
        } while (*p != '.');
    }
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

    if (g == 0x86 || g == 0x2b4 || g == 0x7f) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_pos_r, model_axis_pos_b, model_axis_pos_g)
    } else if (g == 0x3b) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_neg_r, model_axis_neg_b, model_axis_pos_g)
    } else if (g == 0x4e) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_neg_g, model_axis_pos_r, model_axis_pos_b)
    } else if ((unsigned int)(g - 0x4f) < 2) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_pos_b, model_axis_pos_r, model_axis_neg_g)
    } else if ((unsigned int)(g - 0x2cf) < 3) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_pos_b, model_axis_pos_r, model_axis_pos_g)
    } else if (rec->root_motion != 0) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_neg_b, model_axis_pos_r, model_axis_pos_g)
    } else if (g == 0x66 || g == 0x236 || g == 0x237 || g == 0x6f || g == 0x230 || (unsigned int)(g - 0xa7) < 0x55) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_neg_b, model_axis_pos_r, model_axis_pos_g)
    } else if (g == 0xe || g == 0x52 || g == 0xf || g == 0x41) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_neg_r, model_axis_pos_b, model_axis_neg_g)
    } else if (g == 0x7c) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_pos_b, model_axis_pos_r, model_axis_pos_g)
    } else if (g == 0x2c3) {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_neg_b, model_axis_pos_r, model_axis_pos_g)
    } else {
        m = (AxisMatrix *)model_groups[g].frame;
        AXES(model_axis_pos_r, model_axis_pos_b, model_axis_pos_g)
    }

    AXIS_NEG(w, wr, third)
    v.x = w.x; v.y = w.y; v.z = w.z;
    t.x = -v.x; t.y = -v.y; t.z = -v.z;
    m->right.x = t.x; m->right.y = t.y; m->right.z = t.z;
    m->pos.x = 0.0f;
    m->pos.y = 0.0f;
    m->pos.z = 0.0f;

    /* the rigid inverse: transpose the rotation, the position row becomes -(p R) */
    {
        RwV3d *d;
        c0.x = m->right.x; c0.y = m->up.x; c0.z = m->at.x;
        c1.x = m->right.y; c1.y = m->up.y; c1.z = m->at.y;
        c2.x = m->right.z; c2.y = m->up.z; c2.z = m->at.z;
        p0.x = m->pos.x * c0.x; p0.y = m->pos.x * c0.y; p0.z = m->pos.x * c0.z;
        p1.x = m->pos.y * c1.x; p1.y = m->pos.y * c1.y; p1.z = m->pos.y * c1.z;
        s1.x = p0.x + p1.x; s1.y = p0.y + p1.y; s1.z = p0.z + p1.z;
        p2.x = m->pos.z * c2.x; p2.y = m->pos.z * c2.y; p2.z = m->pos.z * c2.z;
        s2.x = s1.x + p2.x; s2.y = s1.y + p2.y; s2.z = s1.z + p2.z;
        n.x = -s2.x; n.y = -s2.y; n.z = -s2.z;
        d = &m->right; d->x = c0.x; d->y = c0.y; d->z = c0.z;
        d = &m->up; d->x = c1.x; d->y = c1.y; d->z = c1.z;
        d = &m->at; d->x = c2.x; d->y = c2.y; d->z = c2.z;
        d = &m->pos; d->x = n.x; d->y = n.y; d->z = n.z;
    }
    m->pad3 = 1.0f;
    m->pad0 = 0.0f;
    m->pad1 = 0.0f;
    m->pad2 = 0.0f;

    rscale = *(float *)&record->word[9];
    model_group_measure(rec, stream, rscale);
    if (g == 0x5c)
        rec->centre.z = 0.0f;
    rec->scale = rscale;
    dst = (float *)rec->unknown_68;
    src = (float *)&record->word[10];
    for (i = 2; i >= 0; i--)
        *dst++ = *src++;
    RwStreamClose(stream, chunk);
    *(int *)((char *)rec + 0x60) = mem_layer_pop(9) - layer_before;   /* rec->load_bytes; through a cast: the field's form reorders the stores */
    model_groups_loaded++;

    scale = 1.0f;
    switch (g) {
    case 0x28: case 0x3d: case 0x3e: case 0x3f: case 0x47: case 0x48: case 0x49: case 0x4a:
    case 0x4b: case 0x4c: case 0x57: case 0x58:
        scale = 2.0f;
        break;
    case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2f: case 0x30: case 0x31:
    case 0x32: case 0x33: case 0x34: case 0x35: case 0x39: case 0x3a: case 0x3b: case 0x3c:
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x4d:
    case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55:
    case 0x56:
    default:
        scale = 1.0f;
        break;
    case 0x2e:
        scale = 5.0f;
        break;
    case 0x36: case 0x37: case 0x38:
        scale = 4.0f;
        break;
    }
    RpClumpForAllAtomics(clump, model_scale_atomic_cb, &scale);
}
