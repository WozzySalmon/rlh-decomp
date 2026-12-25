/* attach_release 0x192ad8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the three axes
 * are copied member by member through a static inline copy of one RwV3d (pointer arguments give the original's row
 * base registers)).
 * Frees an attachment: copies its current world
 * axes into the child's own matrix, unlists the child from the parent and
 * returns the record to the pool. */
#include "attach.h"

void attach_release(Actor *parent, Actor *child)
{
    Attach *attach = child->attach;
    RwMatrix *m = (RwMatrix *)path_point_position(attach);

    copy_vec3(&child->right, &m->right);
    copy_vec3(&child->up, &m->up);
    copy_vec3(&child->forward, &m->at);
    actor_list_unlink((ActorList *)&parent->child_count, child);
    attach = child->attach;
    child->attach = 0;
    attach->in_use = 0;
}
