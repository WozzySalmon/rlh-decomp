/* soft_voice_release 0x15c840: takes the voice off the in-use list, pushes it on the free list and updates the counts (and the system's copies); 0 for a null voice, else 1. */
#include "sound.h"

int soft_voice_release(SoundVoice *v)
{
    SoundVoice *next;
    SoundVoice *prev;
    int free_count, active_count;

    if (v == 0)
        return 0;
    next = v->next;
    v->active = 0;
    prev = v->prev;
    if (next == 0) {
        if (prev)
            prev->next = 0;
        else
            sound_voice_list = 0;
    } else if (prev) {
        prev->next = next;
        next->prev = prev;
    } else {
        next->prev = 0;
        sound_voice_list = v->next;
    }
    if (soft_voice_free_list == 0) {
        soft_voice_free_list = v;
        v->next = 0;
    } else {
        v->next = soft_voice_free_list;
        soft_voice_free_list->prev = v;
    }
    v->prev = 0;
    free_count = soft_voice_free_count + 1;
    active_count = soft_voice_active_count - 1;
    soft_voice_free_list = v;
    sound_system.soft_voices_free = free_count;
    sound_system.soft_voices_active = active_count;
    soft_voice_free_count = free_count;
    soft_voice_active_count = active_count;
    return 1;
}
