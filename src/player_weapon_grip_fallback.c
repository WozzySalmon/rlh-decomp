/* player_weapon_grip_fallback 0x138218: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * 2026-11-20: this was a forced match; the owner's rule removed its 15 register pins and 15 empty asms.
 * Sets a weapon actor's matrix and position from a grip record when it has
 * no joint to follow: the turn from `rotation` (degrees about x, y, z), then the model's hand frame (held_frames)
 * inverted, as npc_hold_item builds it. The weapon's position becomes `position`; flags bit 0x2000000 (moved) is
 * set. (The same arithmetic as npc_hold_item; verified.) */
#include "player.h"
#include "npc.h"

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void v3_set(RwV3d *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_neg(RwV3d *o, RwV3d *v)
{
    o->x = -v->x;
    o->y = -v->y;
    o->z = -v->z;
}

/* inverse of a hand frame: its 3x3 transposed, with the translation that undoes its position */
static __inline__ void hand_frame_inverse(RwMatrix *frame, HeldFrame *hand)
{
    RwMatrix t;
    RwV3d sum2, sum1, a, b, c;

    v3_set(&t.right, hand->matrix.right.x, hand->matrix.up.x, hand->matrix.at.x);
    v3_set(&t.up, hand->matrix.right.y, hand->matrix.up.y, hand->matrix.at.y);
    v3_set(&t.at, hand->matrix.right.z, hand->matrix.up.z, hand->matrix.at.z);
    v3_scale(&a, &t.right, hand->matrix.pos.x);
    v3_scale(&b, &t.up, hand->matrix.pos.y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &t.at, hand->matrix.pos.z);
    v3_add(&sum2, &sum1, &c);
    v3_neg(&t.pos, &sum2);
    v3_copy(&frame->right, &t.right);
    v3_copy(&frame->up, &t.up);
    v3_copy(&frame->at, &t.at);
    v3_copy(&frame->pos, &t.pos);
    *(float *)&frame->flags = 0.0f;
    *(float *)&frame->pad1 = 0.0f;
    *(float *)&frame->pad2 = 0.0f;
    *(float *)&frame->pad3 = 1.0f;
}

static __inline__ void weapon_axis_copy(RwV3d *to, float *from)
{
    to->x = from[0];
    to->y = from[1];
    to->z = from[2];
}

void player_weapon_grip_fallback(Weapon *weapon, void *position, void *rotation)
{
    Actor *item = &weapon->actor;
    float *rot = (float *)rotation;
    float *at = (float *)position;
    RwMatrix turned, frame;
    float *up_row;
    float *forward_row;

    matrix_identity(&turned);
    matrix_turn_x(&turned, &turned, (int)(rot[0] * 2048.0f / 360.0f));
    matrix_turn_y(&turned, &turned, (int)(rot[1] * 2048.0f / 360.0f));
    matrix_turn_z(&turned, &turned, (int)(rot[2] * 2048.0f / 360.0f));
    hand_frame_inverse(&frame, &held_frames[item->anim->group]);
    matrix_multiply(&turned, &turned, &frame);
    weapon_axis_copy(&item->right, (float *)&turned.right);
    up_row = (float *)&turned.up;
    forward_row = (float *)&turned.at;
    weapon_axis_copy(&item->up, up_row);
    item->flags |= 0x2000000;
    weapon_axis_copy(&item->forward, forward_row);
    weapon_axis_copy(&item->pos, at);
}
