/* sound_init 0x15ead0: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 234 words, original 234; scheduling and register choice only: the first loop's multiply operand registers, where the -2 and -3 mask constants of the second and third loop are loaded, and the order of two loads in the second loop)
 * Starts the sound system (verified: disassembly; names of the configuration fields inferred). With a null
 * configuration it only calls sound_reset. Else -5 if already initialised; clears the system block and copies
 * the configuration's fields into it (the doppler scale becomes 1.0 if it was 0 or less; the stream count is the
 * sum of the three groups); starts the IOP side (sound_rpc_init, -2 if it fails), resets the SPU, sets the media
 * mode when the configuration has one and starts the streamer. Allocates the stream table and sets up the
 * three groups of streams (group A: two channels each, group B: one channel each, group C: one
 * channel, the same one for every stream of the group: the original does not advance it), sets the stream
 * limit, queries the IOP's memory and voice status, sets flag bit 0 and clears the sound bank record. Ends
 * with sound_reset and returns 0. */
#include "sound.h"
#include "system.h"

OWN(0x411454, SoundStream *sound_streams);   /* this file stores it gp-relative, but reads it absolute (sound_streams_abs): two names for one word, like cutscene_draw_subtitle */

/* The system block as the configuration's layout (SoundSetup), for the fields sound_system does not name. */
#define SYS(field) (((SoundSetup *)&sound_system)->field)

int sound_init(SoundSetup *config)
{
    SoundSetup *s;
    SoundVoiceStatus status;
    unsigned int i;
    unsigned int stream;
    unsigned int channel;
    unsigned int address;
    int not_claimed;
    int not_kind;
    int not_claimed_c;
    int not_kind_c;

    if (config != 0) {
        if (!(sound_system.flags & 1)) {
            s = (SoundSetup *)&sound_system;
            memset(s, 0, 112);
            s->output_mode = config->output_mode;
            s->half_50 = config->half_50;
            s->media_mode = config->media_mode;
            s->half_52 = config->half_52;
            s->voice_count = config->voice_count;
            s->volume_limit = config->volume_limit;
            s->default_range = config->default_range;
            s->doppler_scale = config->doppler_scale;
            s->group_a_count = config->group_a_count;
            s->group_b_count = config->group_b_count;
            s->group_a_buffer = config->group_a_buffer;
            s->group_b_buffer = config->group_b_buffer;
            s->group_c_buffer = config->group_c_buffer;
            s->group_c_count = config->group_c_count;
            s->stream_count = config->group_a_count + config->group_b_count + config->group_c_count;
            s->tick = config->tick;
            if (s->doppler_scale <= 0.0f)
                s->doppler_scale = 1.0f;
            if (sound_rpc_init() < 0)
                return -2;
            sndcmd_spu_reset();
            if (SYS(media_mode) != 0)
                sndcmd_set_media_mode(SYS(media_mode));
            sndcmd_streamer_init(0, SYS(stream_count), 0);
            stream = 0;
            channel = 0;
            sound_rpc_flush_commands(0);
            address = 0x5010;
            sound_streams = sound_malloc(56 * SYS(stream_count));
            for (i = 0; i < SYS(group_a_count); i++) {
                SoundStream *st = &sound_streams_abs[stream];

                st->flags = (int)(st->flags | 2) & -2;
                st->buffer_base = address;
                st->channel = channel;
                st->channel2 = channel + 1;
                sndcmd_stream_channel_buffers(channel, address, SYS(group_a_buffer));
                channel += 2;
                stream++;
                address += SYS(group_a_buffer);
            }
            for (i = 0, not_claimed = -2, not_kind = -3; i < SYS(group_b_count); i++) {
                SoundStream *st;

                sndcmd_stream_channel_buffers(channel, address, SYS(group_b_buffer));
                st = &sound_streams_abs[stream++];
                st->channel = channel;
                address += SYS(group_b_buffer);
                st->flags = st->flags & not_claimed & not_kind;
                channel++;
            }
            for (i = 0, not_kind_c = -3, not_claimed_c = -2; i < SYS(group_c_count); i++) {
                sndcmd_stream_channel_buffers(channel, 0, SYS(group_c_buffer));
                sound_streams_abs[stream].channel = channel;
                sound_streams_abs[stream].flags = (sound_streams_abs[stream].flags & not_claimed_c & not_kind_c) | 4;
            }
            sound_set_max_stream_limit(SYS(group_c_count) + SYS(group_a_count) * 2 + SYS(group_b_count));
            sndcmd_query_iop_free_memory();
            sound_rpc_flush_commands(0);
            SYS(stream_memory_left) = 0x1fafef - (SYS(group_a_count) * SYS(group_a_buffer) + SYS(group_b_count) * SYS(group_b_buffer));
            sound_voice_query_status(0, &status);
            SYS(iop_status_word) = status.first_word;
            sound_system.flags |= 1;
            memset(&sfx_bank, 0, 36);
        } else {
            return -5;
        }
    }
    sound_reset();
    return 0;
}
