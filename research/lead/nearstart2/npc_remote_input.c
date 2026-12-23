/* npc_remote_input 0x131fb8: UNCHECKED (match_check.py: NO MATCH, 36 words differ, ours 217 words, original 217; the body is the original's but for four runs. The first velocity block's schedule: the original puts the zero.y store, the actor_turn argument moves and the state store between the x and y stores, ours puts x and y first (+0xe4..+0xfc). The second block's schedule and the weapon's register: the original holds the weapon in a2 with a copy in a0 for both sends and for the null test before the held-item arm, and its constant 4 in a1; ours holds the weapon in a1 and builds 4 in v0 at its store (+0x1fc..+0x298). The tail's comparison: ours writes the xori back into s5, the pinned previous, where the original's result is v1 and its addiu v0 comes first (+0x314..+0x320). Tried every source order of the second block's six statements (720) and of the first block's (120), the pad written through a local PadPort pointer, a temp and a plain assignment, the asm barrier at each of the first block's statements, only the one after the state store keeps the original's separate z load, and removing the register pins (46 words): 36 is this shape's floor). Drives a character from the stick/button bits of a controller (a remote-controlled character). Returns at once if the free-look camera is on, the character is mid-clip, in state 3, 0xb or 0x12 and so on; otherwise it stops it, turns it with actor_turn (state 0x2a when that moves it) or sets the move state from the bits (npc_remote_move_state), sends use messages (bit 0x10000000: broadcast 44, and in state 4 an area message 5; bit 0x80000: broadcast 45), gun messages (0x8f / 0x90 by bit 0x40), and on bit 0x400 for the controlled character lets go of the held item and gives control back. A kind-12 character that was walking or backing and now stands plays its stop sound. */
#include "npc.h"
#include "camera_actor.h"
#include "screenfx.h"
#include "input.h"
#include "chase.h"
#include "actor_update.h"
#include "player.h"


void npc_remote_input(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    register char *d asm("$18");   /* nudge: the data block's base is $18 (s2) in the original, read to the voice at the end */
    RwV3d zero;
    RwV3d *velocity;
    Actor *weapon;
    register int previous asm("$21");   /* nudge: the previous state is $21 (s5) in the original, the state constant 4 in $20 */

    if (camera_free_look_state != 0)
        return;
    if (stick_frame_side != 0) {
        if (player_chase_run(actor)) {
            if (npc->state == 0x12)
                return;
            if (actor->flags & ACTOR_CLIP_ONCE)
                return;
            if (npc->state == 13)
                return;
            if (npc->state == 14)
                return;
            npc->state = 0x2a;
            return;
        }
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

    d = ACTOR_DATA(actor);
    zero.x = 0.0f;
    zero.z = 0.0f;
    zero.y = 0.0f;
    velocity = (RwV3d *)((char *)actor + 0xf0);
    actor->velocity.x = zero.x;
    velocity->y = zero.y;
    npc->state = 4;
    asm volatile("" ::: "memory");
    velocity->z = zero.z;
    if (actor_turn((Player *)actor, bits)) {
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
        if (*(Actor **)(d + 0x74) != 0)
            actor_send_message(*(Actor **)(d + 0x74), actor, 0x8f, 0, 0);
    } else {
        if (*(Actor **)(d + 0x74) != 0)
            actor_send_message(*(Actor **)(d + 0x74), actor, 0x90, 0, 0);
    }

    if ((bits & 0x400) && actor == controlled_actor) {
        actor->velocity.x = zero.x;
        npc->state = 4;
        weapon = *(Actor **)(d + 0x74);
        velocity->y = zero.y;
        velocity->z = zero.z;
        pad_ports[0].word_108 &= ~0x20u;
        if (weapon != 0 && weapon->type != 0x117) {
            actor_send_message(weapon, actor, 1, 0, 0);
            *(Actor **)(d + 0x74) = 0;
        } else {
            if (*(int *)(d + 0x0c) == 12 || *(int *)(d + 0x0c) == 13) {
                if (weapon != 0 && weapon->type == 0x117)
                    actor_send_message(weapon, actor, 0x90, 0, 0);
            } else {
                npc_held_items_follow_hand(actor);
            }
            actor_give_control(actor, 0);
        }
    }

    if (actor->type == 12 && npc->state == 4 && (previous == 0x2a || previous == 0x25)) {
        actor_sound_stop(*(int *)(d + 0xc0), 0.4f);
        actor_play_sound(previous == 0x2a ? 0x112 : 0x114, actor, 0, 0.0f, 0.0f, 0);
        *(int *)(d + 0xc0) = -1;
    }
}
