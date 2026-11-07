/* actor_target_position 0x1929b8: the world position of an attached
 * actor (the argument is its attachment record). */
#include "attach.h"

RwV3d *actor_target_position(void *record)
{
    Attach *attach = record;
    Actor *child;
    RwMatrix *m;

    if (attach->flags & ATTACH_FOLLOW) {
        child = attach->child;
        m = (RwMatrix *)&child->right;
        if (child->attach != 0)
            m = (RwMatrix *)path_point_position(child->attach);
        return &m->pos;
    }
    attach_world_position(attach);
    return &attach->world.pos;
}
