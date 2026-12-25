/* boss_bfg_attach_part 0x10cac0: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * Attaches the BFG boss's part (the actor the declaration index at data block +0x28, creature +0x190, names) to
 * joint 4: its matrix is the rotation (49.9, -23.0, 75.6 degrees) turned onto the identity and multiplied by the
 * inverse of the hand frame of its model (held_frames: the 3x3 transposed, the position undone), its position
 * (0.75, 1.15, -0.73); it records the part's type at data +0x6c and the part at +0x74 (verified: disassembly;
 * roles inferred). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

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

void boss_bfg_attach_part(Creature *creature)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */
    Actor *weapon = actor_by_decl_index(*(int *)(data + 40));

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;

        set_vec3(&position, 0.75f, 1.15f, -0.73f);
        set_vec3(&rotation, 49.9f, -23.0f, 75.6f);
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
        attach_to_joint((Actor *)creature, weapon, 4);
        *(int *)(data + 0x6c) = weapon->type;
    }
    *(Actor **)(data + 0x74) = weapon;
}
