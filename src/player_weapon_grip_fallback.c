/* player_weapon_grip_fallback 0x138218: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * 2026-11-20: this was a forced match; the owner's rule removed its 15 register pins and 15 empty asms.
 * Sets a weapon actor's matrix and position from a grip record when it has
 * no joint to follow: the turn from `rotation` (degrees about x, y, z), then the model's hand frame (held_frames)
 * inverted, as npc_hold_item builds it. The weapon's position becomes `position`; flags bit 0x2000000 (moved) is
 * set. (The same arithmetic as npc_hold_item; verified.) */
#include "player.h"
#include "npc.h"

/* inverse of a hand frame: its 3x3 transposed, with the translation that undoes its position */
static __inline__ void hand_frame_inverse(RwMatrix *frame, HeldFrame *hand)
{
    RwMatrix t;
    RwV3d sum2, sum1, a, b, c;

    set_vec3(&t.right, hand->matrix.right.x, hand->matrix.up.x, hand->matrix.at.x);
    set_vec3(&t.up, hand->matrix.right.y, hand->matrix.up.y, hand->matrix.at.y);
    set_vec3(&t.at, hand->matrix.right.z, hand->matrix.up.z, hand->matrix.at.z);
    times_vec3_each(&a, &t.right, hand->matrix.pos.x);
    times_vec3_each(&b, &t.up, hand->matrix.pos.y);
    add_vec3_each(&sum1, &a, &b);
    times_vec3_each(&c, &t.at, hand->matrix.pos.z);
    add_vec3_each(&sum2, &sum1, &c);
    neg_vec3_each(&t.pos, &sum2);
    copy_vec3(&frame->right, &t.right);
    copy_vec3(&frame->up, &t.up);
    copy_vec3(&frame->at, &t.at);
    copy_vec3(&frame->pos, &t.pos);
    *(float *)&frame->flags = 0.0f;
    *(float *)&frame->pad1 = 0.0f;
    *(float *)&frame->pad2 = 0.0f;
    *(float *)&frame->pad3 = 1.0f;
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
    vec3_from_floats(&item->right, (float *)&turned.right);
    up_row = (float *)&turned.up;
    forward_row = (float *)&turned.at;
    vec3_from_floats(&item->up, up_row);
    item->flags |= 0x2000000;
    vec3_from_floats(&item->forward, forward_row);
    vec3_from_floats(&item->pos, at);
}
