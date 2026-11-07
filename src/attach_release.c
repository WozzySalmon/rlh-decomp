/* attach_release 0x192ad8: frees an attachment: copies its current world
 * axes into the child's own matrix, unlists the child from the parent and
 * returns the record to the pool. */
#include "attach.h"

void attach_release(Actor *parent, Actor *child)
{
    Attach *attach = child->attach;
    RwMatrix *m = (RwMatrix *)path_point_position(attach);

    child->right = m->right;
    child->body_pos = m->up;
    child->forward = m->at;
    actor_list_unlink((ActorList *)&parent->children_head, child);
    attach = child->attach;
    child->attach = 0;
    attach->in_use = 0;
}
