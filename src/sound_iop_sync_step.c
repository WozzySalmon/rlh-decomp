/* sound_iop_sync_step 0x15e628: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since
 * sound_sync_pending is a volatile variable, as sound_wait_for_sync_flag needs it to be).
 * Clears the sync-pending word; sends the stream ack when the frame serial has changed since the last send;
 * flushes the command buffer to the IOP; stores the IOP error state in the system, and the serial sent. */
#include "sound.h"

OWN(0x40faf8, unsigned int sound_frame_serial_sent);
OWN(0x40fb3c, volatile int sound_sync_pending);

void sound_iop_sync_step(void)
{
    sound_sync_pending = 0;
    if (sound_frame_serial != sound_frame_serial_sent)
        sndcmd_stream_ack(sndcmd_ack_channel, 0);
    sound_rpc_flush_commands(1);
    sound_system.iop_status = sound_check_iop_error_state();
    sound_frame_serial_sent = sound_frame_serial;
}
