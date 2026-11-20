/* player_start_weapon_draw_or_stow 0x139018: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 44 words,
 * original 44; the weapon pointer, the 2 and the 22 sit in other registers and their stores come in another order;
 * 2026-11-20: was a forced match, its two register pins and empty asm dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the player's own words read through a base at +0x168, both guards to one shared return
 * 0, the upper request in $6 and PLAYER_UPPER_ONCE in $2 pinned, and a barrier keeping the upper request's store
 * ahead of the mode's.
 * Starts the weapon draw or
 * holster: sets `state`, then (holding a weapon, and not the pistol when
 * `check_pistol`) upper request 2, upper-body mode UPPER_DRAW, PLAYER_UPPER_ONCE with
 * `state` to return to. Returns 1 if armed that way.
 * Matching: the player's own words are read through a base at +0x168 (the original's `addiu s1,s0,360` with
 * `lw a0,116(s1)` / `lw v1,108(s1)` / `sw a2,164(s1)`), both guards go to one shared `return 0`, and the two
 * values the original keeps in fixed registers are pinned (they write no instruction): the upper request in
 * $6 (= a2) and PLAYER_UPPER_ONCE in $2 (= v0). The barrier keeps the upper request's store ahead of the
 * animation record's. */
#include "player.h"

int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)
{
    char *data = (char *)p + 0x168;
    AnimState *anim;
    int two;
    int mode;
    int once;

    p->state = state;
    player_start_clip_unless_playing(p, 1, 1);
    if (!actor_is_weapon(*(Actor **)(data + 0x74)))
        goto fail;
    if (check_pistol && *(int *)(data + 0x6c) == WEAPON_FIRST_TYPE)
        goto fail;
    anim = p->actor.anim;
    two = 2;
    mode = UPPER_DRAW;
    *(int *)(data + 0xa4) = two;
    anim->state = mode;
    player_start_clip_unless_playing(p, 1, 1);
    once = PLAYER_UPPER_ONCE;
    p->state_return = state;
    p->state = once;
    return 1;
fail:
    return 0;
}
