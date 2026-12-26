/* attach_world_position 0x192850: Refreshes the attachment's cached parent matrix and works out only the attached
 * actor's world position.
 * The transform is the same inlined scale-and-add point as
 * attach_world_matrix's found the shape; the helpers below are
 * copies of that file's).
 * Written this way to match: the transform is attach_world_matrix's inlined scale-and-add point's
 * finding). */
#include "attach.h"

void attach_world_position(Attach *attach)
{
    attach_matrix(attach);
    attach_point(&attach->world.pos, &attach->child->pos, &attach->parent_matrix);
}
