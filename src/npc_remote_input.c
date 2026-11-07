/* npc_remote_input 0x131fb8: drives a character from the stick/button bits of a controller (a remote-controlled character). Returns at once if the free-look camera is on, the character is mid-clip, in state 3, 0xb or 0x12 and so on; otherwise it stops it, turns it with actor_turn (state 0x2a when that moves it) or sets the move state from the bits (npc_remote_move_state), sends use messages (bit 0x10000000: broadcast 44, and in state 4 an area message 5; bit 0x80000: broadcast 45), gun messages (0x8f / 0x90 by bit 0x40), and on bit 0x400 for the controlled character lets go of the held item and gives control back. A kind-12 character that was walking or backing and now stands plays its stop sound. */
#include "npc.h"
#include "camera_actor.h"
#include "screenfx.h"
#include "screen.h"
#include "chase.h"
#include "actor_update.h"

int actor_turn(Actor *actor, unsigned int bits);   /* 0x13d570 (player.h types its first argument Player *) */

void npc_remote_input(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    int previous;

    if (camera_free_look_state != 0)
        return;
    if (stick_frame_side != 0 && player_chase_run(actor)) {
        if (npc->state == 0x12)
            return;
        if (actor->flags & ACTOR_CLIP_ONCE)
            return;
        if (npc->state == 13 || npc->state == 14)
            return;
        npc->state = 0x2a;
        return;
    }
    previous = npc->state;
    if (previous == 0x12)
        return;
    if (actor->flags & ACTOR_CLIP_ONCE)
        return;
    if (previous == 3 || previous == 0xb)
        return;
    if (actor->flags & 0x200000)
        return;

    actor->velocity.x = 0.0f;
    actor->velocity.y = 0.0f;
    actor->velocity.z = 0.0f;
    npc->state = 4;
    if (actor_turn(actor, bits)) {
        npc->state = 0x2a;
    } else if (player_fine_move_enabled) {
        npc_remote_move_state(actor, bits);
    } else {
        npc->state = 4;
    }

    if (bits & 0x10000000) {
        use_broadcast(actor, 44);
        if (npc->state == 4)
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
        npc->state = 4;
        weapon = npc->weapon;
        if (weapon != 0 && weapon->type != 0x117) {
            actor_send_message(weapon, actor, 1, 0, 0);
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

    if (actor->type == 12 && npc->state == 4 && (previous == 0x2a || previous == 0x25)) {
        actor_sound_stop(npc->voice, 0.4f);
        actor_play_sound(previous == 0x2a ? 0x112 : 0x114, actor, 0, 0, 0.0f, 0.0f);
        npc->voice = -1;
    }
}
