/* npc_hold_item 0x131318: Puts `item` in the character's hand: asks npc_held_item_offset for the offset and rotation
 * (fails if it says 0 or a weapon is already held), builds the item's matrix from the rotation and the hand frame of
 * its model (held_frames), attaches it to `joint`, and records it (npc->weapon, except for type 0x14; npc->held_type).
 * With a null item it only clears npc->weapon. Returns whether an item was given. */
#include "npc.h"
#include "weapon.h"

/* An Npc field reached through the actor's data block. The block starts at +0x168 in Npc,
 * so the field's offset in Npc minus 0x168 is its offset from d (verified from the field comments). */
#define NPC_FIELD(d, field) (DATA_OWNER(Npc, d)->field)

int npc_hold_item(Actor *actor, Actor *item, int joint)
{
    char *d = ACTOR_DATA(actor);

    if (item) {
        RwV3d position, rotation;
        RwMatrix turned, frame;

        if (!npc_held_item_offset(actor, item, &position, &rotation))
            return 0;
        if (NPC_FIELD(d, weapon))
            return 0;
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        hand_frame_inverse(&frame, &held_frames[item->anim->group]);
        matrix_multiply(&turned, &turned, &frame);
        copy_vec3(&item->right, &turned.right);
        item->flags |= 0x2000000;
        copy_vec3(&item->up, &turned.up);
        copy_vec3(&item->forward, &turned.at);
        copy_vec3(&item->pos, &position);
        attach_to_joint(actor, item, joint);
        NPC_FIELD(d, held_type) = item->type;
        item->flags2 |= 0x40000;
    }
    if (actor->type != 0x14)
        NPC_FIELD(d, weapon) = item;
    return item != 0;
}
