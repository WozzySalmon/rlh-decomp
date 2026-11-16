/* npc_talk_clip 0x130fb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the original
 * reuses the current clip's variable for the random pick).
 * Picks the clip a talking character plays from
 * npc_talk_clips ({1, 160, 161, 163}): 0 while the current one still plays,
 * 1 if the model has none of them, else a random one it has that is not the
 * current clip. */
#include "gameplay.h"
#include "rand.h"

/* current is reused for the pick (verified: the original keeps both in s1 and
 * has no copy from one to the other). */
int npc_talk_clip(Actor *actor)
{
    int current = actor->anim->clip;
    int usable = 0;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        int clip = npc_talk_clips[i];

        if (current == clip && !actor_clip_done(actor) && !(actor->anim->mode & ANIM_BOUND))
            return 0;
        if (clip != 1 && anim_clip_lookup(clip, actor->anim->group))
            usable++;
    }
    if (usable == 0)
        return 1;
    while (current == actor->anim->clip || !anim_clip_lookup(current, actor->anim->group))
        current = npc_talk_clips[rand_int_range(0, 100) & 3];
    return current;
}
