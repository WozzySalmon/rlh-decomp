/* npc_remote_input 0x131fb8: drives a character from the stick/button bits of a controller (a remote-controlled
 * character). Returns at once if the free-look camera is on, the character is mid-clip, in
 * NPC_STATE_KNOCKDOWN, NPC_STATE_QUICK_TURN or NPC_STATE_ONE_SHOT and so on; otherwise it stops it,
 * turns it with actor_turn (NPC_STATE_RUN when that moves it) or sets the move state from the bits
 * (npc_remote_move_state), sends use messages (bit 0x10000000: broadcast 44, and in NPC_STATE_IDLE an
 * area message 5; bit 0x80000: broadcast 45), gun messages (0x8f / 0x90 by bit 0x40), and on bit 0x400
 * for the controlled character lets go of the held item and gives control back. A kind-12 character
 * that was walking or backing and now stands plays its stop sound. */
#include "npc.h"
#include "camera_actor.h"
#include "screenfx.h"
#include "screen.h"
#include "chase.h"
#include "actor_update.h"
#include "player.h"


void npc_remote_input(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    int previous;

    if (camera_free_look_state != 0)
        return;
    if (stick_frame_side != 0 && player_chase_run(actor)) {
        if (npc->state == NPC_STATE_ONE_SHOT)
            return;
        if (actor->flags & ACTOR_CLIP_ONCE)
            return;
        if (npc->state == NPC_STATE_SCRIPT || npc->state == NPC_STATE_SCRIPT_STEP)
            return;
        npc->state = NPC_STATE_RUN;
        return;
    }
    previous = npc->state;
    if (previous == NPC_STATE_ONE_SHOT)
        return;
    if (actor->flags & ACTOR_CLIP_ONCE)
        return;
    if (previous == NPC_STATE_KNOCKDOWN || previous == NPC_STATE_QUICK_TURN)
        return;
    if (actor->flags & 0x200000)
        return;

    actor->velocity.x = 0.0f;
    actor->velocity.y = 0.0f;
    actor->velocity.z = 0.0f;
    npc->state = NPC_STATE_IDLE;
    if (actor_turn((Player *)actor, bits)) {
        npc->state = NPC_STATE_RUN;
    } else if (player_fine_move_enabled) {
        npc_remote_move_state(actor, bits);
    } else {
        npc->state = NPC_STATE_IDLE;
    }

    if (bits & 0x10000000) {
        use_broadcast(actor, 44);
        if (npc->state == NPC_STATE_IDLE)
            actor_send_in_radius(actor, 5, 0, 0, 2.5f);
    } else if (bits & 0x80000) {
        use_broadcast(actor, 45);
    } else if (bits & 0x40) {
        if (npc->weapon != 0)
            actor_send_message(npc->weapon, actor, 0x8f, 0, 0);
    } else {
        if (npc->weapon != 0)
            actor_send_message(npc->weapon, actor, 0x90, 0, 0);
    }

    if ((bits & 0x400) && actor == controlled_actor) {
        Actor *weapon;

        actor->velocity.x = 0.0f;
        actor->velocity.y = 0.0f;
        actor->velocity.z = 0.0f;
        pad_pressed &= ~0x20;
        npc->state = NPC_STATE_IDLE;
        weapon = npc->weapon;
        if (weapon != 0 && weapon->type != 0x117) {
            actor_send_message(weapon, actor, MSG_START, 0, 0);
            npc->weapon = 0;
        } else {
            if (npc->kind == 12 || npc->kind == 13) {
                if (weapon != 0 && weapon->type == 0x117)
                    actor_send_message(weapon, actor, 0x90, 0, 0);
            } else {
                npc_held_items_follow_hand(actor);
            }
            actor_give_control(actor, 0);
        }
    }

    if (actor->type == 12 && npc->state == NPC_STATE_IDLE
        && (previous == NPC_STATE_RUN || previous == NPC_STATE_WALK)) {
        actor_sound_stop(npc->voice, 0.4f);
        actor_play_sound(previous == NPC_STATE_RUN ? 0x112 : 0x114, actor, 0, 0.0f, 0.0f, 0);
        npc->voice = -1;
    }
}
