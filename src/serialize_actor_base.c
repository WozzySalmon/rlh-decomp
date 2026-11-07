/* serialize_actor_base 0x1cc3c8: saves or loads what every actor has: two
 * masked flag words, the world section, the matrix and position (the
 * attached parent's when attached), and the health; after a load it
 * re-seats the body and the grid cell. Returns the bytes used. */
#include "gameplay.h"
#include "attach.h"
#include "save.h"
#include "scriptent.h"
#include "path.h"

int serialize_actor_base(Actor *actor, char *buffer, int mode)
{
    char *p = buffer;
    int flags[2];            /* flags, flags2 masked to the bits saved (verified) */
    RwMatrix m;
    RwV3d pos;
    int health;

    flags[1] = actor->flags2 & 0x0201297f;
    flags[0] = actor->flags & 0x0d0fc8bd;
    p += serialize_u32(&flags[0], p, mode);
    p += serialize_u32(&flags[1], p, mode);
    actor->flags = (actor->flags & 0xf2f03742) | flags[0];
    actor->flags2 = (actor->flags2 & 0xfdfed680) | flags[1];
    p += serialize_u32((char *)actor + 0x16c, p, mode);   /* the world section */

    if (actor->attach)
        m = *(RwMatrix *)path_point_position(actor->attach);
    else
        m = *(RwMatrix *)&actor->right;
    p += save_vec3(&m.right, p, mode);
    p += save_vec3(&m.up, p, mode);
    p += save_vec3(&m.at, p, mode);
    actor->right = m.right;
    actor->body_pos = m.up;
    actor->forward = m.at;

    pos = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    p += save_vec3(&pos, p, mode);
    actor->pos = pos;
    actor->flags |= ACTOR_MOVED;
    actor->last_pos = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    body_sync_to_actor(actor);
    actor_grid_move(&actor_grid, actor);

    health = *(short *)((char *)actor + 0x26c);
    p += serialize_u32(&health, p, mode);
    *(short *)((char *)actor + 0x26c) = health;
    return p - buffer;
}
