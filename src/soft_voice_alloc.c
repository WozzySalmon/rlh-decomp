/* soft_voice_alloc 0x15c798: takes a soft voice off the free list, initialises it, links it at the head of the in-use list and updates the counts; returns it or 0. */
#include "sound.h"

SoundVoice *soft_voice_alloc(void)
{
    SoundVoice *v = 0;

    if (soft_voice_free_list != 0) {
        v = soft_voice_free_list;
        soft_voice_free_count--;
        soft_voice_free_list = v->next;
    }
    if (v != 0) {
        soft_voice_init(v);
        v->active = 1;
        if (sound_voice_list == 0) {
            v->next = 0;
        } else {
            v->next = sound_voice_list;
            sound_voice_list->prev = v;
        }
        v->prev = 0;
        soft_voice_active_count++;
        sound_voice_list = v;
    }
    sound_system.soft_voices_free = soft_voice_free_count;
    sound_system.soft_voices_active = soft_voice_active_count;
    return v;
}
