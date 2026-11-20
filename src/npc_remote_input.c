/* npc_remote_input 0x131fb8: UNCHECKED (match_check.py: NO MATCH, 178 words differ, ours 214 words, original 217;
 * without the pins the data block's base and the pad mask take other registers (s2 and s1 swap), and the voice
 * read at the end follows; 2026-11-20: was a forced match, its six register pins and nine empty asms dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: n03's pad-mask y chain fixed the a0 copy pair and an
 * empty asm feeding the weapon load into the previous-state chain made sched2 issue that load before the zero.z
 * reload.
 * Drives a character from the stick/button bits of a controller (a remote-controlled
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
#include "input.h"
#include "chase.h"
#include "actor_update.h"
#include "player.h"

#define ND(field) (DATA_OWNER(Npc, d)->field)   /* an Npc field in this actor's data block */


void npc_remote_input(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    char *d;
    /* Read the weapon, kind and voice through the data block's owner, by the names in include/npc.h. */
    RwV3d zero;
    RwV3d *velocity;
    Actor *weapon;
    int pword;
    Actor *a0;
    unsigned int arg1;
    int previous;

    if (camera_free_look_state != 0)
        return;
    if (stick_frame_side != 0) {
        if (player_chase_run(actor)) {
            if (npc->state == NPC_STATE_ONE_SHOT)
                return;
            if (actor->flags & ACTOR_CLIP_ONCE)
                return;
            if (npc->state == NPC_STATE_SCRIPT)
                return;
            if (npc->state == NPC_STATE_SCRIPT_STEP)
                return;
            npc->state = NPC_STATE_RUN;
            return;
        }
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

    d = ACTOR_DATA(actor);
    zero.x = 0.0f;
    zero.z = 0.0f;
    zero.y = 0.0f;
    velocity = (RwV3d *)((char *)actor + 0xf0);
    actor->velocity.x = zero.x;
    velocity->y = zero.y;
    npc->state = NPC_STATE_IDLE;
    a0 = actor;
    arg1 = bits;
    velocity->z = zero.z;
    if (actor_turn((Player *)a0, arg1)) {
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
        if (ND(weapon) != 0)
            actor_send_message(ND(weapon), actor, 0x8f, 0, 0);
    } else {
        if (ND(weapon) != 0)
            actor_send_message(ND(weapon), actor, 0x90, 0, 0);
    }

    if ((bits & 0x400) && actor == controlled_actor) {
        weapon = ND(weapon);
        pword = pad_ports[0].pressed;
        pword &= ~0x20u;
        { float vx = zero.x; float vy = zero.y, s1,s2;
          actor->velocity.x = vx;
          velocity->y = vy;
          s1 = vy;
          s2 = s1;
          velocity->z = zero.z;
          pad_ports[0].pressed = pword; }
        npc->state = NPC_STATE_IDLE;
        a0 = weapon;
        if (weapon != 0 && weapon->type != 0x117) {
            actor_send_message(weapon, actor, MSG_START, 0, 0);
            ND(weapon) = 0;
        } else {
            if (ND(kind) == 12 || ND(kind) == 13) {
                if (a0 != 0 && weapon->type == 0x117)
                    actor_send_message(weapon, actor, 0x90, 0, 0);
            } else {
                npc_held_items_follow_hand(actor);
            }
            actor_give_control(actor, 0);
        }
    }

    if (actor->type == 12 && npc->state == NPC_STATE_IDLE && (previous == NPC_STATE_RUN || previous == NPC_STATE_WALK)) {
        actor_sound_stop(ND(voice), 0.4f);
        { int test = previous == NPC_STATE_RUN;
          actor_play_sound(test ? 0x112 : 0x114, actor, 0, 0.0f, 0.0f, 0);
 }
        ND(voice) = -1;
    }
}
