/* npc_remote_input 0x131fb8: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since n03's pad-mask
 * y chain fixed the a0 copy pair and an empty asm feeding the weapon load into the previous-state chain made
 * sched2 issue that load before the zero.z reload).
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


void npc_remote_input(Actor *actor, unsigned int bits)
{
    Npc *npc = (Npc *)actor;
    register char *d asm("$18");   /* nudge: the data block's base is $18 (s2) in the original, read to the voice at the end */
    /* The original reads Npc fields off this base: d + 0x74 is npc->weapon, d + 0x0c npc->kind and d + 0xc0
     * npc->voice (verified: the same offsets as include/npc.h). Written as npc->field, 206 words differ. */
    RwV3d zero;
    RwV3d *velocity;
    Actor *weapon;
    register int pword asm("$2");   /* nudge: the pad mask is $2 (v0) in the original */
    register Actor *a0 asm("$4");   /* nudge: one $4 (a0) value: actor_turn's actor, later the weapon copy, as in the original */
    register unsigned int arg1 asm("$5");   /* nudge: turn's bits argument is $5 (a1) in the original */
    register int previous asm("$21");   /* nudge: the previous state is $21 (s5) in the original, the state constant 4 in $20 */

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

    asm volatile("" ::: "memory");   /* nudge: keep the data-base construction after the guards */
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
    asm volatile("" ::: "memory");   /* nudge: the z store stays after the turn arguments */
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
        if (*(Actor **)(d + 0x74) != 0)
            actor_send_message(*(Actor **)(d + 0x74), actor, 0x8f, 0, 0);
    } else {
        if (*(Actor **)(d + 0x74) != 0)
            actor_send_message(*(Actor **)(d + 0x74), actor, 0x90, 0, 0);
    }

    if ((bits & 0x400) && actor == controlled_actor) {
        weapon = *(Actor **)(d + 0x74);
        pword = pad_ports[0].word_108;
        pword &= ~0x20u;
        { register float vx asm("$f0") = zero.x;   /* nudge: x in $f0 leaves the y chain in $f1 */ float vy = zero.y, s1,s2;
          actor->velocity.x = vx;
          velocity->y = vy;
          /* nudge: two empty steps on the y value keep the y load ahead of the pad-base addiu */
          asm("" : "=&f"(s1) : "0"(vy));
          asm("" : "=&f"(s2) : "0"(s1));
          velocity->z = zero.z;
          asm("" : "=r"(pword) : "0"(pword), "f"(s2));   /* nudge: the pad mask waits for the y chain */
          pad_ports[0].word_108 = pword; }
        npc->state = NPC_STATE_IDLE;
        a0 = weapon;
        asm("" : "=r"(d) : "0"(d), "r"(a0));   /* nudge: the copy gets a dependent, so it outranks the z store */
        asm("" : "=r"(previous) : "0"(previous), "r"(weapon));   /* nudge: the weapon load gains a dependent on the long previous-state chain */
        if (weapon != 0 && weapon->type != 0x117) {
            actor_send_message(weapon, actor, MSG_START, 0, 0);
            *(Actor **)(d + 0x74) = 0;
        } else {
            if (*(int *)(d + 0x0c) == 12 || *(int *)(d + 0x0c) == 13) {
                if (a0 != 0 && weapon->type == 0x117)
                    actor_send_message(weapon, actor, 0x90, 0, 0);
            } else {
                npc_held_items_follow_hand(actor);
            }
            actor_give_control(actor, 0);
        }
    }

    if (actor->type == 12 && npc->state == NPC_STATE_IDLE && (previous == NPC_STATE_RUN || previous == NPC_STATE_WALK)) {
        actor_sound_stop(*(int *)(d + 0xc0), 0.4f);
        { int test = previous == NPC_STATE_RUN;
          actor_play_sound(test ? 0x112 : 0x114, actor, 0, 0.0f, 0.0f, 0);
          asm volatile("" : : "r"(previous)); /* nudge: keep previous live past the sound call */ }
        asm volatile("" ::: "$2");   /* nudge: the voice reload takes $2 in the original */
        *(int *)(d + 0xc0) = -1;
    }
}
