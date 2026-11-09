/* player_init 0x1370d8: UNCHECKED (match_check.py: NO MATCH, 64 words differ, ours 72 words, original 72; the code is the same but the scheduler puts the loads of the data block's model word after the first store, and the function address and the breath_on high half later than the original does, so most words sit one or two places off). The player kind's init: clears the talk and run-lock globals, loads the model from the data block's first word when it differs from the actor's, makes him the controlled actor (upper-body state 1), sets the pre-update hook to player_build_input and the flags, copies the saved health/sight values into the stat block, resets the timers, then attaches the shield effect to the model's first atomic (verified from the disassembly; names inferred). */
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
    char *d = (char *)p + 0x168;

    player_init_clear_758 = 0;
    player_run_disabled = 0;
    PD(int, 0x74) = 0;
    PD(int, 0x7c) = 0;
    if (p->actor.model != PD(int, 0)) {
        actor_change_model(&p->actor, PD(int, 0));
        p->state = 1;
        p->actor.anim->state = 1;
    }
    actor_set_controlled(&p->actor);
    p->actor.flags |= 0x800100;
    p->actor.pre_update = player_build_input;
    stats = (NpcStats *)p->stats;
    stats->start_health = PD(unsigned short, 0x18);
    stats->field_20 = PD(float, 0x20);
    p->actor.flags2 |= 0x40;
    stats->field_02 = PD(unsigned short, 0x1c);
    player_switch_lock = 0;
    PD(int, 0xc4) = 0;
    player_timer_764 = 0.0f;
    p->health = PD(unsigned short, 0x14);
    PD(float, 0x60) = 1.0f;
    breath_on = 0;
    talk_owner = 0;
    talk_next = 0;
    shield_effect_attach(0.03f, 0.2f, &p->actor, model_first_atomic(p->actor.anim->clump), 0x80ffa0a0, 8);
}
