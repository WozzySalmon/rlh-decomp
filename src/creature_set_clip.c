/* creature_set_clip 0x1167d0: starts a clip unless that clip is already
 * the current one in its layer and still playing (the upper layer for the
 * clips 0x110-0x12c). */
#include "creature.h"

void creature_set_clip(Creature *creature, int clip, int mode)
{
    AnimState *anim = creature->anim;
    int current, playing;

    if ((unsigned int)(clip - 272) < 29) {
        current = anim->upper_clip;
        playing = anim->upper_playing;
    } else {
        current = anim->clip;
        playing = anim->playing;
    }
    if (current == clip && playing != 0)
        return;
    actor_start_clip((Actor *)creature, clip, mode);
}
