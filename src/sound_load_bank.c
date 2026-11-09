/* sound_load_bank 0x15f6e8: UNCHECKED (match_check.py: NO MATCH, 49 words differ, ours 265 words, original 265; every instruction is the original's but for register allocation: the original keeps the bank in s2, its registration-loop index in s1 and &sound_system in s0, ours keeps the bank in s1, the index in s0 and the block's address in s2 (and in a temp after the loop), so every use of those three differs; the frame, the calls and the schedule are the same)
 * Loads a sound bank file into `bank` (verified: disassembly; names inferred). Mutes the master, opens `name`,
 * reads the 32-byte header (word 0 must be "SFX0", word 1 the version 1.8, else a message is formed and
 * sent to sound_status_error_callback; both failures return 0), reads the sample table (count << 5 bytes,
 * 0x20 per sample, at bank + 0x20; an old table is freed), waiting for each read with sceIoctl. Then
 * registers the file with the IOP for every stream, passes each sample's SPU address (offset + the stream
 * buffers' bytes + 0x5010) to the IOP in batches of 200 samples with a vblank between, sets the bank's SPU
 * address and file window, starts a stream channel and waits for it to finish, closes the file, restores the
 * master volume and returns 1. */
#include "sound.h"
#include "file.h"
#include "screen.h"
#include "system.h"

/* The system block as the configuration's layout (SoundSetup), for the fields sound_system does not name. */
#define SYS(field) (((SoundSetup *)&sound_system)->field)

int sound_load_bank(const char *name, SfxBank *bank)
{
    SoundFileInfo info;
    SoundVoiceStatus status;
    char message[256];
    int result;
    int fd;
    unsigned int version;
    unsigned int streams_bytes;
    unsigned int i;
    int t;
    short left;
    short right;

    sndcmd_set_master(0, 0);
    sound_rpc_flush_commands(0);
    wait_vblank();
    fd = sceOpen(name, 1);
    if (fd < 0)
        return 0;
    sceRead(fd, bank, 32);
    do
        sceIoctl(fd, 1, &result);
    while (result != 0);
    if (((unsigned int *)bank)[0] != 0x30584653) {
        sceClose(fd);
        return 0;
    }
    version = ((unsigned int *)bank)[1];
    if (version != 0x10008) {
        sprintf(message, "%s version %d.%d is outdated!\nCurrent version is %d.%d", name, version >> 16, version & 0xffff, 1, 8);
        sound_status_error_callback(message);
        sceClose(fd);
        return 0;
    }
    if (bank->samples != 0)
        sound_free(bank->samples);
    bank->samples = sound_malloc(bank->count << 5);
    sceRead(fd, bank->samples, bank->count << 5);
    do
        sceIoctl(fd, 1, &result);
    while (result != 0);
    sndcmd_free_sound_table();
    sndcmd_alloc_sound_table(bank->count);
    sndcmd_free_file_table();
    sndcmd_alloc_file_table(SYS(stream_count));
    info.word[3] = 1;
    for (i = 0; i < SYS(stream_count); i++)
        sndcmd_register_file_by_path(i, name, 0);
    sound_get_last_file_info(&info);
    sound_rpc_flush_commands(0);
    wait_vblank();
    streams_bytes = SYS(group_a_count) * SYS(group_a_buffer) + SYS(group_b_count) * SYS(group_b_buffer);
    for (i = 0; i < bank->count; i++) {
        if (!((bank->samples[i].position >> 24) & 1))
            sndcmd_register_sound_spu_address(bank->samples[i].id, (bank->samples[i].position & 0xffffff) + streams_bytes + 0x5010);
        if (i % 200 == 0) {
            sound_rpc_flush_commands(0);
            wait_vblank();
        }
    }
    sound_rpc_flush_commands(0);
    wait_vblank();
    sndcmd_set_bank_spu_address(streams_bytes + 0x5010);
    sndcmd_set_file_window(0, ((unsigned int *)bank)[4], ((unsigned int *)bank)[2]);
    sound_stream_channel_start(0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0);
    sound_rpc_flush_commands(0);
    wait_vblank();
    sound_voice_query_status(0, &status);
    while (status.busy) {
        sound_rpc_flush_commands(0);
        wait_vblank();
        sndcmd_stream_ack(sndcmd_ack_channel, 0);
        sound_voice_query_status(0, &status);
    }
    sound_rpc_flush_commands(0);
    wait_vblank();
    sceClose(fd);
    t = (int)(sound_system.master_volume * 16383.0f);
    if ((short)t >= 0)
        left = ((short)t < 16384) ? t : 16383;
    else
        left = 0;
    t = (int)(sound_system.master_volume * 16383.0f);
    if ((short)t >= 0)
        right = ((short)t < 16384) ? t : 16383;
    else
        right = 0;
    sndcmd_set_master(left, right);
    return 1;
}
