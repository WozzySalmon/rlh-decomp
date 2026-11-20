/* soft_voice_alloc 0x15c798: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 41 words, original 41; the
 * voice count's load is scheduled before two stores (the link's zero and the voice pointer to its global) where
 * the original makes it after them; 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the
 * counts and free list are this file's own gp-relative data (OWN), the free list store before the count store, the
 * sound_system copies in address order, and an empty asm barrier before the last increment.
 * Takes a soft voice off the free list, initialises it, links it at the head of the in-use list and updates the counts; returns it or 0.
 * The three counts and the free list are this file's own gp-relative data (verified: disassembly). The empty asm
 * before the last increment is a compiler barrier: without it the scheduler hoists its load above the
 * store of v->prev, and the two stores to the sound_system copies come out in the other order (verified). */
#include "sound.h"

OWN(0x40fb2c, SoundVoice *soft_voice_free_list);        /* gp-relative here (verified: disassembly) */
OWN(0x40fb30, int soft_voice_free_count);
OWN(0x40fb34, int soft_voice_active_count);

SoundVoice *soft_voice_alloc(void)
{
    SoundVoice *v = 0;

    if (soft_voice_free_list != 0) {
        v = soft_voice_free_list;
        soft_voice_free_list = v->next;
        soft_voice_free_count--;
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
        sound_voice_list = v;
        soft_voice_active_count++;
    }
    sound_system.soft_voices_active = soft_voice_active_count;
    sound_system.soft_voices_free = soft_voice_free_count;
    return v;
}
