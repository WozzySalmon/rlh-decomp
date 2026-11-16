/* soft_voice_release 0x15c840: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the free
 * counts are updated in place, the voice is a plain parameter, and a memory clobber keeps v->prev = 0 above them).
 * Takes the voice off the in-use list, pushes it on the free list and updates the counts (and the system's
 * copies); 0 for a null voice, else 1. The memory clobber after v->prev = 0 holds that store where the original
 * has it: without it the scheduler moves it below the count updates. */
#include "sound.h"

OWN(0x40fb2c, SoundVoice *soft_voice_free_list);
OWN(0x40fb30, int soft_voice_free_count);
OWN(0x40fb34, int soft_voice_active_count);

int soft_voice_release(SoundVoice *v)
{
    if (v != 0) {
        v->active = 0;
        if (v->next == 0) {
            if (v->prev == 0)
                sound_voice_list = 0;
            else
                v->prev->next = 0;
        } else if (v->prev == 0) {
            v->next->prev = 0;
            sound_voice_list = v->next;
        } else {
            v->prev->next = v->next;
            v->next->prev = v->prev;
        }
        if (soft_voice_free_list == 0) {
            soft_voice_free_list = v;
            v->next = 0;
        } else {
            v->next = soft_voice_free_list;
            soft_voice_free_list->prev = v;
        }
        v->prev = 0;
        asm volatile("" ::: "memory");
        soft_voice_free_count++;
        soft_voice_active_count--;
        soft_voice_free_list = v;
        sound_system.soft_voices_free = soft_voice_free_count;
        sound_system.soft_voices_active = soft_voice_active_count;
        return 1;
    }
    return 0;
}
