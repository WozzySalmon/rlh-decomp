/* attach_create 0x192a48: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Attaches `child` to `parent`: lists it among
 * the parent's children, takes an attachment record from the pool and
 * fills it (mode flags, joint, nesting depth). */
#include "attach.h"

void attach_create(Actor *parent, Actor *child, int mode, int joint)
{
    Attach *attach;

    actor_list_push((ActorList *)&parent->children_head, child);
    attach = attach_pool_alloc();
    child->attach = attach;
    attach->joint = joint;
    attach->flags = mode;
    attach->child = child;
    attach->in_use = 1;
    attach->parent = parent;
    if (parent->attach == 0)
        attach->depth = 1;
    else
        attach->depth = ((Attach *)parent->attach)->depth + 1;
}
