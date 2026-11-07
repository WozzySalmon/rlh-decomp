/* attach_matrix 0x192418: refreshes an attachment's cached parent matrix:
 * the parent's joint (mode 1), else the parent's own matrix (mode 2),
 * else the identity. */
#include "attach.h"

void attach_matrix(Attach *attach)
{
    Actor *parent;
    RwMatrix *src;

    if (attach->flags & ATTACH_JOINT) {
        if (actor_joint_world_matrix(attach->parent, attach->joint, &attach->parent_matrix))
            return;
    } else if (!(attach->flags & ATTACH_PARENT)) {
        matrix_identity(&attach->parent_matrix);
        return;
    }
    parent = attach->parent;
    if (parent->attach != 0)
        src = (RwMatrix *)path_point_position(parent->attach);
    else
        src = (RwMatrix *)&parent->right;
    attach->parent_matrix = *src;
}
