/* npc_hold_item 0x131318: puts `item` in the character's hand: asks npc_held_item_offset for the offset and rotation (fails if it says 0 or a weapon is already held), builds the item's matrix from the rotation and the hand frame of its model (held_frames), attaches it to `joint`, and records it (npc->weapon, except for type 0x14; npc->held_type). With a null item it only clears npc->weapon. Returns whether an item was given. */
#include "npc.h"

int attach_to_joint(Actor *owner, Actor *item, int joint);    /* 0x192bd0 */

int npc_hold_item(Actor *actor, Actor *item, int joint)
{
    Npc *npc = (Npc *)actor;

    if (item != 0) {
        float position[3], rotation[3];
        RwMatrix turned, frame;
        HeldFrame *hand;
        float px, py, pz;

        if (!npc_held_item_offset(actor, item, position, rotation))
            return 0;
        if (npc->weapon != 0)
            return 0;
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation[0] * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation[1] * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation[2] * 2048.0f / 360.0f));
        hand = &held_frames[item->anim->group];
        /* frame: the hand frame's 3x3 transposed, with the translation that undoes its position */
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
        *(RwV3d *)((char *)item + 0x70) = turned.up;
        item->forward = turned.at;
        item->pos.x = position[0]; item->pos.y = position[1]; item->pos.z = position[2];
        attach_to_joint(actor, item, joint);
        npc->held_type = item->type;
        item->flags2 |= 0x40000;
    }
    if (actor->type != 0x14)
        npc->weapon = item;
    return item != 0;
}
