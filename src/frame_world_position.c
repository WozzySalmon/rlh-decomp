/* frame_world_position 0x1cfcb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * position is copied through a pointer to m->pos, three float copies, not *out = m->pos's block copy).
 * Writes the world position (translation of the cached world matrix) of a RenderWare frame into `out`.
 * The export's range also holds matrix_to_4x4 (0x1cfcf0), written below. */
#include "renderware.h"

void frame_world_position(void *frame, RwV3d *out)
{
    RwMatrix *m = RwFrameGetLTM(frame);
    RwV3d *pos = &m->pos;

    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
}

/* matrix_to_4x4 0x1cfcf0 (no export entry: the export folds it into frame_world_position's range, so it is
 * written here, right after it, and compared as part of it). Writes a RenderWare matrix as a packed 4x4 of floats:
 * the four rows, with the last column 0, 0, 0, 1 (verified from the words). matrix_copy_rows (0x1cfd90) is a
 * two-word jump into it with the frame's matrix (research/ghidra-boundaries.txt). */
void matrix_to_4x4(RwMatrix *m, float *out)
{
    RwV3d pos;

    out[0] = m->right.x;
    out[1] = m->right.y;
    out[2] = m->right.z;
    out[3] = 0.0f;
    out[4] = m->up.x;
    out[5] = m->up.y;
    out[6] = m->up.z;
    out[7] = 0.0f;
    out[8] = m->at.x;
    out[9] = m->at.y;
    out[10] = m->at.z;
    out[11] = 0.0f;
    pos = m->pos;
    out[12] = pos.x;
    out[13] = pos.y;
    out[14] = pos.z;
    out[15] = 1.0f;
}
