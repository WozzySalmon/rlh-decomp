/* player_weapon_grip_fallback 0x138218: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the a0 argument anchor is non-volatile, two tied asms hold the 1.0f load in place, the argument anchors are ordered outp/third/inp, and inp is pinned to $5).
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
    register float r1x asm("$f12"); /* nudge: original uses $f12 for this hand value */
    register float r1y asm("$f13"); /* nudge: original uses $f13 for this hand value */
    register float r1z asm("$f14"); /* nudge: original uses $f14 for this hand value */
    register float r2x asm("$f9"); /* nudge: original uses $f9 for this hand value */
    register float r2y asm("$f10"); /* nudge: original uses $f10 for this hand value */
    register float r2z asm("$f11"); /* nudge: original uses $f11 for this hand value */
    register float r3x asm("$f6"); /* nudge: original uses $f6 for this hand value */
    register float r3y asm("$f7"); /* nudge: original uses $f7 for this hand value */
    register float r3z asm("$f8"); /* nudge: original uses $f8 for this hand value */
    float px, py;
    register float pz asm("$f0"); /* nudge: original loads pos.z into $f0 */
    register float zprod asm("$f15"); /* nudge: original keeps t3.z product in $f15 */
    register float t1x asm("$f3"); /* nudge: target product register */
    register float t1y asm("$f1"); /* nudge: target product register */
    register float t1z asm("$f5"); /* nudge: target product register */
    register float t2x asm("$f4"); /* nudge: target product register */
    register float t2y asm("$f0"); /* nudge: target product register */
    register float t2z asm("$f2"); /* nudge: target product register */
    register float t3x asm("$f2"); /* nudge: target product register */
    register float t3y asm("$f0"); /* nudge: target product register */
    register float s1x asm("$f3"); /* nudge: target product register */
    register float s1y asm("$f1"); /* nudge: target product register */
    register float s1z asm("$f5"); /* nudge: target product register */
    register float s2x asm("$f3"); /* nudge: target product register */
    register float s2y asm("$f1"); /* nudge: target product register */
    register float s2z asm("$f5"); /* nudge: target product register */
    float *up_row;
    float *forward_row;
    register float nx asm("$f2"), nz4 asm("$f4"), ny0 asm("$f0"); /* nudge: original negates into free product registers */
    RwMatrix *outp;
    register RwMatrix *inp asm("$5"); /* nudge: call argument register */
    register RwMatrix *third asm("$6"); /* nudge: the call's a2 is a copy of the frame base (a3) */
    register RwMatrix *fp asm("$7"); /* nudge: original keeps the frame base in a3 for the call delay slot */
    register float one asm("$f16"); /* nudge: original keeps 1.0f in $f16 for the call delay slot */

    matrix_identity(&turned);
    matrix_turn_x(&turned, &turned, (int)(rot[0] * 2048.0f / 360.0f));
    matrix_turn_y(&turned, &turned, (int)(rot[1] * 2048.0f / 360.0f));
    matrix_turn_z(&turned, &turned, (int)(rot[2] * 2048.0f / 360.0f));
    hand = &held_frames[item->anim->group];
    h = &hand->matrix;
    one = 1.0f;
    asm("" : "=f"(one) : "0"(one)); /* nudge: two tied asms give the 1.0f load enough priority to stay here */
    asm("" : "=f"(one) : "0"(one)); /* nudge: the a0 copy must follow this float constant */
    outp = &turned; fp = &frame; inp = &turned;
    asm("" : "=r"(outp) : "0"(outp)); /* nudge: non-volatile anchor lets the a0 copy reach the call */
    third = fp;
    asm volatile("" : "=r"(third) : "0"(third));
    asm volatile("" : "=r"(inp) : "0"(inp));
    r1x = h->right.x; r1y = h->up.x; r1z = h->at.x;
    inv.right.x = r1x; inv.right.y = r1y; inv.right.z = r1z;
    asm volatile("");
    r2x = h->right.y; r2y = h->up.y; r2z = h->at.y;
    inv.up.x = r2x; inv.up.y = r2y; inv.up.z = r2z;
    asm volatile("");
    r3x = h->right.z; r3y = h->up.z; r3z = h->at.z;
    inv.at.x = r3x; inv.at.y = r3y; inv.at.z = r3z;
    asm volatile("");
    px = h->pos.x;
    t1x = px * r1x; t1.x = t1x; t1y = px * r1y; t1.y = t1y; t1z = px * r1z; t1.z = t1z;
    asm volatile("");
    py = h->pos.y;
    t2z = py * r2z;
    asm volatile("");
    t2x = py * r2x;
    asm volatile("");
    t2y = py * r2y;
    asm volatile("");
    s1z = t1z + t2z; t2.z = t2z;
    asm volatile("");
    s1x = t1x + t2x; t2.x = t2x;
    asm volatile("");
    s1y = t1y + t2y; t2.y = t2y; sum1.z = s1z; sum1.x = s1x; sum1.y = s1y;
    asm volatile("");
    pz = h->pos.z;
    t3x = pz * r3x;
    asm volatile("");
    zprod = pz * r3z;
    asm volatile("");
    t3y = pz * r3y;
    asm volatile("");
    s2x = s1x + t3x; t3.x = t3x;
    asm volatile("");
    s2z = s1z + zprod;
    asm volatile("");
    s2y = s1y + t3y; t3.y = t3y;
    asm volatile("");
    frame.right.x = r1x; nx = -s2x;
    frame.right.y = r1y; nz4 = -s2z;
    frame.right.z = r1z; ny0 = -s2y;
    frame.up.x = r2x; frame.up.y = r2y; frame.up.z = r2z;
    frame.at.x = r3x; frame.at.y = r3y; frame.at.z = r3z;
    frame.pos.x = nx; frame.pos.y = ny0; frame.pos.z = nz4;
    asm volatile("");
    t3.z = zprod; sum2.x = s2x; sum2.y = s2y; sum2.z = s2z;
    inv.pos.x = nx; inv.pos.y = ny0; inv.pos.z = nz4;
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
