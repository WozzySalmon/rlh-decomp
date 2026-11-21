/* effect_set_matrix 0x17d910: UNCHECKED (match_check.py: NO MATCH, 61 words differ, ours 115 words, original 116;
 * the flag word loads into a2 where the original has v0, the matrix's first word loads into f0 where the original
 * has f1, the 1.0 constant takes f3 where the original has f2, and the comparison keeps the input matrix's
 * position load).
 * The flags word is read and written as the 64-bit word it shares with section (the original's ld/dli/dsll32),
 * the position copy is a count-down pointer loop, and 1.0 is set before the stores. The position comparison reads
 * the input matrix's position, which holds the values the stores write; that keeps the earlier loads out of the
 * scheduler's way without a compiler barrier.
 * Sets a live effect's matrix (w column 0, 0, 0, 1), keeping the position of the update before; when the position
 * moved, asks for the world section it is in. 0, or 2 for a dead handle. */
#include "effect.h"
#include "path.h"

int effect_set_matrix(int handle, RwMatrix *matrix)
{
    EffectInstance *e = effect_ptr_from_handle(handle);
    RwV3d point;
    int i, section;
    float *dst, *src;
    float one;

    if (e == 0)
        return 2;
    /* inferred: the original tests the flags (+0x6e, bit 1) through a 64-bit load at +0x68 (bit 49), and sets it with a 64-bit read-modify-write */
    if (*(unsigned long *)&e->section & ((unsigned long)EFFECT_PREV_VALID << 48)) {
        dst = e->prev_pos;
        i = 3;
        src = &e->matrix[12];
        for (; i != -1; i--)
            *dst++ = *src++;
    }
    one = 1.0f;
    e->matrix[0] = matrix->right.x;
    e->matrix[1] = matrix->right.y;
    e->matrix[2] = matrix->right.z;
    e->matrix[3] = 0.0f;
    e->matrix[4] = matrix->up.x;
    e->matrix[5] = matrix->up.y;
    e->matrix[6] = matrix->up.z;
    e->matrix[7] = 0.0f;
    e->matrix[8] = matrix->at.x;
    e->matrix[9] = matrix->at.y;
    e->matrix[10] = matrix->at.z;
    e->matrix[11] = 0.0f;
    e->matrix[12] = matrix->pos.x;
    e->matrix[13] = matrix->pos.y;
    e->matrix[14] = matrix->pos.z;
    e->matrix[15] = one;
    if (e->prev_pos[0] != matrix->pos.x || e->prev_pos[1] != matrix->pos.y || e->prev_pos[2] != matrix->pos.z) {
        point.x = e->matrix[12];
        point.y = e->matrix[13];
        point.z = e->matrix[14];
        section = world_section_at_fn(&point, e->section);
        if (section != -1)
            e->section = section;
    }
    if (!(*(unsigned long *)&e->section & ((unsigned long)EFFECT_PREV_VALID << 48))) {
        dst = e->prev_pos;
        i = 3;
        src = &e->matrix[12];
        for (; i != -1; i--)
            *dst++ = *src++;
        *(unsigned long *)&e->section |= (unsigned long)EFFECT_PREV_VALID << 48;
    }
    return 0;
}
