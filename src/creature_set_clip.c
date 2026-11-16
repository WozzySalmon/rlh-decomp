/* creature_set_clip 0x1167d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since each layer's
 * clip test moved inside its arm and the playing test is shared after them).
 * Starts a clip unless that clip is already
 * the current one in its layer and still playing (the upper layer for the
 * clips 0x110-0x12c). */
#include "creature.h"

void creature_set_clip(Creature *creature, int clip, int mode)
{
    AnimState *anim = creature->anim;
    int playing;

    /* The original tests each layer's current clip inside its own arm, jumping
     * to the start, and shares the playing test after them (verified from the
     * disassembly). */
    if ((unsigned int)(clip - 272) < 29) {
        if (anim->upper_clip != clip)
            goto start;
        playing = anim->upper_playing;
    } else {
        if (anim->clip != clip)
            goto start;
        playing = anim->playing;
    }
    if (playing != 0)
        return;
start:
    actor_start_clip((Actor *)creature, clip, mode);
}
