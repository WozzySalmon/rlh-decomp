/* actor_detach_from_parent 0x192a20: detaches an attached actor from its
 * parent: clears the parent's attached-child link and releases the
 * attachment. */
#include "attach.h"

void actor_detach_from_parent(Actor *actor)
{
    Attach *attach = actor->attach;

    if (attach == 0)
        return;
    ACTOR_ATTACHED_CHILD(attach->parent) = 0;
    attach_release(attach->parent, actor);
}
