/* scout_pod_create 0x12b808: Makes the pod of a slot from a declared actor. The pod starts at the slot's offset
 * (scout_pod_offset) with the matrix turn(slot rotation) * inverse(hand frame of the host animation group); it is
 * hidden and uncollidable (flags2 0x10004, flags 0x80000), scaled 0.01, and told state command 0x12 (message 0x47).
 * Returns the pod, or 0 when the declared actor does not exist. (verified from the disassembly; hand frames as
 * npc_hold_item)  What the original's shape needed (each verified by match_check): - the hand frame's inverse as an
 * inline function used twice, with its transposed matrix and its partial sums in   memory (a matrix and five vectors),
 * built by small vector helpers (set, scale, add, negate, copy); - the matrix's three zero words stored as floats (int
 * stores were moved up among the float copies); - offset, rotation, the turn matrix, the command and the host's
 * inverse declared in an inner block after the   first inverse: GCC 2.9 gives block locals freed temporary slots, so
 * they reuse the first inline's stack (the   original's 576-byte frame); offset's fourth word is not written, as in
 * the original.
 * Written this way to match: the command it sends is an enum. */
#include "scout.h"
#include "npc.h"
#include "actor_create.h"

Creature *scout_pod_create(Actor *host, int decl, int slot)
{
    Actor *declared = actor_by_decl_index(decl);
    RwMatrix mat;
    Actor *pod;

    if (declared == 0)
        return 0;
    hand_frame_inverse(&mat, &held_frames[host->model]);
    {
        RwV3d offset;
        RwV3d rotation;
        RwMatrix turned;
        StateCommand cmd;
        RwMatrix hostinv;

        scout_pod_offset(slot, &offset, &rotation);
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        hand_frame_inverse(&hostinv, &held_frames[host->anim->group]);
        matrix_multiply(&mat, &turned, &hostinv);
        pod = actor_create(declared->kind, 0, &offset, &mat, ACTOR_DATA(declared), 0, 0);
        pod->flags |= 0x80000;
        pod->flags2 |= 0x10004;
        pod->model_scale = 0.01f;
        cmd.command = STATE_COMMAND_GUARD_INACTIVE;
        actor_send_message(pod, 0, MSG_CHANGE_STATE, (int)&cmd, 0);
    }
    return (Creature *)pod;
}
