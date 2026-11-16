/* platform_raise 0x1ce030: byte for byte the original's (match_check.py: MATCH, 2026-11-09 )
 * , since actor_play_sound's parameters are in the original's order (pass 2, batch 003). Starts a platform rising:
 * if the level has its clip 104 for the model, plays it once (mode 2), sets state 1 (raising) and plays the sound
 * whose handle word is at data +0x44 (as a tail call); with no clip it goes straight to state 2 (up). */
#include "platform.h"
#include "anim.h"

void platform_raise(Actor *actor)
{
    PlatformData *p = PLATFORM(actor);

    if (actor->model && anim_clip_lookup(104, actor->model)) {
        actor_start_clip(actor, 104, 2);
        p->state = 1;
        actor_play_sound(*(int *)((char *)p + 0x44), actor, 0, 0.0f, 0.0f, 0);
        return;
    }
    p->state = 2;
}
