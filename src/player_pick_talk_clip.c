/* player_pick_talk_clip 0x1379e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one 'pick'
 * local holds anim->clip from the top: the first loop compares it and the random loop re-tests it before
 * reassigning, and the C first loop test is pick == clip (the original's bne s1,s0)).
 * Nick's next talking clip from
 * player_talk_clips: 0 while one of them still plays (not done and not yet
 * bound), 1 when his model has none of them, else a random one the model
 * has that is not the current clip. */
#include "player.h"
#include "rand.h"

int player_pick_talk_clip(Player *p)
{
    int usable = 0, i, pick;

    pick = p->actor.anim->clip;
    for (i = 5; i != -1; i--) {
        int clip = player_talk_clips[i];

        if (pick == clip && !actor_clip_done(&p->actor) && !(p->actor.anim->mode & ANIM_BOUND))
            return 0;
        if (clip != 1 && anim_clip_lookup(clip, p->actor.anim->group))
            usable++;
    }
    if (usable == 0)
        return 1;
    while (pick == p->actor.anim->clip || !anim_clip_lookup(pick, p->actor.anim->group))
        pick = player_talk_clips[(unsigned int)rand_int_range(0, 100) % 6];
    return pick;
}
