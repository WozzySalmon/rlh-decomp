/* sound_voice_query_status 0x15bde8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fills a 0x20-byte status record (SoundChannelStatus, sound.h): the IOP's global status bytes first, then, for
 * a stream channel below the limit, that channel's entries of the per-channel tables; for a channel at or over
 * the limit it prints five lines and returns -1 (verified: disassembly). 0 for a null record, else 0. The
 * gp-relative words are this file's own (OWN), read as bytes where the original lbu's them (verified). */
#include "sound.h"
#include "system.h"

OWN(0x40fac4, int sndcmd_status_word);
OWN(0x40fa98, int sndcmd_status_b9);
OWN(0x40fa94, int sndcmd_status_b7);
OWN(0x40fa84, int sndcmd_ack_pending);
OWN(0x40fab0, unsigned char iop_cd_error);
OWN(0x40fab2, unsigned char iop_cd_valid);
OWN(0x40fab1, unsigned char iop_stream_stall);
OWN(0x40facc, int sndcmd_stream_limit);

int sound_voice_query_status(int channel, SoundVoiceStatus *out)
{
    SoundChannelStatus *r = (SoundChannelStatus *)out;
    int state;

    if (r == 0)
        return 0;
    r->word_00 = sndcmd_status_word;
    r->byte_09 = *(unsigned char *)&sndcmd_status_b9;
    r->byte_07 = *(unsigned char *)&sndcmd_status_b7;
    r->ack_pending = *(unsigned char *)&sndcmd_ack_pending;
    r->cd_error = iop_cd_error;
    r->cd_valid = iop_cd_valid;
    r->stream_stall = iop_stream_stall;
    if (!((unsigned int)channel < (unsigned int)sndcmd_stream_limit)) {
        printf(">>>>>ERROR: SOUND_GetStreamInfo\n");
        printf("Stream (%d) out of range\n", channel);
        printf("Call SOUND_SetMaxStreamLimit to allow more\n");
        printf("Only NON-STREAM related info is valid\n");
        printf("(such as CD status etc..)\n");
        return -1;
    }
    state = (signed char)sndcmd_channel_state[channel];
    if (state == 0 || state == 3)
        r->busy = 0;
    else
        r->busy = 1;
    r->word_0c = sndcmd_channel_w0[channel];
    r->byte_10 = sndcmd_channel_b0[channel];
    r->flags = sndcmd_channel_flags[channel];
    r->byte_13 = sndcmd_channel_b2[channel];
    r->word_18 = sndcmd_channel_w1[channel];
    r->word_1c = sndcmd_channel_w2[channel];
    r->byte_14 = sndcmd_channel_b3[channel];
    r->half_16 = sndcmd_channel_h0[channel];
    return 0;
}
