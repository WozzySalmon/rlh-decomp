/* player_weapon_hold 0x1390c8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the player's
 * weapon and upper_request are read through the +0x168 base (addiu s1,p,360, lw 116(s1), lw 164(s1)) and the
 * weapon's mode_flags through its own +0x168 base, and the tail reloads p->actor.anim after the clip tests instead
 * of keeping the body's copy).
 * Keeps the weapon-hold pose on the upper
 * body. With a weapon held, outside the walking, use, melee, hit and dead
 * states and the clips 0x9b, 0xf3, 0xf4, 0xf1, with no dodge running, not
 * aiming (request 3) and the raised flag set, it starts the hold clip
 * (0x114). Otherwise a stopped-but-running upper clip is restarted with
 * mode 0x100.
 * The original works from the player's own words, past the Actor
 * (Player.weapon and .upper_request at +0x168 + 0x74 / 0xa4: addiu s1,p,360,
 * lw 116(s1), lw 164(s1)) and from the weapon's own words (mode_flags at
 * +0x168 + 0x1c: addiu a1,weapon,360, lw 28(a1)), so they are read as
 * offsets here (verified). */
#include "player.h"

void player_weapon_hold(Player *p)
{
    char *data = ACTOR_DATA(p);
    AnimState *anim;

    if (actor_is_weapon(*(Weapon **)(data + 0x74))) {
        char *weapon_data = ACTOR_DATA(*(Weapon **)(data + 0x74));
        int state = p->state;

        if (state != PLAYER_WALK && state != PLAYER_RUN_FORWARD && state != PLAYER_STICK_MOVE
            && state != PLAYER_USE_HIGH
            && state != PLAYER_USE_MEDIUM && state != PLAYER_USE_MEDIUM_ALT && state != PLAYER_USE_LOW
            && state != PLAYER_MELEE
            && state != PLAYER_PICKUP_ITEM && state != PLAYER_HIT_REACTION && state != PLAYER_DEAD) {
            int clip = p->actor.anim->clip;

            if (clip != 0x9b && clip != 0xf3 && clip != 0xf4 && clip != 0xf1
                && player_dodge_timer == 0 && *(int *)(data + 0xa4) != 3
                && (*(unsigned int *)(weapon_data + 0x1c) & 1)) {
                player_start_clip_unless_playing(p, 0x114, 1);
                return;
            }
        }
    }
    anim = p->actor.anim;
    if (anim->upper_playing && !(anim->upper_mode & 0x100))
        actor_start_clip(&p->actor, anim->upper_clip, 0x100);
}
