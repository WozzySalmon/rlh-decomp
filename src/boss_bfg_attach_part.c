/* boss_bfg_attach_part 0x10cac0: UNCHECKED (match_check.py: NO MATCH, 195 words differ, ours 205 words, original
 * 203; the call sequence and the stack layout of the locals are the original's, but ours keeps six callee-saved
 * floats ($f20 to $f25, the original only $f20 and $f21) because it does not reuse the partial sums' registers for
 * the sums, so the frame is 432 bytes against 400; the rotation's y and z are stored through the register that
 * holds its address in the original).
 * Attaches the BFG boss's part (the actor the declaration index at data block +0x28, creature +0x190, names) to joint 4:
 * its matrix is the rotation (49.9, -23.0, 75.6 degrees) turned onto the identity and multiplied by the inverse of
 * the hand frame of its model (held_frames: the 3x3 transposed, the position undone), its position (0.75, 1.15, -0.73);
 * it records the part's type at data +0x6c and the part at +0x74 (verified: disassembly; roles inferred). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

typedef struct { float x, y, z, w; } Row4;   /* a 16-byte row of temporaries (the original's frame keeps them) */

void boss_bfg_attach_part(Creature *creature)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */
    Actor *weapon = actor_by_decl_index(*(int *)(data + 40));

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;
        HeldFrame *hand;
        RwMatrix inverse;                     /* the hand frame inverted: the 3x3 transposed, the position undone */
        Row4 sum, part, scaled_x, scaled_y, scaled_z;   /* the dot products' terms, kept in the frame (16 bytes a row) */
        RwMatrix *h;

        position.x = 0.75f; position.y = 1.15f; position.z = -0.73f;
        rotation.x = 49.9f; rotation.y = -23.0f; rotation.z = 75.6f;
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        hand = &held_frames[weapon->anim->group];
        h = &hand->matrix;
        inverse.right.x = h->right.x; inverse.right.y = h->up.x; inverse.right.z = h->at.x;
        inverse.up.x = h->right.y; inverse.up.y = h->up.y; inverse.up.z = h->at.y;
        inverse.at.x = h->right.z; inverse.at.y = h->up.z; inverse.at.z = h->at.z;
        scaled_x.x = h->pos.x * inverse.right.x; scaled_x.y = h->pos.x * inverse.right.y; scaled_x.z = h->pos.x * inverse.right.z;
        scaled_y.x = h->pos.y * inverse.up.x; scaled_y.y = h->pos.y * inverse.up.y; scaled_y.z = h->pos.y * inverse.up.z;
        part.x = scaled_x.x + scaled_y.x; part.y = scaled_x.y + scaled_y.y; part.z = scaled_x.z + scaled_y.z;
        scaled_z.x = h->pos.z * inverse.at.x; scaled_z.y = h->pos.z * inverse.at.y; scaled_z.z = h->pos.z * inverse.at.z;
        sum.x = part.x + scaled_z.x; sum.y = part.y + scaled_z.y; sum.z = part.z + scaled_z.z;
        inverse.pos.x = -sum.x; inverse.pos.y = -sum.y; inverse.pos.z = -sum.z;
        frame.right.x = inverse.right.x; frame.right.y = inverse.right.y; frame.right.z = inverse.right.z;
        frame.up.x = inverse.up.x; frame.up.y = inverse.up.y; frame.up.z = inverse.up.z;
        frame.at.x = inverse.at.x; frame.at.y = inverse.at.y; frame.at.z = inverse.at.z;
        frame.pos.x = inverse.pos.x; frame.pos.y = inverse.pos.y; frame.pos.z = inverse.pos.z;
        frame.flags = 0; frame.pad1 = 0; frame.pad2 = 0;
        *(float *)&frame.pad3 = 1.0f;
        matrix_multiply(&turned, &turned, &frame);
        weapon->right.x = turned.right.x; weapon->right.y = turned.right.y; weapon->right.z = turned.right.z;
        weapon->flags |= 0x2000000;
        weapon->up.x = turned.up.x; weapon->up.y = turned.up.y; weapon->up.z = turned.up.z;
        weapon->forward.x = turned.at.x; weapon->forward.y = turned.at.y; weapon->forward.z = turned.at.z;
        weapon->pos.x = position.x; weapon->pos.y = position.y; weapon->pos.z = position.z;
        attach_to_joint((Actor *)creature, weapon, 4);
        *(int *)(data + 0x6c) = weapon->type;
        *(Actor **)(data + 0x74) = weapon;
    }
}
