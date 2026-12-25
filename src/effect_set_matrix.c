/* effect_set_matrix 0x17d910: byte for byte the original's (match_check.py: MATCH, 2026-12-24, built as C++, since
 * the matrix and the kept position are volatile, the flags are bit-fields, and the copy counts from 3 down to -1).
 * Sets a live effect's matrix (each row's fourth word 0, the last one's 1), after keeping
 * the position it had (verified). When the position differs from the kept one it asks for the world section it is in,
 * with the last as a hint. The first time, the position itself is what is kept. Returns 0, or 2 for a dead handle.
 * Counted as forced for its volatile vectors, but they are probably the original's own (inferred: every word is stored
 * and loaded again in the order written, as in emitter_spawn and maths.h's helpers). Marked so, 2026-12-24. */
/* the locals of sibling inline helpers share stack slots, as only C++ does it */
#define BUILT_AS_CXX
#include "effect.h"
#include "path.h"

/* an effect instance's flag word as this function reads it: bits of the 8-byte word at +0x68 (verified: ld and a mask) */
typedef struct {
    char unknown_00[0x68];              /* +0x00 EffectInstance's fields before +0x68 (effect.h), unused through this
                                         * view (verified) */
    int section;
    unsigned int generation : 16;
    unsigned int in_frame : 1;          /* EFFECT_IN_FRAME */
    unsigned int prev_valid : 1;        /* EFFECT_PREV_VALID */
    unsigned int rest : 14;
} __attribute__((aligned(8))) EffectBits;
#define BITS(e) ((EffectBits *)(e))

/* a word of the matrix or of the kept position */
#define MATRIX(e) ((volatile float *)(e)->matrix)
#define KEPT(e) ((volatile float *)(e)->prev_pos)

static __inline__ void copy_vec4(volatile float *to, volatile float *from)
{
    volatile float *t = to;
    int n = 3;
    volatile float *f = from;

    for (; n != -1; n--)
        *t++ = *f++;
}

int effect_set_matrix(int handle, RwMatrix *matrix)
{
    EffectInstance *e = effect_ptr_from_handle(handle);

    if (!e)
        return 2;
    if (BITS(e)->prev_valid)
        copy_vec4(e->prev_pos, &e->matrix[12]);
    MATRIX(e)[0] = matrix->right.x;
    MATRIX(e)[1] = matrix->right.y;
    MATRIX(e)[2] = matrix->right.z;
    MATRIX(e)[3] = 0.0f;
    MATRIX(e)[4] = matrix->up.x;
    MATRIX(e)[5] = matrix->up.y;
    MATRIX(e)[6] = matrix->up.z;
    MATRIX(e)[7] = 0.0f;
    MATRIX(e)[8] = matrix->at.x;
    MATRIX(e)[9] = matrix->at.y;
    MATRIX(e)[10] = matrix->at.z;
    MATRIX(e)[11] = 0.0f;
    MATRIX(e)[12] = matrix->pos.x;
    MATRIX(e)[13] = matrix->pos.y;
    MATRIX(e)[14] = matrix->pos.z;
    MATRIX(e)[15] = 1.0f;
    if (KEPT(e)[0] != MATRIX(e)[12] || KEPT(e)[1] != MATRIX(e)[13] || KEPT(e)[2] != MATRIX(e)[14]) {
        RwV3d point;
        int section;

        point.x = MATRIX(e)[12];
        point.y = MATRIX(e)[13];
        point.z = MATRIX(e)[14];
        section = world_section_at_fn(&point, e->section);
        if (section != -1)
            e->section = section;
    }
    if (!BITS(e)->prev_valid) {
        copy_vec4(e->prev_pos, &e->matrix[12]);
        BITS(e)->prev_valid = 1;
    }
    return 0;
}
