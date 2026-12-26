/* creature_attach_weapon 0x11d310: Holds `weapon` in the creature's hand (attach mode `mode` is the joint) (inferred:
 * roles; verified: the arithmetic). With a weapon: asks creature_weapon_offset for its offset and rotation, builds its
 * matrix from the rotation turned by the inverse of the hand frame of its model (held_frames: the 3x3 transposed, with
 * the translation that undoes the frame's position), writes the rows and the offset into the weapon, sets its flag
 * 0x2000000, attaches it (attach_to_joint) and clears its flag 8. With or without one, the creature then records it
 * (weapon at +0x1dc) and its type (+0x1d4, read even for no weapon, as the original does). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

#define D(type, off) (*(type *)(data + (off)))

void creature_attach_weapon(Creature *creature, Actor *weapon, int mode)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;

        creature_weapon_offset((Actor *)creature, (int)weapon, &position, &rotation);
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        hand_frame_inverse(&frame, &held_frames[weapon->anim->group]);
        matrix_multiply(&turned, &turned, &frame);
        copy_vec3(&weapon->right, &turned.right);
        weapon->flags |= 0x2000000;
        copy_vec3(&weapon->up, &turned.up);
        copy_vec3(&weapon->forward, &turned.at);
        copy_vec3(&weapon->pos, &position);
        attach_to_joint((Actor *)creature, weapon, mode);
        weapon->flags &= ~8u;
    }
    D(Actor *, 0x74) = weapon;
    D(int, 0x6c) = weapon->type;
}
