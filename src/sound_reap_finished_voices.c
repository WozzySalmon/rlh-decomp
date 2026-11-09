/* sound_reap_finished_voices 0x15e680: UNCHECKED (match_check.py: NO MATCH, 47 words differ, ours 112 words, original 110; the instruction sequence is right, what differs is register choice and scheduling: the first loop's argument setup before the sound_voice_query_status call (the original puts the add in the jal's delay slot and reloads the stream base into a0, copying it to a1; ours the reverse), and the second loop, where the original shares one release call between its two paths and holds the stream pointer in a1).
 * What it does (verified: disassembly): when sound is on, first walks the streams (56 bytes each): asks the IOP
 * about each one's channel (the stream record is the status record's first 0x20 bytes; channel advances by 2 for a
 * stereo stream, else 1), and a stream that is claimed (flags & 5 == 5) and no longer busy has the stream-source
 * callback called with 0 (when set) and its bit 0 cleared. Then it walks the in-use soft voices: one in state 4 or 7
 * whose stream-backed bit (bits 59 of the 64-bit pair bits_80/bits_84, = bits_84 bit 27) is set and whose stream is
 * not busy, or that is not stream-backed and whose SPU voice is free (sound_voice_get_state == 0), is released (the
 * stream's bit 0 cleared first). Last it sets sound_sync_pending to 1. */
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
            sound_voice_query_status(channel, (SoundVoiceStatus *)&sound_streams[i]);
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
    for (v = sound_voice_list; v != 0; v = v->next) {
        if (v->state == 4 || v->state == 7) {
            if ((int)(*(unsigned long long *)&v->bits_80 >> 59) & 1) {
                SoundStream *st = &sound_streams[v->stream];

                if (((SoundChannelStatus *)st)->busy == 0) {
                    *(int *)&st->flags &= -2;
                    soft_voice_release(v);
                }
            } else if (sound_voice_get_state(v->voice) == 0) {
                soft_voice_release(v);
            }
        }
    }
    sound_sync_pending = 1;
}
