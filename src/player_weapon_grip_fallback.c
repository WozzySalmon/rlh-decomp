/* player_weapon_grip_fallback 0x138218: Sets a weapon actor's matrix and position from a grip record when it has no
 * joint to follow: the turn from `rotation` (degrees about x, y, z), then the model's hand frame (held_frames)
 * inverted, as npc_hold_item builds it. The weapon's position becomes `position`; flags bit 0x2000000 (moved) is set.
 * (The same arithmetic as npc_hold_item; verified.) */
#include "player.h"
#include "npc.h"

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
