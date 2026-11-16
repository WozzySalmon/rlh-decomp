/* scout_pod_create 0x12b808: makes the pod of a slot from a declared actor. The pod starts at the slot's offset
 * (scout_pod_offset) with the matrix turn(slot rotation) * inverse(hand frame of the host animation group); it is
 * hidden and uncollidable (flags2 0x10004, flags 0x80000), scaled 0.01, and told state command 0x12 (message
 * 0x47). Returns the pod, or 0 when the declared actor does not exist. (verified from the disassembly; hand frames
 * as npc_hold_item) */
#include "scout.h"
#include "npc.h"
#include "actor_create.h"

/* inverse of a hand frame: its 3x3 transposed, with the translation that undoes its position */
static void hand_frame_inverse(RwMatrix *frame, HeldFrame *hand)
{
    float px = hand->matrix.pos.x, py = hand->matrix.pos.y, pz = hand->matrix.pos.z;

    frame->right.x = hand->matrix.right.x; frame->right.y = hand->matrix.up.x; frame->right.z = hand->matrix.at.x;
    frame->up.x = hand->matrix.right.y; frame->up.y = hand->matrix.up.y; frame->up.z = hand->matrix.at.y;
    frame->at.x = hand->matrix.right.z; frame->at.y = hand->matrix.up.z; frame->at.z = hand->matrix.at.z;
    frame->pos.x = -(px * frame->right.x + py * frame->up.x + pz * frame->at.x);
    frame->pos.y = -(px * frame->right.y + py * frame->up.y + pz * frame->at.y);
    frame->pos.z = -(px * frame->right.z + py * frame->up.z + pz * frame->at.z);
    frame->flags = 0; frame->pad1 = 0; frame->pad2 = 0;
    *(float *)&frame->pad3 = 1.0f;
}

Creature *scout_pod_create(Actor *host, int decl, int slot)
{
    Actor *declared = actor_by_decl_index(decl);
    RwMatrix mat, turned, hostinv;
    struct { RwV3d v; float pad; } offset;   /* the pad word is read as part of a 16-byte copy: zero as in the original's frame */
    RwV3d rotation;
    StateCommand cmd;
    Actor *pod;

    if (declared == 0)
        return 0;
    hand_frame_inverse(&mat, &held_frames[host->model]);
    offset.pad = 0.0f;
    scout_pod_offset(slot, &offset.v, &rotation);
    matrix_identity(&turned);
    matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
    matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
    matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
    hand_frame_inverse(&hostinv, &held_frames[host->anim->group]);
    matrix_multiply(&mat, &turned, &hostinv);
    pod = actor_create(declared->kind, 0, &offset.v, &mat, ACTOR_DATA(declared), 0, 0);
    pod->flags2 |= 0x10004;
    pod->flags |= 0x80000;
    pod->model_scale = 0.01f;
    cmd.command = 0x12;
    actor_send_message(pod, 0, MSG_CHANGE_STATE, (int)&cmd, 0);
    return (Creature *)pod;
}
