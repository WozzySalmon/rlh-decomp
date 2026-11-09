/* soft_voice_pool_destroy 0x15c8f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Releases every voice still on the in-use list, frees the pool and clears the pool's pointer and free-list
 * words (verified: disassembly; the port's note). */
#include "sound.h"

OWN(0x40fb28, SoundVoice *sound_voices);                /* the voice pool (verified: gp-relative here; the header's name) */
OWN(0x40fb2c, SoundVoice *soft_voice_free_list);
OWN(0x40fb30, int soft_voice_free_count);

void soft_voice_pool_destroy(void)
{
    SoundVoice *v = sound_voice_list;
    SoundVoice *next;

    if (v != 0) {
        do {
            next = v->next;
            soft_voice_release(v);
            v = next;
        } while (v != 0);
    }
    sound_free(sound_voices);
    sound_voices = 0;
    soft_voice_free_count = 0;
    soft_voice_free_list = 0;
}
