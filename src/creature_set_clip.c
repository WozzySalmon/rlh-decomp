/* creature_set_clip 0x1167d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since each layer's
 * clip test sits inside its arm and jumps to the start, and the playing test is shared after the arms).
 * Starts a clip unless that clip is already the current one in its layer and still playing (the upper layer for
 * the clips 0x110-0x12c). */
#include "creature.h"

void creature_set_clip(Creature *creature, int clip, int mode)
{
    AnimState *anim = creature->anim;
    int playing;

    /* The original tests each layer's current clip inside its own arm and jumps to the start, then shares the
       playing test after them (verified from the disassembly). The two gotos are needed for the match: a one-pass
       loop with `break` instead puts an 8-byte alignment nop ahead of the lower arm, and 14 words differ. */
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
