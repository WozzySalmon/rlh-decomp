/* attach_world_position 0x192850: refreshes the attachment's cached
 * parent matrix and works out only the attached actor's world position. */
#include "attach.h"

void attach_world_position(Attach *attach)
{
    attach_matrix(attach);
    attach_transform(&attach->world.pos, &attach->child->pos, &attach->parent_matrix, 1);
}
