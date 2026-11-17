/* serialize_actor_base 0x1cc3c8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the three matrix rows are copied by a file-local float-pointer axis_copy helper, as in player_weapon_attach, which makes the x/y/z loads and stores interleave exactly as the original does).
 * Saves or loads what every actor has: two
 * masked flag words, the world section, the matrix and position (the
 * attached parent's when attached), and the health; after a load it
 * re-seats the body and the grid cell. Returns the bytes used. */
#include "gameplay.h"
#include "attach.h"
#include "save.h"
#include "scriptent.h"
#include "path.h"

/* A 64-byte matrix copy with 8-aligned ld/sd pairs. */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

static __inline__ void axis_copy(RwV3d *to, float *from)
{
    to->x = from[0];
    to->y = from[1];
    to->z = from[2];
}

int serialize_actor_base(Actor *actor, char *buffer, int mode)
{
    char *p = buffer;
    char *start = buffer;
    AlignedMatrix m;
    RwV3d pos;
    int flags[2];            /* flags, flags2 masked to the bits saved (verified) */
    AlignedMatrix *src;
    RwV3d *right, *up, *at;
    float *right_row, *up_row, *at_row;
    RwV3d *dup, *dat, *dpos, *dlast;
    /* nudge: the original's position pointer is v0, whose last use is before the save_vec3 call */
    register RwV3d *q asm("$2");
    RwV3d *q2;

    flags[0] = actor->flags & 0x0d0fc8bd;
    flags[1] = actor->flags2 & 0x0201297f;
    p += serialize_u32(&flags[0], p, mode);
    p += serialize_u32(&flags[1], p, mode);
    actor->flags = (actor->flags & 0xf2f03742) | flags[0];
    actor->flags2 = (actor->flags2 & 0xfdfed680) | flags[1];
    p += serialize_u32((char *)actor + 0x16c, p, mode);   /* the world section */

    if (actor->attach)
        src = (AlignedMatrix *)path_point_position(actor->attach);
    else
        src = (AlignedMatrix *)&actor->right;
    m = *src;
    right = &m.matrix.right;
    right_row = &m.matrix.right.x;
    p += save_vec3(right, p, mode);
    up = &m.matrix.up;
    up_row = &m.matrix.up.x;
    p += save_vec3(up, p, mode);
    at = &m.matrix.at;
    at_row = &m.matrix.at.x;
    p += save_vec3(at, p, mode);

    axis_copy(&actor->right, right_row);
    dat = &actor->forward;
    axis_copy(&actor->up, up_row);
    axis_copy(&actor->forward, at_row);

    q = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = q->x;
    pos.y = q->y;
    pos.z = q->z;
    p += save_vec3(&pos, p, mode);
    actor->pos.x = pos.x;
    dpos = &actor->pos;
    dpos->y = pos.y;
    dpos->z = pos.z;
    actor->flags |= ACTOR_MOVED;
    q2 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    actor->last_pos.x = q2->x;
    dlast = &actor->last_pos;
    dlast->y = q2->y;
    dlast->z = q2->z;
    body_sync_to_actor(actor);
    actor_grid_move(&actor_grid, actor);

    flags[0] = *(short *)((char *)actor + 0x26c);
    p += serialize_u32(&flags[0], p, mode);
    *(short *)((char *)actor + 0x26c) = flags[0];
    return p - start;
}
