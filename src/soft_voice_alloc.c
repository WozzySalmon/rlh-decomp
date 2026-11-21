/* soft_voice_alloc 0x15c798: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the null prev
 * link is stored through an int view, which keeps it ahead of the voice count's load: stored as a pointer, the load
 * came first, 3 words off).
 * The counts and free
 * list are this file's own gp-relative data (OWN), and the sound_system copies are in address order.
 * Takes a soft voice off the free list, initialises it, links it at the head of the in-use list and updates the counts; returns it or 0.
 * The three counts and the free list are this file's own gp-relative data (verified: disassembly). The count's
 * load still comes before the store of v->prev, where the original has it after; that is what is left. */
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
        sound_voice_list = v;
        /* nudge: an int view of the link keeps this store ahead of the count's load below, as the original orders
         * them (stored as a pointer, GCC's alias rules let it load the count first; same value, same memory). */
        *(int *)&v->prev = 0;
        soft_voice_active_count++;
    }
    sound_system.soft_voices_active = soft_voice_active_count;
    sound_system.soft_voices_free = soft_voice_free_count;
    return v;
}
