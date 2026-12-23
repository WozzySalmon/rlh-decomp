int serialize_actor_base(Actor *actor, char *buffer, int mode)
{
    char *p = buffer;
    char *start = buffer;
    AlignedMatrix m;
    RwV3d pos;
    int flags[2];            /* flags, flags2 masked to the bits saved (verified) */
    AlignedMatrix *src;
    RwV3d *right, *up, *at;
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
    p += save_vec3(right, p, mode);
    up = &m.matrix.up;
    p += save_vec3(up, p, mode);
    at = &m.matrix.at;
    p += save_vec3(at, p, mode);

    actor->right.x = m.matrix.right.x;
    dup = &actor->right;
    dup->y = right->y;
    dup->z = right->z;
    dat = &actor->forward;
    actor->up.x = m.matrix.up.x;
    dup = &actor->up;
    dup->y = up->y;
    dup->z = up->z;
    actor->forward.x = m.matrix.at.x;
    dat->y = at->y;
    dat->z = at->z;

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
