/* frame_set_matrix 0x1cfc18: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * destination row goes through a pointer local, which gives the original's addiu row base and 4(base)/8(base)
 * stores).
 * Copies a matrix's rotation rows and position (not its flag and pad words) into a RenderWare frame's matrix, then calls RwMatrixUpdate on it. */
#include "renderware.h"

void frame_set_matrix(RwMatrix *source, void *frame_matrix)
{
    RwMatrix *out = frame_matrix;
    RwV3d *row;

    row = &out->right;
    row->x = source->right.x; row->y = source->right.y; row->z = source->right.z;
    row = &out->up;
    row->x = source->up.x; row->y = source->up.y; row->z = source->up.z;
    row = &out->at;
    row->x = source->at.x; row->y = source->at.y; row->z = source->at.z;
    row = &out->pos;
    row->x = source->pos.x; row->y = source->pos.y; row->z = source->pos.z;
    RwMatrixUpdate(out);
}
