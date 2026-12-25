/* player_init 0x1370d8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the data block's
 * fields have their real types: the shorts are the low halves of whole words, and the run lock is
 * an enum).
 * The player kind's init: clears the talk and run-lock globals, loads the model from the data block's first word
 * when it differs from the actor's, makes him the controlled actor (upper-body state UPPER_HOLD), sets the
 * pre-update hook to player_build_input and the flags, copies the saved health/sight values into the stat block,
 * resets the timers, then attaches the shield effect to the model's first atomic. State and animation state are set
 * whatever the model (verified: the branch at +0x2c skips only the actor_change_model call; raw words checked with
 * rlh-dis.sh). Otherwise verified from the disassembly; names inferred. */
#include "player.h"
#include "npc.h"
#include "model.h"
#include "script_actions.h"

OWN(0x40f758, int player_init_clear_758);   /* cleared here, no other user (open) */
OWN(0x40f734, int player_run_disabled);
OWN(0x40f764, float player_timer_764);
OWN(0x40f75c, Actor *talk_owner);

typedef enum RunLock {
    RUN_ALLOWED,
    RUN_LOCKED
} RunLock;

#define PD(type, off) (*(type *)(d + (off)))   /* a field of the data block at +0x168, by its offset in the block */

void player_init(Player *p)
{
    char *d = ACTOR_DATA(p);
    NpcStats *stats;

    player_init_clear_758 = 0;
    /* Stored as an enum (verified: the loads below pass this store, which they could not if it were an int; the other
     * users read it as an int). */
    *(RunLock *)&player_run_disabled = RUN_ALLOWED;
    DATA_OWNER(Player, d)->weapon = 0;
    DATA_OWNER(Player, d)->item = 0;
    if (p->actor.model != DATA_OWNER(Player, d)->template_model)
        actor_change_model(&p->actor, DATA_OWNER(Player, d)->template_model);
    p->state = PLAYER_IDLE;
    p->actor.anim->state = UPPER_HOLD;
    actor_set_controlled(&p->actor);
    p->actor.flags |= 0x800100;
    p->actor.pre_update = player_build_input;
    stats = (NpcStats *)p->stats;
    stats->start_health = DATA_OWNER(Player, d)->max_health;
    stats->armor = DATA_OWNER(Player, d)->armor_value;
    stats->view_angle = DATA_OWNER(Player, d)->view_angle;
    player_timer_764 = 0.0f;
    p->health = DATA_OWNER(Player, d)->spawn_health;
    talk_owner = 0;
    player_switch_lock = 0;
    talk_next = 0;
    p->actor.flags2 |= 0x40;
    PD(float, 0x60) = 1.0f;
    PD(int, 0xc4) = 0;
    breath_on = 0;
    shield_effect_attach(&p->actor, model_first_atomic(p->actor.anim->clump), 0.03f, 0x80ffa0a0, 0.2f, 8);
}
