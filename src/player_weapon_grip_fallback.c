/* player_weapon_grip_fallback 0x138218: sets a weapon actor's matrix and position from a grip record when it has
 * no joint to follow: the turn from `rotation` (degrees about x, y, z), then the model's hand frame (held_frames)
 * inverted, as npc_hold_item builds it. The weapon's position becomes `position`; flags bit 0x2000000 (moved) is
 * set. (The same arithmetic as npc_hold_item; verified.) */
#include "player.h"
#include "npc.h"

void player_weapon_grip_fallback(Weapon *weapon, void *position, void *rotation)
{
    Actor *item = &weapon->actor;
    float *rot = (float *)rotation;
    float *at = (float *)position;
    RwMatrix turned, frame;
    HeldFrame *hand;
    float px, py, pz;

    matrix_identity(&turned);
    matrix_turn_x(&turned, &turned, (int)(rot[0] * 2048.0f / 360.0f));
    matrix_turn_y(&turned, &turned, (int)(rot[1] * 2048.0f / 360.0f));
    matrix_turn_z(&turned, &turned, (int)(rot[2] * 2048.0f / 360.0f));
    hand = &held_frames[item->anim->group];
    frame.right.x = hand->matrix.right.x; frame.right.y = hand->matrix.up.x; frame.right.z = hand->matrix.at.x;
    frame.up.x = hand->matrix.right.y; frame.up.y = hand->matrix.up.y; frame.up.z = hand->matrix.at.y;
    frame.at.x = hand->matrix.right.z; frame.at.y = hand->matrix.up.z; frame.at.z = hand->matrix.at.z;
    px = hand->matrix.pos.x; py = hand->matrix.pos.y; pz = hand->matrix.pos.z;
    frame.pos.x = -(px * frame.right.x + py * frame.up.x + pz * frame.at.x);
    frame.pos.y = -(px * frame.right.y + py * frame.up.y + pz * frame.at.y);
    frame.pos.z = -(px * frame.right.z + py * frame.up.z + pz * frame.at.z);
    frame.flags = 0; frame.pad1 = 0; frame.pad2 = 0;
    *(float *)&frame.pad3 = 1.0f;
    matrix_multiply(&turned, &turned, &frame);
    item->right = turned.right;
    item->flags |= 0x2000000;
    item->up = turned.up;
    item->forward = turned.at;
    item->pos.x = at[0]; item->pos.y = at[1]; item->pos.z = at[2];
}
