/* creature_attach_weapon 0x11d310: UNCHECKED (match_check.py: NO MATCH, 182 words differ, ours 192 words, original
 * 189; the original's inlined transposed-frame code stores its dot-product terms in 16-byte temporaries on a
 * 416-byte frame and loads each hand row separately; ours schedules the float loads together and needs 448 bytes
 * and two more saved float registers).
 * holds `weapon` in the creature's hand (attach mode `mode` is the joint) (inferred: roles; verified: the
 * arithmetic). With a weapon: asks creature_weapon_offset for its offset and rotation, builds its matrix from the
 * rotation turned by the inverse of the hand frame of its model (held_frames: the 3x3 transposed, with the
 * translation that undoes the frame's position), writes the rows and the offset into the weapon, sets its flag
 * 0x2000000, attaches it (attach_to_joint) and clears its flag 8. With or without one, the creature then records
 * it (weapon at +0x1dc) and its type (+0x1d4, read even for no weapon, as the original does). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

typedef struct { float x, y, z, w; } Row4;   /* a 16-byte row of temporaries (the original's frame keeps them) */

#define D(type, off) (*(type *)(data + (off)))

void creature_attach_weapon(Creature *creature, Actor *weapon, int mode)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;
        HeldFrame *hand;
        RwMatrix inverse;                     /* the hand frame inverted: the 3x3 transposed, the position undone */
        Row4 sum, part, scaled_x, scaled_y, scaled_z;   /* the dot products' terms, kept in the frame (16 bytes a row) */
        RwMatrix *h;

        creature_weapon_offset((Actor *)creature, (int)weapon, &position, &rotation);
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
        scaled_z.x = h->pos.z * inverse.at.x; scaled_z.y = h->pos.z * inverse.at.y; scaled_z.z = h->pos.z * inverse.at.z;
        part.x = scaled_x.x + scaled_y.x; part.y = scaled_x.y + scaled_y.y; part.z = scaled_x.z + scaled_y.z;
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
        attach_to_joint((Actor *)creature, weapon, mode);
        weapon->flags &= ~8u;
    }
    D(Actor *, 0x74) = weapon;
    D(int, 0x6c) = weapon->type;
}
