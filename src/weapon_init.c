/* weapon_init 0x1459a8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the data block is
 * reached through a pointer at +0x168 and void gives the sibling jump to item_init).
 * Gives the weapon its model, clears its effect actor
 * (+0x240) and effect handle (+0x248) and its state flags (+0x264), hides it
 * when mode_flags has bit 0x8000 (actor flag 0x80), then runs item_init. */
#include "weapon.h"
#include "item.h"

/* The original reaches the data block (+0x168 on) through a pointer to it, as
 * player_message does for the player's (verified: its addiu s1,s0,360, then
 * the fields at 0x1c, 0xd8, 0xe0 and 0xfc off it). */
#define WD(field) (*(typeof(((Weapon *)0)->field) *)(base + ((int)&((Weapon *)0)->field - (int)&((Weapon *)0)->model)))

/* void: the original ends in a jump to item_init, a void function's sibling
 * call, which leaves item_init's value in v0 as before (verified). */
void weapon_init(Weapon *weapon)
{
    char *base = (char *)&weapon->model;

    actor_change_model(&weapon->actor, weapon->model);
    WD(effect_actor) = 0;
    WD(effect_handle) = 0;
    if (WD(mode_flags) & 0x8000)
        weapon->actor.flags |= 0x80;
    WD(state_flags) = 0;
    item_init(&weapon->actor);
}
