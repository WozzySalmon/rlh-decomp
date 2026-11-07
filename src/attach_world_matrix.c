/* attach_world_matrix 0x1924f0: the attached actor's world matrix: its
 * three axes and position carried through the cached parent matrix, into
 * the attachment's world matrix (only the xyz words are written). */
#include "attach.h"

void attach_world_matrix(Attach *attach)
{
    Actor *child;

    attach_matrix(attach);
    child = attach->child;
    attach_transform(&attach->world.right, &child->right, &attach->parent_matrix, 0);
    attach_transform(&attach->world.up, &child->body_pos, &attach->parent_matrix, 0);
    attach_transform(&attach->world.at, &child->forward, &attach->parent_matrix, 0);
    attach_transform(&attach->world.pos, &child->pos, &attach->parent_matrix, 1);
}
