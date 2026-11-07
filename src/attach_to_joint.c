/* attach_to_joint 0x192bd0: attaches `item` to a joint of `owner`'s
 * skeleton and flags it attached (0x40); 0 when the owner has no such
 * joint, else 1. An item already attached just moves to the new joint
 * and mode. */
#include "attach.h"

int attach_to_joint(Actor *owner, Actor *item, int joint)
{
    Attach *attach;

    if (anim_has_joint(owner->anim, joint) == 0)
        return 0;
    attach = item->attach;
    if (attach == 0) {
        attach_create(owner, item, ATTACH_JOINT, joint);
        ACTOR_ATTACHED_CHILD(owner) = item;
    } else {
        attach->joint = joint;
        attach->flags = ATTACH_JOINT;
        ACTOR_ATTACHED_CHILD(owner) = item;
    }
    item->flags |= 0x40;
    return 1;
}
