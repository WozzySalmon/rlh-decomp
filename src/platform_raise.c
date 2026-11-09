/* platform_raise 0x1ce030: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 36 words, original 36; the float-argument move 'mov.s f13,f12' and 'daddu a3,zero,zero' before the tail call are scheduled in the other order). Starts a platform rising: if the level has its clip 104 for the model, plays it once (mode 2), sets state 1 (raising) and plays the sound whose handle word is at data +0x44 (as a tail call); with no clip it goes straight to state 2 (up). */
#include "platform.h"
#include "anim.h"

void platform_raise(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);

    if (actor->model && anim_clip_lookup(104, actor->model)) {
        actor_start_clip(actor, 104, 2);
        p->state = 1;
        actor_play_sound(*(int *)((char *)p + 0x44), actor, 0, 0, 0.0f, 0.0f);
        return;
    }
    p->state = 2;
}
