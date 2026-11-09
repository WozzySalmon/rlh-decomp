/* sound_stream_wait 0x160e20: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Waits until the stream's channel has stopped playing (verified: disassembly): flushes the sound commands, waits
 * for a vertical blank, then polls sound_voice_query_status for the stream's channel, and while the status
 * says busy waits a vblank and runs sound_iop_sync_step and sound_wait_for_sync_flag. Returns 0. */
#include "sound.h"
#include "screen.h"

int sound_stream_wait(int stream)
{
    sound_rpc_flush_commands(0);
    wait_vblank();
    sound_voice_query_status(sound_streams[stream].channel, &sound_voice_status);
    while (sound_voice_status.busy) {
        wait_vblank();
        sound_iop_sync_step();
        sound_wait_for_sync_flag();
        sound_voice_query_status(sound_streams[stream].channel, &sound_voice_status);
    }
    return 0;
}
