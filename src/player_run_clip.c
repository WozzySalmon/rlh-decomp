/* player_run_clip 0x138ee8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the weapon is
 * read through the player data base (+0x168) and the returned clip is pinned to $2, which keeps the call's result
 * in v1 as the original has it and lets the 0x2a return fill the branch's delay slot).
 * The run clip: 0x2a, or 0x35 holding a weapon
 * whose raised flag is set. */
#include "player.h"

/* The player's own words (+0x168 on) are read through a base pointer: the original keeps p + 0x168 in s0 and reads
 * the weapon (+0x74) off it. */
#define PF(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))

int player_run_clip(Player *p)
{
    char *base = ACTOR_DATA(&p->actor);
    /* nudge: pinning the returned clip to $2 keeps the call's result in v1 (a copy the original has) and lets the
     * 0x2a return fill the branch's delay slot, as npc_idle_clip's pin does. */
    register int clip asm("$2");
    int armed;

    armed = actor_is_weapon(PF(weapon));
    clip = 0x2a;
    if (!armed)
        return clip;
    clip = (PF(weapon)->mode_flags & 1) ? 0x35 : 0x2a;
    return clip;
}
