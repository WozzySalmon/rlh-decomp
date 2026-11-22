/* effect_set_matrix 0x17d910: UNCHECKED (match_check.py: NO MATCH, 31 words differ, ours 115 words, original 116;
 * the flag word's load and the 1.0's register, and the position compare's branches; 2026-11-22: an 8-byte aligned
 * bitfield view of EffectInstance's +0x6e flags (a file-local copy of the struct) took it to 8 words, not kept:
 * one definition per struct, and a bitfield in effect.h would change every flags user).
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
    /* the flags (+0x6e, bit 1) are tested through a 64-bit load at +0x68 (bit 49), and set with a 64-bit
     * read-modify-write (verified: ld, dsll32) */
    if (*(unsigned long *)&e->section & ((unsigned long)EFFECT_PREV_VALID << 48)) {
        dst = e->prev_pos;
        i = 3;
        src = &e->matrix[12];
        for (; i != -1; i--)
            *dst++ = *src++;
    }
    /* nudge: loading 1.0f after matrix[0] places it in $f2 and leaves matrix[0] in $f1; wrapping each row's w
     * store in do { ... } while (0) keeps the scheduler from moving it ahead of the row's z store */
    e->matrix[0] = matrix->right.x;
    one = 1.0f;
    e->matrix[1] = matrix->right.y;
    e->matrix[2] = matrix->right.z;
    do {
        e->matrix[3] = 0.0f;
    } while (0);
    e->matrix[4] = matrix->up.x;
    e->matrix[5] = matrix->up.y;
    e->matrix[6] = matrix->up.z;
    do {
        e->matrix[7] = 0.0f;
    } while (0);
    e->matrix[8] = matrix->at.x;
    e->matrix[9] = matrix->at.y;
    e->matrix[10] = matrix->at.z;
    do {
        e->matrix[11] = 0.0f;
    } while (0);
    e->matrix[12] = matrix->pos.x;
    e->matrix[13] = matrix->pos.y;
    e->matrix[14] = matrix->pos.z;
    do {
        e->matrix[15] = one;
    } while (0);
    /* nudge: comparing matrix->pos avoids forwarding the matrix[12..14] stores into extra float registers */
    if (e->prev_pos[0] != matrix->pos.x || e->prev_pos[1] != matrix->pos.y
        || matrix->pos.z != e->prev_pos[2]) {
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
