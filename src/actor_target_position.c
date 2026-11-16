/* actor_target_position 0x1929b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * child's matrix is picked by a ternary (path_point_position or &child->right) before the +pos, which gives the
 * original's tail-duplicated +48).
 * The world position of an attached
 * actor (the argument is its attachment record). */
#include "attach.h"

RwV3d *actor_target_position(void *record)
{
    Attach *attach = record;
    Actor *child;
    RwMatrix *m;

    if (attach->flags & ATTACH_FOLLOW) {
        child = attach->child;
        m = child->attach ? (RwMatrix *)path_point_position(child->attach)
                          : (RwMatrix *)&child->right;
        return &m->pos;
    }
    attach_world_position(attach);
    return &attach->world.pos;
}
