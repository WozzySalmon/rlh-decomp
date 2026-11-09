/* soft_voice_pool_create 0x15c6d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Allocates `count` voices of 0xb0 bytes with sound_malloc and links them into the free list (the first one
 * alone; each later one initialised and put at its head), clearing the lists and counts first (verified:
 * disassembly; the port's note). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);                /* the voice pool (verified: gp-relative here; the header's name) */
OWN(0x40fb2c, SoundVoice *soft_voice_free_list);
OWN(0x40fb30, int soft_voice_free_count);
OWN(0x40fb34, int soft_voice_active_count);

void soft_voice_pool_create(int count)
{
    unsigned int i;
    SoundVoice *v;

    soft_voice_free_list = 0;
    soft_voice_free_count = 0;
    sound_voice_list = 0;
    soft_voice_active_count = 0;
    sound_voices = sound_malloc(count * 176);
    for (i = 0; i < (unsigned int)count; i++) {
        if (soft_voice_free_list == 0) {
            v = sound_voices + i;
            soft_voice_free_list = v;
            v->next = 0;
            v->prev = 0;
        } else {
            v = sound_voices + i;
            soft_voice_init(v);
            v->prev = 0;
            v->next = soft_voice_free_list;
            soft_voice_free_list->prev = v;
            soft_voice_free_list = v;
        }
        soft_voice_free_count++;
    }
}
