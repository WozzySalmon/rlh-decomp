/* attach_matrix 0x192418: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two mode arms
 * each read the parent's attachment record into one variable that feeds both the test and the path_point_position
 * argument, and the 64-byte copy goes through an 8-aligned twin of RwMatrix (ld/sd pairs)).
 * Refreshes an attachment's cached parent matrix:
 * the parent's joint (mode 1), else the parent's own matrix (mode 2),
 * else the identity. The two modes each pick the parent's matrix through
 * its attachment record (its own matrix when there is none) and share one
 * copy, so the parent's record is read in each (verified: the original's
 * two loads of +0xa4, and the gotos' labels in its layout). */
#include "attach.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so the copy is ld/sd pairs as
 * in the original. */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void attach_matrix(Attach *attach)
{
    Actor *parent;
    void *parent_attach;
    AlignedMatrix *src;

    if (attach->flags & ATTACH_JOINT) {
        if (actor_joint_world_matrix(attach->parent, attach->joint, &attach->parent_matrix))
            return;
        parent = attach->parent;
        parent_attach = parent->attach;
        if (parent_attach != 0)
            goto call;
        src = (AlignedMatrix *)&parent->right;
        goto copy;
    }
    if (!(attach->flags & ATTACH_PARENT))
        goto identity;
    parent = attach->parent;
    parent_attach = parent->attach;
    if (parent_attach == 0)
        goto right;
call:
    src = (AlignedMatrix *)path_point_position(parent_attach);
    goto copy;
right:
    src = (AlignedMatrix *)&parent->right;
copy:
    *(AlignedMatrix *)&attach->parent_matrix = *src;
    return;
identity:
    matrix_identity(&attach->parent_matrix);
}
