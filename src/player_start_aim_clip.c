/* player_start_aim_clip 0x137b28: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the then arm is
 * the original's main body and its calls need an explicit return after them (without it they are jal + a jump to
 * the return, not the original's sibling calls), and the player's and the weapon's fields go through a data-block
 * base (+0x168) as the original builds them).
 * Starts the upper-body aim clip of the
 * held weapon's type (weapon_rows). While aiming in PLAYER_WEAPON_POSE with the
 * raised-pose flag clear, a stopped upper clip is only restarted (mode
 * 0x100); otherwise the aim clip starts unless it is already the upper
 * clip (mode 0x41 over the clip 0x9b, else 0x11).
 * The original reaches the player's and the weapon's data block through a base (p + 0x168, weapon + 0x168):
 * the player's weapon type and weapon are at +0x6c and +0x74 of that base, the weapon's mode_flags at +0x1c
 * (verified in this function and player_try_fire), so they are written that way here. */
#include "player.h"

void player_start_aim_clip(Player *p)
{
    char *body = (char *)p + 0x168;                                 /* the player's data block */
    char *weapon = *(char **)(body + 0x74);                         /* +0x74: Player.weapon, the held weapon actor */
    unsigned int *weapon_words = (unsigned int *)(weapon + 0x168);  /* the weapon's data block */
    int aim_clip = weapon_rows[*(int *)(body + 0x6c) - WEAPON_FIRST_TYPE].aim_clip;
    AnimState *anim;

    if (p->state != PLAYER_WEAPON_POSE || (weapon_words[7] & 1)) {
        anim = p->actor.anim;
        if (anim->upper_clip == aim_clip)
            return;
        if (anim->clip == 0x9b) {
            actor_start_clip(&p->actor, aim_clip, 0x41);
            return;
        } else {
            actor_start_clip(&p->actor, aim_clip, 0x11);
            return;
        }
    } else {
        anim = p->actor.anim;
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(&p->actor, anim->upper_clip, 0x100);
    }
}
