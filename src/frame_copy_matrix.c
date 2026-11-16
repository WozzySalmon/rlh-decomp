/* frame_copy_matrix 0x1073c0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the three
 * rows after the first read and written through a pointer each (y and z; x direct)).
 * Copies the three direction rows and the
 * position (x, y, z of each; the fourth words stay) of a matrix, then
 * clears its update bits with RwMatrixUpdate. */
#include "joint_pose.h"

void frame_copy_matrix(RwMatrix *to, void *from)
{
    RwMatrix *f = (RwMatrix *)from;
    /* the original keeps a pointer to each of the rows after the first (its y and z are read off them) */
    RwV3d *fu = &f->up, *fa = &f->at, *fp = &f->pos;
    RwV3d *tu = &to->up, *ta = &to->at, *tp = &to->pos;

    to->right.x = f->right.x; to->right.y = f->right.y; to->right.z = f->right.z;
    to->up.x = f->up.x; tu->y = fu->y; tu->z = fu->z;
    to->at.x = f->at.x; ta->y = fa->y; ta->z = fa->z;
    to->pos.x = f->pos.x; tp->y = fp->y; tp->z = fp->z;
    RwMatrixUpdate(to);
}
