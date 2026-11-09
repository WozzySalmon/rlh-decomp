/* platform_lower 0x1ce0c0: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 35 words, original 35; the float-argument move 'mov.s f13,f12' and 'daddu a3,zero,zero' before the tail call are scheduled in the other order). Starts a platform lowering: if the level has its clip 104 for the model, plays it with mode 6, sets state 4 (lowering) and plays the sound at data +0x48 (tail call); with no clip it goes straight to state 0 (down). */
#include "platform.h"
#include "anim.h"

void platform_lower(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);
    
    if (actor->model && anim_clip_lookup(104, actor->model)) {
        actor_start_clip(actor, 104, 6);
        p->state = 4;
        actor_play_sound(*(int *)((char *)p + 0x48), actor, 0, 0, 0.0f, 0.0f);
    } else {
        p->state = 0;
    }
}
