/* voice_over_play 0x155b70: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since its flags are
 * written as bitfield stores into a 64-bit unit at +0x10, each branch has its own call so GCC's cross-jumping
 * merges only the tail, and sound_serial++ is passed straight in).
 * Starts voice-over `id` (sound 6000 + id, group
 * 0x1f), stopping the one playing. With a position it plays there; with an
 * actor (and no position) it plays on the actor, owned by the actor's
 * serial and with flags bits 0, 1 and 11 set; else it is a plain sound with
 * a fresh serial. Returns the handle and ducks group 0x1f. */
#include "actor.h"
#include "sound.h"
#include "system.h"

OWN(0x40f9bc, int voice_over_handle);

#define VOICE_GROUP 0x1f

/* The original writes SoundDescriptor's flags as bitfield stores into the
 * 64-bit unit at +0x10 (pitch_index, pitch_random, flags), which is why
 * each one is an 8-byte load, the and/or sequence and an 8-byte store
 * (verified from voice_over_play's words). */
typedef struct SoundFlagsWord {
    unsigned long long pitch_index : 16;    /* as SoundDescriptor.pitch_index */
    unsigned long long pitch_random : 16;   /* as SoundDescriptor.pitch_random */
    unsigned long long flag_0 : 1;          /* flags bit 0 */
    unsigned long long flag_1 : 1;          /* flags bit 1 */
    unsigned long long flags_2_10 : 9;      /* flags bits 2..10 */
    unsigned long long flags_11_12 : 2;     /* flags bits 11..12 */
    unsigned long long flags_13 : 19;       /* flags bits 13..31 and the word after */
} SoundFlagsWord;

int voice_over_play(int id, RwV3d *position, Actor *actor)
{
    SoundDescriptor d;
    SoundFlagsWord *f;

    if (voice_over_handle != 0)
        voice_over_stop(voice_over_handle);
    memset(&d, 0, sizeof(d));
    d.sound = id + 6000;
    d.group = VOICE_GROUP;
    f = (SoundFlagsWord *)&d.pitch_index;
    if (position != 0) {
        f->flag_1 = 1;
        f->flags_11_12 = 1;
        voice_over_handle = sound_play_descriptor(&d, 0, position, sound_serial++);
    } else if (actor != 0) {
        f->flag_1 = 1;
        f->flag_0 = 1;
        f->flags_11_12 = 1;
        voice_over_handle = sound_play_descriptor(&d, (int)actor, 0, actor->serial);
    } else {
        voice_over_handle = sound_play_descriptor(&d, 0, 0, sound_serial++);
    }
    if (voice_over_handle != 0)
        sound_duck_apply(d.group);
    return voice_over_handle;
}
