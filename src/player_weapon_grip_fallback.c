/* player_weapon_grip_fallback 0x138218: UNCHECKED (match_check.py: NO MATCH, 67 words differ, ours 169 words,
 * original 169; 1.0f in a callee-saved float instead of $f16; other float registers in the hand maths).
 * What is left: 1.0f is kept in
 * a callee-saved float register instead of $f16, and the hand values and products take different float registers.
 * 2026-11-20: this was a forced match; the owner's rule removed its 15 register pins and 15 empty asms.
 * Sets a weapon actor's matrix and position from a grip record when it has
 * no joint to follow: the turn from `rotation` (degrees about x, y, z), then the model's hand frame (held_frames)
 * inverted, as npc_hold_item builds it. The weapon's position becomes `position`; flags bit 0x2000000 (moved) is
 * set. (The same arithmetic as npc_hold_item; verified.) */
#include "player.h"
#include "npc.h"

typedef struct HoldRow { float x, y, z, w; } HoldRow;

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
    RwMatrix turned, frame, inv;
    HoldRow sum2, sum1, t1, t2, t3;
    HeldFrame *hand;
    RwMatrix *h;
    float r1x;
    float r1y;
    float r1z;
    float r2x;
    float r2y;
    float r2z;
    float r3x;
    float r3y;
    float r3z;
    float px, py;
    float pz;
    float zprod;
    float t1x;
    float t1y;
    float t1z;
    float t2x;
    float t2y;
    float t2z;
    float t3x;
    float t3y;
    float s1x;
    float s1y;
    float s1z;
    float s2x;
    float s2y;
    float s2z;
    float *up_row;
    float *forward_row;
    float nx, nz4, ny0;
    RwMatrix *outp;
    RwMatrix *inp;
    RwMatrix *third;
    RwMatrix *fp;
    float one;

    matrix_identity(&turned);
    matrix_turn_x(&turned, &turned, (int)(rot[0] * 2048.0f / 360.0f));
    matrix_turn_y(&turned, &turned, (int)(rot[1] * 2048.0f / 360.0f));
    matrix_turn_z(&turned, &turned, (int)(rot[2] * 2048.0f / 360.0f));
    hand = &held_frames[item->anim->group];
    h = &hand->matrix;
    one = 1.0f;
    outp = &turned;
    fp = &frame;
    inp = &turned;
    third = fp;
    r1x = h->right.x;
    r1y = h->up.x;
    r1z = h->at.x;
    inv.right.x = r1x;
    inv.right.y = r1y;
    inv.right.z = r1z;
    r2x = h->right.y;
    r2y = h->up.y;
    r2z = h->at.y;
    inv.up.x = r2x;
    inv.up.y = r2y;
    inv.up.z = r2z;
    r3x = h->right.z;
    r3y = h->up.z;
    r3z = h->at.z;
    pz = h->pos.z;
    px = h->pos.x;
    t1x = px * r1x;
    t1.x = t1x;
    t1y = px * r1y;
    t1.y = t1y;
    t1z = px * r1z;
    t1.z = t1z;
    py = h->pos.y;
    t2z = py * r2z;
    t2x = py * r2x;
    t2y = py * r2y;
    s1z = t1z + t2z;
    t2.z = t2z;
    s1x = t1x + t2x;
    t2.x = t2x;
    t3x = pz * r3x;
    zprod = pz * r3z;
    t3y = pz * r3y;
    s1y = t1y + t2y;
    t2.y = t2y;
    sum1.z = s1z;
    sum1.x = s1x;
    sum1.y = s1y;
    s2x = s1x + t3x;
    t3.x = t3x;
    s2z = s1z + zprod;
    s2y = s1y + t3y;
    t3.y = t3y;
    t3.z = zprod;
    sum2.x = s2x;
    sum2.y = s2y;
    sum2.z = s2z;
    inv.at.x = r3x;
    inv.at.y = r3y;
    inv.at.z = r3z;
    frame.right.x = r1x;
    nx = -s2x;
    frame.right.y = r1y;
    nz4 = -s2z;
    frame.right.z = r1z;
    ny0 = -s2y;
    frame.up.x = r2x;
    frame.up.y = r2y;
    frame.up.z = r2z;
    frame.at.x = r3x;
    frame.at.y = r3y;
    frame.at.z = r3z;
    frame.pos.x = nx;
    frame.pos.y = ny0;
    frame.pos.z = nz4;
    inv.pos.x = nx;
    inv.pos.y = ny0;
    inv.pos.z = nz4;
    *(float *)&frame.flags = 0.0f;
    *(float *)&frame.pad1 = 0.0f;
    *(float *)&frame.pad2 = 0.0f;
    *(float *)&fp->pad3 = one;
    matrix_multiply(outp, inp, third);
    weapon_axis_copy(&item->right, (float *)&turned.right);
    up_row = (float *)&turned.up;
    forward_row = (float *)&turned.at;
    weapon_axis_copy(&item->up, up_row);
    item->flags |= 0x2000000;
    weapon_axis_copy(&item->forward, forward_row);
    weapon_axis_copy(&item->pos, at);
}
