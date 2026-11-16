/* player_pose_clip 0x138f98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one compound if
 * reaching a single return 1 at the end, and the player's data block (+0x168) reached through its own pointer; the
 * armed tail as an if/else).
 * The clip of the weapon pose (PLAYER_WEAPON_POSE): 1
 * (restart) unless a weapon with the raised flag is held, with no draw
 * request (2) and the upper-body mode not 2; then 0x38, or 0x9b when the
 * armed flag is set.
 * The tests are one compound if: the original branches to a single return 1
 * at the end (verified from its branches), and the data block (+0x168 on) is
 * reached through its own pointer, which is the register the original keeps. */
#include "player.h"

/* a field of the player's data block (+0x168 on), through that base pointer */
#define PD(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))

int player_pose_clip(Player *p)
{
    char *base = ACTOR_DATA(p);

    if (actor_is_weapon(PD(weapon)) && PD(upper_request) != 2 &&
        p->actor.anim->state != UPPER_RESTART && (PD(weapon)->mode_flags & 1)) {
        if (PD(armed))
            return 0x9b;
        else
            return 0x38;
    }
    return 1;
}
