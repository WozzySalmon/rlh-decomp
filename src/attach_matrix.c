/* attach_matrix 0x192418: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since each mode arm
 * reads the parent's attachment record once for both its test and the path_point_position argument, and the
 * 64-byte copy goes through an 8-aligned twin of RwMatrix (ld/sd pairs)).
 * Refreshes an attachment's cached parent matrix: the parent's joint (mode 1), else the parent's own matrix
 * (mode 2), else the identity. Both modes pick the parent's matrix through its attachment record (its own
 * matrix when there is none) and copy it. The two arms end alike, and GCC merges their identical tails into
 * the one call and one copy the original's code has (verified: the original's two loads of +0xa4, and one
 * path_point_position call and one copy reached from both arms). */
#include "attach.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so the copy is ld/sd pairs as
 * in the original. */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void attach_matrix(Attach *attach)
{
    AlignedMatrix *src;

    if (attach->flags & ATTACH_JOINT) {
        if (actor_joint_world_matrix(attach->parent, attach->joint, &attach->parent_matrix))
            return;
        if (attach->parent->attach != 0)
            src = (AlignedMatrix *)path_point_position(attach->parent->attach);
        else
            src = (AlignedMatrix *)&attach->parent->right;
        *(AlignedMatrix *)&attach->parent_matrix = *src;
        return;
    } else if (attach->flags & ATTACH_PARENT) {
        if (attach->parent->attach != 0)
            src = (AlignedMatrix *)path_point_position(attach->parent->attach);
        else
            src = (AlignedMatrix *)&attach->parent->right;
        *(AlignedMatrix *)&attach->parent_matrix = *src;
        return;
    } else {
        matrix_identity(&attach->parent_matrix);
    }
}
