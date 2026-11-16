/* actor_clip_events 0x191b58: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the clip's
 * track is picked by its own ternary (a local void *track) instead of through the record pointer, which puts the
 * volume's mtc1 right after the track load).
 * Plays the sound events of the actor's
 * lower clip (upper = 0) or upper clip at its current frame. */
#include "actor.h"
#include "sound.h"

void actor_clip_events(Actor *actor, int upper)
{
    AnimState *anim = actor->anim;
    unsigned int frame = upper ? anim->upper_frame : anim->frame;
    void *track = upper ? ((ClipRecord *)anim->upper_record)->track : anim->record->track;

    sound_track_frame(actor, 0, actor->serial, track, frame, 0, 0.0f);
}
