/* sound_voice_start 0x15ccb0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the nested-if
 * guards keep the sibling calls and the mode bit is the 64-bit read at +0x80).
 * Starts a voice's sample streaming from the disc: sets the file window to the
 * sample's data, starts the stream channel on the SPU voice, and for a two-channel stream sample (position bit 25)
 * also the second channel on the second voice; then requests the start of each channel.
 * Matching is shape only: the two guards are nested ifs, not `if (...) return;`, because this compiler gives up the
 * sibling calls at the end of both arms (the original's `j sndcmd_stream_request_start`) when the guards return
 * early; and the mode bit is read as the 64-bit pair at +0x80, `>> 58`, which gives the original's `ld`/`dsrl32`
 * where `bits_84 >> 26` gives `lw`/`srl`. */
#include "sound.h"

void sound_voice_start(SoundVoice *v)
{
    SfxSample *sample;
    SoundStream *st;
    unsigned int mode;

    if (v != 0) {
        sample = sfx_sample_by_id((short)v->bits_84);
        if (sample != 0) {
            mode = (int)((*(unsigned long long *)&v->bits_80 >> 58) & 1) ^ 1;
            if ((sample->position >> 25) & 1) {
                st = &sound_streams[v->stream];
                sndcmd_set_file_window(v->stream, sfx_bank.data_base + (sample->position << 11), sample->length);
                sound_stream_channel_start(v->stream, st->channel, v->voice, -1, 0, 0, 0, v->pitch, mode, 0, 0, 0);
                sndcmd_cmd43_send(st->channel, 0, sound_system.stream_buffer_size >> 2);
                sndcmd_cmd44_send(st->channel2, st->channel, v->voice2, 1, 0, 0,
                                  st->buffer_base + (sound_system.stream_buffer_size >> 1));
                sndcmd_stream_request_start(st->channel);
                sndcmd_stream_request_start(st->channel2);
            } else {
                sndcmd_set_file_window(v->stream, sfx_bank.data_base + (sample->position << 11), sample->length);
                sound_stream_channel_start(v->stream, sound_streams[v->stream].channel, v->voice, v->voice2,
                                           0, 0, 0, v->pitch, mode, 0, 0, 0);
                sndcmd_stream_request_start(sound_streams[v->stream].channel);
            }
        }
    }
}
