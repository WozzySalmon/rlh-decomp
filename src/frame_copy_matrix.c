/* frame_copy_matrix 0x1073c0: copies the three direction rows and the
 * position (x, y, z of each; the fourth words stay) of a matrix, then
 * clears its update bits with RwMatrixUpdate. */
#include "joint_pose.h"

void frame_copy_matrix(RwMatrix *to, void *from)
{
    RwMatrix *f = (RwMatrix *)from;

    to->right.x = f->right.x; to->right.y = f->right.y; to->right.z = f->right.z;
    to->up.x = f->up.x; to->up.y = f->up.y; to->up.z = f->up.z;
    to->at.x = f->at.x; to->at.y = f->at.y; to->at.z = f->at.z;
    to->pos.x = f->pos.x; to->pos.y = f->pos.y; to->pos.z = f->pos.z;
    RwMatrixUpdate(to);
}
