/* npc_talk_clip 0x130fb0: picks the clip a talking character plays from
 * npc_talk_clips ({1, 160, 161, 163}): 0 while the current one still plays,
 * 1 if the model has none of them, else a random one it has that is not the
 * current clip. */
#include "gameplay.h"
#include "rand.h"

int npc_talk_clip(Actor *actor)
{
    int current = actor->anim->clip;
    int usable = 0, i, pick;

    for (i = 0; i < 4; i++) {
        int clip = npc_talk_clips[i];

        if (current == clip && !actor_clip_done(actor) && !(actor->anim->mode & ANIM_BOUND))
            return 0;
        if (clip != 1 && anim_clip_lookup(clip, actor->anim->group))
            usable++;
    }
    if (usable == 0)
        return 1;
    pick = current;
    while (pick == actor->anim->clip || !anim_clip_lookup(pick, actor->anim->group))
        pick = npc_talk_clips[rand_int_range(0, 100) & 3];
    return pick;
}
