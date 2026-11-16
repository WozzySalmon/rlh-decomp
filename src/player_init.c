/* player_init 0x1370d8: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 71 words, original 71; the first block's two loads and the second clear still come in a different order, and the stat block's stores are scheduled differently (same instructions)).
 * The player kind's init: clears the talk and run-lock globals, loads the model from the data block's first word when it
 * differs from the actor's, makes him the controlled actor (upper-body state UPPER_HOLD), sets the pre-update hook to
 * player_build_input and the flags, copies the saved health/sight values into the stat block, resets the timers, then
 * attaches the shield effect to the model's first atomic. State and animation state are set whatever the model
 * (verified: the branch at +0x2c skips only the actor_change_model call; raw words checked with rlh-dis.sh).
 * Otherwise verified from the disassembly; names inferred. */
#include "player.h"
#include "npc.h"
#include "model.h"
#include "script_actions.h"

OWN(0x40f758, int player_init_clear_758);   /* cleared here, no other user (open) */
OWN(0x40f734, int player_run_disabled);
OWN(0x40f764, float player_timer_764);
OWN(0x40f75c, Actor *talk_owner);

#define PD(type, off) (*(type *)(d + (off)))   /* a field of the data block at +0x168, by its offset in the block */

void player_init(Player *p)
{
    NpcStats *stats;
    char *d = ACTOR_DATA(p);
    int model;                   /* the actor's model word and the data block's, loaded together (see the comment above) */
    int data_model;

    /* The clears and the two loads are in the order the original's schedule places them (none of them depends on
     * another; the remaining two words of the first block are the compiler's choice). */
    player_run_disabled = 0;
    model = p->actor.model;
    data_model = PD(int, 0);
    player_init_clear_758 = 0;
    PD(int, 0x74) = 0;
    PD(int, 0x7c) = 0;
    if (model != data_model)
        actor_change_model(&p->actor, data_model);
    p->state = PLAYER_IDLE;
    p->actor.anim->state = UPPER_HOLD;
    actor_set_controlled(&p->actor);
    p->actor.flags |= 0x800100;
    p->actor.pre_update = player_build_input;
    asm volatile("" ::: "memory");   /* the original stores the hook before the stat block; without the barrier GCC sinks it to +0xc4. Writes no instruction. */
    stats = (NpcStats *)p->stats;
    stats->start_health = PD(unsigned short, 0x18);
    stats->field_20 = PD(float, 0x20);
    p->actor.flags2 |= 0x40;
    asm volatile("" ::: "memory");   /* the original's flags2 store is here, not after field_02 (writes no instruction) */
    stats->field_02 = PD(unsigned short, 0x1c);
    player_switch_lock = 0;
    player_timer_764 = 0.0f;
    p->health = PD(unsigned short, 0x14);
    PD(float, 0x60) = 1.0f;
    PD(int, 0xc4) = 0;
    breath_on = 0;
    talk_owner = 0;
    talk_next = 0;
    shield_effect_attach(&p->actor, model_first_atomic(p->actor.anim->clump), 0x80ffa0a0, 8, 0.03f, 0.2f);
}
