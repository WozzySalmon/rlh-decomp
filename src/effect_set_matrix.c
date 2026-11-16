/* effect_set_matrix 0x17d910: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the flags
 * word is read and written as the 64-bit word it shares with section (the original's ld/dli/dsll32), the position
 * copy is a count-down pointer loop, 1.0 is set before the stores, and compiler barriers (nudges) keep the
 * original's store/load order).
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
    asm volatile("" ::: "memory");   /* nudge: the original stores the w word after the z word */
    e->matrix[3] = 0.0f;
    e->matrix[4] = matrix->up.x;
    e->matrix[5] = matrix->up.y;
    e->matrix[6] = matrix->up.z;
    asm volatile("" ::: "memory");   /* nudge: the original stores the w word after the z word */
    e->matrix[7] = 0.0f;
    e->matrix[8] = matrix->at.x;
    e->matrix[9] = matrix->at.y;
    e->matrix[10] = matrix->at.z;
    asm volatile("" ::: "memory");   /* nudge: the original stores the w word after the z word */
    e->matrix[11] = 0.0f;
    e->matrix[12] = matrix->pos.x;
    e->matrix[13] = matrix->pos.y;
    e->matrix[14] = matrix->pos.z;
    asm volatile("" ::: "memory");   /* nudge: the original stores the w word after the z word */
    e->matrix[15] = one;
    asm volatile("" ::: "memory"); /* nudge: the original reloads the position it just stored, so the stores are not forwarded to the compare */
    if (e->prev_pos[0] != e->matrix[12] || e->prev_pos[1] != e->matrix[13] || e->prev_pos[2] != e->matrix[14]) {
        asm volatile("" ::: "memory"); /* nudge: the original reloads the position for the call's point */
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
        asm volatile("" ::: "memory"); /* nudge: the original reloads the flags word here */
        *(unsigned long *)&e->section |= (unsigned long)EFFECT_PREV_VALID << 48;
    }
    return 0;
}
