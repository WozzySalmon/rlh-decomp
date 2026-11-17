/* player_start_weapon_draw_or_stow 0x139018: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the player's own words read through a base at +0x168, both guards to one shared return 0, and the four fixed registers pinned (anim in $3, upper request in $6, UPPER_DRAW and PLAYER_UPPER_ONCE in $2) with a barrier keeping the upper request's store ahead of the mode's).
 * Starts the weapon draw or
 * holster: sets `state`, then (holding a weapon, and not the pistol when
 * `check_pistol`) upper request 2, upper-body mode UPPER_DRAW, PLAYER_UPPER_ONCE with
 * `state` to return to. Returns 1 if armed that way.
 * Matching: the player's own words are read through a base at +0x168 (the original's `addiu s1,s0,360` with
 * `lw a0,116(s1)` / `lw v1,108(s1)` / `sw a2,164(s1)`), both guards go to one shared `return 0`, and the four
 * values the original keeps in fixed registers are pinned (they write no instruction): the animation record in
 * $3, the upper request in $6 (= a2), and UPPER_DRAW / PLAYER_UPPER_ONCE in $2 (= v0, the two never live at once).
 * The barrier keeps the upper request's store ahead of the animation record's. */
#include "player.h"

int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)
{
    char *data = (char *)p + 0x168;
    register AnimState *anim asm("$3");   /* nudge: the original reads p->actor.anim into v1 */
    register int two asm("$6");           /* nudge: the original's upper request is in a2 */
    register int mode asm("$2");          /* nudge: the original's UPPER_DRAW is in v0 */
    register int once asm("$2");          /* nudge: the original's PLAYER_UPPER_ONCE is in v0 (after `mode` is dead) */

    p->state = state;
    player_start_clip_unless_playing(p, 1, 1);
    if (!actor_is_weapon(*(Actor **)(data + 0x74)))
        goto fail;
    if (check_pistol && *(int *)(data + 0x6c) == WEAPON_FIRST_TYPE)
        goto fail;
    anim = p->actor.anim;
    two = 2;
    mode = UPPER_DRAW;
    asm volatile("" ::: "memory");   /* nudge: the upper request's store stays before the mode's store */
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
