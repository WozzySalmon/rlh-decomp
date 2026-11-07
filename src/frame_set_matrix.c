/* frame_set_matrix 0x1cfc18: copies a matrix's rotation rows and position (not its flag and pad words) into a RenderWare frame's matrix, then calls RwMatrixUpdate on it. */
#include "maths.h"

void *RwMatrixUpdate(RwMatrix *matrix);   /* 0x23d1a8 */

void frame_set_matrix(RwMatrix *source, void *frame_matrix)
{
    RwMatrix *out = frame_matrix;

    out->right.x = source->right.x; out->right.y = source->right.y; out->right.z = source->right.z;
    out->up.x = source->up.x; out->up.y = source->up.y; out->up.z = source->up.z;
    out->at.x = source->at.x; out->at.y = source->at.y; out->at.z = source->at.z;
    out->pos.x = source->pos.x; out->pos.y = source->pos.y; out->pos.z = source->pos.z;
    RwMatrixUpdate(out);
}
