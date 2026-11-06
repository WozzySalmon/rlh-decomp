/* actor_start_clip 0x192070: starts `clip` on the actor. The clips
 * 0x110-0x12c are upper-body ones and get mode bit 0x80 (verified); a
 * play-once start (mode bit 2) of a lower clip sets ACTOR_CLIP_ONCE. */
#include "actor.h"

#define CLIP_UPPER_FIRST 0x110
#define CLIP_UPPER_LAST  0x12c
#define MODE_ONCE  0x2   /* inferred from the flag it sets */
#define MODE_UPPER 0x80  /* verified: the upper layer (animation-rules.md) */

void actor_start_clip(Actor *actor, int clip, int mode)
{
    if ((unsigned int)(clip - CLIP_UPPER_FIRST) <= CLIP_UPPER_LAST - CLIP_UPPER_FIRST)
        mode |= MODE_UPPER;
    anim_set_clip(actor->anim, clip, mode);
    if ((mode & MODE_ONCE) && !(mode & MODE_UPPER))
        actor->flags |= ACTOR_CLIP_ONCE;
}
