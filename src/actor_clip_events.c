/* actor_clip_events 0x191b58: plays the sound events of the actor's
 * lower clip (upper = 0) or upper clip at its current frame. */
#include "actor.h"
#include "sound.h"

void actor_clip_events(Actor *actor, int upper)
{
    AnimState *anim = actor->anim;
    unsigned int frame = upper ? anim->upper_frame : anim->frame;
    ClipRecord *record = upper ? (ClipRecord *)anim->upper_record : anim->record;

    sound_track_frame(actor, 0, actor->serial, record->track, frame, 0, 0.0f);
}
