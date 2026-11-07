/* body_place_from_actor 0x1a59e8: places a body from its actor: the frame is the attachment's matrix, or the actor's own (+0x60); local_offset = centre; from_actor and pos as body_place_from_matrix, start = pos; motion cleared; size = the actor's box size; travel_start = half the size's length; offset = (0, size.y / 2, 0); wall_kind and slide_count cleared (verified). */
#include "collision.h"
#include "maths.h"
#include "attach.h"

void body_place_from_actor(Body *b)
{
    Actor *actor = b->actor;
    RwMatrix *m;
    RwV3d sz;
    float half_y;

    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        actor = b->actor;
    } else {
        m = (RwMatrix *)&actor->right;
    }
    b->local_offset.x = b->centre.x;
    b->frame = m;
    b->local_offset.y = b->centre.y;
    b->local_offset.z = b->centre.z;
    b->from_actor.x = b->local_offset.x * m->right.x + b->local_offset.y * m->up.x + b->local_offset.z * m->at.x;
    b->from_actor.y = b->local_offset.x * m->right.y + b->local_offset.y * m->up.y + b->local_offset.z * m->at.y;
    b->from_actor.z = b->local_offset.x * m->right.z + b->local_offset.y * m->up.z + b->local_offset.z * m->at.z;
    b->pos.x = m->pos.x + b->from_actor.x;
    b->pos.y = m->pos.y + b->from_actor.y;
    b->pos.z = m->pos.z + b->from_actor.z;
    b->start = b->pos;
    b->motion.x = 0.0f;
    b->motion.z = 0.0f;
    b->motion.y = 0.0f;
    sz.x = actor->box_size_x;
    sz.y = actor->height;
    sz.z = actor->box_size_z;
    b->size = sz;
    half_y = sz.y * 0.5f;
    b->offset.x = 0.0f;
    b->offset.z = 0.0f;
    b->wall_kind = 0;
    b->travel_start = vu0_sqrt(sz.x * sz.x + sz.y * sz.y + sz.z * sz.z) * 0.5f;
    b->slide_count = 0;
    b->offset.y = half_y;
}
