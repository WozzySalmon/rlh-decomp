/* frame_assign_matrix 0x1cfda0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Copies a matrix's three rotation rows and its
 * position (x, y, z of each; the fourth words stay) into another RenderWare
 * matrix, then clears its update bits with RwMatrixUpdate. The argument order
 * is frame_set_matrix's with the source and the destination swapped. */
#include "renderware.h"

void frame_assign_matrix(RwMatrix *out, RwMatrix *source)
{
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
