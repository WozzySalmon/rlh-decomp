/* sound_iop_report_handler 0x15b038: UNCHECKED (match_check.py: NO MATCH, 64 words differ, ours 365 words,
 * original 365; the report count and the record pointer take s2 and t7 where the original has s0 and s2, so the
 * prologue saves one register more and the rest shifts by a word; 2026-11-20: was a forced match, its two register
 * pins and three empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: r1308's version
 * (pointer-type store, register pins) plus the voice-stream block declaring the channel-byte pointer before the
 * base, which puts the base's high half in a0 as the original has it.
 * Handles one report from the IOP sound driver (verified: the words; every name and role open). The buffer (sound_rpc_receive) is read as words, each at its byte offset:
 * [0] the number of channel reports n; then 5 words per report; then, at k = 5n, a serial in word k + 1. The serial is stored in
 * sound_frame_serial; if it is the one last seen the function returns at once. Otherwise: channel states of 1 go to 0 and voice->stream
 * links other than 153 are reset to 255; each report (word 1: bits 0-1 an event, 2-3, channel in bits 4-9, a voice in bits 10-15, a halfword
 * in 16-31; words 2-5 stored in the per-channel tables) sets the channel's state (4 if it was 3, else 1), and links the channel to its voice
 * (or marks it 80 when the report's byte is nonzero). Then channel states 4 go to 3 and 3 to 0; the ack words, the bank SPU address and
 * a status word come from words k + 2 to k + 5; three words k + 6 to k + 8 hold the 48 voices' 2-bit states (a nonzero value is stored, a zero
 * turns state 3 into 4 and clears anything else); then 36 words are copied in four runs of nine into the report arrays, and the status block follows
 * (CD error, stall and valid bits from the bit field of its word 10). Ends by tail-calling sound_reap_finished_voices. */
#include "sound.h"

#define r(i) (*(int *)(sound_rpc_receive + ((i) << 2)))   /* the report buffer as words */

OWN(0x40fae4, int sound_report_serial_seen);
OWN(0x40fa94, int sndcmd_status_b7);
OWN(0x40fa98, int sndcmd_status_b9);
OWN(0x40fa9c, int sndcmd_ack_channel);
OWN(0x40fa84, int sndcmd_ack_pending);
OWN(0x40fa88, unsigned int sndcmd_bank_spu_address);
OWN(0x40fa80, int sndcmd_status_a);
OWN(0x40faa8, int sndcmd_status_b);
OWN(0x40faac, int sndcmd_status_c);
OWN(0x40fac4, int sndcmd_status_word);
OWN(0x40fabc, int sound_last_file_source);
OWN(0x40fac0, int sound_last_file_id);
OWN(0x40fab8, int sound_last_file_size);
OWN(0x40fab4, int sound_last_file_sector);
OWN(0x40fa90, unsigned int sndcmd_stream_spu_address);
OWN(0x40fa8c, int sndcmd_status_n);
OWN(0x40fac8, int sndcmd_status_o);
OWN(0x40fab0, unsigned char iop_cd_error);
OWN(0x40fab1, unsigned char iop_stream_stall);
OWN(0x40fab2, unsigned char iop_cd_valid);

void sound_iop_report_handler(void)
{
    int count;
    int i;
    int n;
    int k;
    int m;
    int w;
    int serial;
    int channel;
    int bits;
    int high;
    int slot;

    count = r(0);
    k = count * 5;
    serial = r(k + 1);
    sound_frame_serial = serial;
    *(void **)&sndcmd_status_b7 = 0;
    if (serial == sound_report_serial_seen)
        return;
    sound_report_serial_seen = serial;
    for (i = 0; i < 48; i++) {
        if (((signed char *)sndcmd_channel_state)[i] == 1)
            sndcmd_channel_state[i] = 0;
        if (sndcmd_voice_stream[i] != 153)
            sndcmd_voice_stream[i] = 255;
    }
    k = 0;
    for (i = 0; i < count; i++) {
        w = r(k + 1);
        channel = (w >> 4) & 0x3f;
        if (((signed char *)sndcmd_channel_state)[channel] == 3)
            sndcmd_channel_state[channel] = 4;
        else
            sndcmd_channel_state[channel] = 1;
        sndcmd_channel_b3[channel] = (w >> 2) & 3;
        { int shifted;
          shifted = w >> 10;
          slot = shifted & 0x3f; }
        if (w & 3) {
            sndcmd_status_b7 = w & 3;
            sndcmd_status_b9 = channel;
        }
        high = w >> 16;
        sndcmd_channel_h0[channel] = high;
        sndcmd_channel_w2[channel] = r(k + 2);
        sndcmd_channel_w1[channel] = r(k + 3) & 0xffff;
        sndcmd_channel_flags[channel] = (unsigned int)r(k + 3) >> 31;
        sndcmd_channel_b0[channel] = r(k + 4);
        if ((signed char)r(k + 4) == 0) {
            { unsigned char *bp = sndcmd_channel_b2 + channel;
              unsigned int base = (unsigned int)(unsigned long)sndcmd_voice_stream;
              unsigned char *vp = (unsigned char *)(base + slot);
              *vp = channel;
              *bp = slot; }
        } else {
            sndcmd_channel_b2[channel] = 80;
        }
        sndcmd_channel_w0[channel] = r(k + 5);
        k += 5;
    }
    for (i = 0; i < 48; i++) {
        if (((signed char *)sndcmd_channel_state)[i] == 4)
            sndcmd_channel_state[i] = 3;
        else if (((signed char *)sndcmd_channel_state)[i] == 3)
            sndcmd_channel_state[i] = 0;
    }
    sndcmd_ack_channel = r(k + 2);
    sndcmd_ack_pending = r(k + 3);
    sndcmd_bank_spu_address = r(k + 4);
    sndcmd_status_a = r(k + 5);
    for (i = 0; i < 3; i++) {
        for (n = 0; n < 16; n++) {
            bits = r(k + 6 + i);
            bits >>= 30 - n * 2;
            bits &= 3;
            if (bits == 0 && sndcmd_voice_state[i * 16 + n] == 3)
                sndcmd_voice_state[i * 16 + n] = 4;
            else
                sndcmd_voice_state[i * 16 + n] = bits;
        }
    }
    sndcmd_status_b = r(k + 9);
    sndcmd_status_d = r(k + 10);
    sndcmd_status_c = r(k + 11);
    m = k + 12;
    for (i = 0; i < 9; i++) {
        sndcmd_report_array_a[i] = r(m + i);
        sndcmd_report_array_b[i] = r(m + 9 + i);
        sndcmd_report_array_c[i] = r(m + 18 + i);
        sndcmd_report_array_d[i] = r(m + 27 + i);
    }
    m += 36;
    sndcmd_status_e = r(m);
    sndcmd_status_f = r(m + 1);
    sndcmd_status_word = r(m + 2);
    sound_last_file_id = (unsigned int)r(m + 3) >> 8;
    sound_last_file_source = r(m + 3) & 0xff;
    sound_last_file_size = r(m + 4);
    sound_last_file_sector = r(m + 5);
    sndcmd_status_k = r(m + 6);
    sndcmd_status_l = r(m + 7);
    sndcmd_stream_spu_address = r(m + 8);
    sndcmd_status_n = r(m + 9);
    iop_cd_error = r(m + 10) & 1;
    iop_stream_stall = ((unsigned int)r(m + 10) >> 1) & 1;
    iop_cd_valid = ((unsigned int)r(m + 10) >> 2) & 1;
    sndcmd_status_o = r(m + 11);
    sound_reap_finished_voices();
}
