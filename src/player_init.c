/* player_init 0x1370d8: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 71 words, original 71; all
 * registers match; five instructions in +0x70..+0xd4 schedule slightly off (talk_owner zero hoisted, breath_on lui
 * and sight/health loads and stores shifted)).
 * Plain C: copying the actor flags through one local and reordering independent stat stores by a build-and-compare
 * search took 30 to 24 words; one-statement blocks around the sight load and the first stat store take it to 21.
 * The forced match's notes: record-typed first-block reads and the void ** zero store
 * fixed the two gp-relative store addresses; empty memory asms with named stat locals and register pins fixed the
 * stat block's schedule.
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

typedef struct { int word; } WordBox;   /* nudge: record alias set for the first block word accesses */

void player_init(Player *p)
{
    char *d = ACTOR_DATA(p);
    int model;                   /* the actor's model word and the data block's, loaded together (see the comment above) */
    int data_model;
    unsigned int flags;
    NpcStats *sp;
    AnimState *anim;
    unsigned short st, f02, hp;
    float sight;
    void *clump;

    /* nudge: the record-typed reads and the void ** store give these accesses the alias sets that keep the
     * original's order of the two zero stores and the model loads. */
    player_init_clear_758 = 0;
    model = p->actor.model;
    data_model = ((WordBox *)(d + 0))->word;
    *(void **)&player_run_disabled = 0;
    PD(int, 0x74) = 0;
    PD(int, 0x7c) = 0;
    if (model != data_model)
        actor_change_model(&p->actor, data_model);
    p->state = PLAYER_IDLE;
    p->actor.anim->state = UPPER_HOLD;
    actor_set_controlled(&p->actor);
    flags = p->actor.flags | 0x800100;
    p->actor.flags = flags;
    p->actor.pre_update = player_build_input;
    /* nudge: a one-statement block around the stats load keeps the original's registers across the stat block
     * without emitting any instruction; reusing `sight` for `1.0f` keeps `$f0` without hoisting into `$f1`. */
    do { sp = (NpcStats *)p->stats; } while (0);
    st = PD(unsigned short, 0x18);
    sight = PD(float, 0x20);
    sp->start_health = st;
    flags = p->actor.flags2;
    f02 = PD(unsigned short, 0x1c);
    sp->field_20 = sight;
    flags |= 0x40;
    sp->field_02 = f02;
    anim = p->actor.anim;
    hp = PD(unsigned short, 0x14);
    player_switch_lock = 0;
    p->actor.flags2 = flags;
    sight = 1.0f;
    PD(int, 0xc4) = 0;
    player_timer_764 = 0.0f;
    clump = anim->clump;
    p->health = hp;
    PD(float, 0x60) = sight;
    breath_on = 0;
    talk_owner = 0;
    talk_next = 0;
    shield_effect_attach(&p->actor, model_first_atomic(clump), 0x80ffa0a0, 8, 0.03f, 0.2f);
}
