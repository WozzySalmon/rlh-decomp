/* sound_reap_finished_voices 0x15e680: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 111 words,
 * original 110; after the release call shared by the two arms, ours has a nop where the original loads the next
 * voice in the delay slot).
 * 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19.
 * What it does (verified: disassembly): when sound is on, first walks the streams (56 bytes each): asks the IOP
 * about each one's channel (the stream record is the status record's first 0x20 bytes; channel advances by 2 for a
 * stereo stream, else 1), and a stream that is claimed (flags & 5 == 5) and no longer busy has the stream-source
 * callback called with 0 (when set) and its bit 0 cleared. Then it walks the in-use soft voices: one in state 4 or 7
 * whose stream-backed bit (bits 59 of the 64-bit pair bits_80/bits_84, = bits_84 bit 27) is set and whose stream is
 * not busy, or that is not stream-backed and whose SPU voice is free (sound_voice_get_state == 0), is released (the
 * stream's bit 0 cleared first). Last it sets sound_sync_pending to 1.
 * The stream pointer is read through a volatile cast: the original re-reads it inside every iteration (loop.c would
 * otherwise hoist that load out of the loop). The voice loop advances v on each path instead of in a for step (the
 * original has the next voice's load in every exit's delay slot). Writing the release call in both arms, rather than
 * one shared call with a separate release pointer, keeps the stream record in a1 and the voice in a0 without a pin. */
#include "sound.h"

OWN(0x40fb08, void *sound_stream_source);
OWN(0x40fb3c, int sound_sync_pending);

void sound_reap_finished_voices(void)
{
    SoundVoice *v;
    unsigned int i;
    int channel = 0;

    if (!(sound_system.flags & 1))
        return;
    if (sound_system.stream_count != 0) {
        i = 0;
        do {
            sound_voice_query_status(channel, (SoundVoiceStatus *)(*(SoundStream * volatile *)&sound_streams + i));
            if ((sound_streams[i].flags >> 1) & 1)
                channel += 2;
            else
                channel += 1;
            if ((sound_streams[i].flags & 5) == 5 && ((SoundChannelStatus *)&sound_streams[i])->busy == 0) {
                if (sound_stream_source)
                    ((void (*)(int))sound_stream_source)(0);
                *(int *)&sound_streams[i].flags &= -2;
            }
            i++;
        } while (i < sound_system.stream_count);
    }
    v = sound_voice_list;
    while (v != 0) {
        if (v->state == 4 || v->state == 7) {
            if ((int)(*(unsigned long long *)&v->bits_80 >> 59) & 1) {
                SoundStream *st = &sound_streams[v->stream];

                if (((SoundChannelStatus *)st)->busy != 0) {
                    v = v->next;
                    continue;
                }
                *(int *)&st->flags &= -2;
                soft_voice_release(v);
                v = v->next;
            } else {
                if (sound_voice_get_state(v->voice) != 0) {
                    v = v->next;
                    continue;
                }
                soft_voice_release(v);
                v = v->next;
            }
        } else {
            v = v->next;
        }
    }
    sound_sync_pending = 1;
}
