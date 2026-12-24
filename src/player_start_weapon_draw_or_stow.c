/* player_start_weapon_draw_or_stow 0x139018: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * the upper-body request is an enum).
 * Starts the weapon draw or holster: sets `state`, then (holding a weapon, and not the pistol when `check_pistol`)
 * upper request 2, upper-body mode UPPER_DRAW, PLAYER_UPPER_ONCE with `state` to return to. Returns 1 if armed that
 * way. Matching: the player's own words are read through a base at +0x168 (the original's `addiu s1,s0,360` with `lw
 * a0,116(s1)` / `lw v1,108(s1)` / `sw a2,164(s1)`), both guards go to one shared `return 0`, and the two values the
 * original keeps in fixed registers are pinned (they write no instruction): the upper request in $6 (= a2) and
 * PLAYER_UPPER_ONCE in $2 (= v0). The barrier keeps the upper request's store ahead of the animation record's. */
#include "player.h"

/* An enum, not an int (verified: the store order depends on it; the header keeps the int its other users read). */
typedef enum UpperRequest {
    UPPER_REQUEST_NONE,
    UPPER_REQUEST_DRAW,
    UPPER_REQUEST_HOLSTER
} UpperRequest;

/* The words this reads of the player's data block (player +0x168). */
typedef struct {
    char unknown_00[0x6c];
    int weapon_type;             /* +0x6c */
    char unknown_70[4];
    Actor *weapon;               /* +0x74 */
    char unknown_78[0x2c];
    UpperRequest upper_request;  /* +0xa4 */
} DrawData;

int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)
{
    DrawData *d = (DrawData *)ACTOR_DATA(&p->actor);

    p->state = state;
    player_start_clip_unless_playing(p, 1, 1);
    if (actor_is_weapon(d->weapon) && (!check_pistol || d->weapon_type != WEAPON_FIRST_TYPE)) {
        p->actor.anim->state = UPPER_DRAW;
        d->upper_request = UPPER_REQUEST_HOLSTER;
        player_start_clip_unless_playing(p, 1, 1);
        p->state_return = state;
        p->state = PLAYER_UPPER_ONCE;
        return 1;
    }
    return 0;
}
