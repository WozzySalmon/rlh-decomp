/* sound_iop_sync_step 0x15e628: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the file
 * declares its own gp-relative sound_frame_serial_sent and sound_sync_pending (OWN) and the sync-pending store is
 * a volatile store, which stays above the branch so the channel load fills the delay slot).
 * Clears the sync-pending word; sends the stream ack when the frame serial has changed since the last send;
 * flushes the command buffer to the IOP; stores the IOP error state in the system, and the serial sent. */
#include "sound.h"

OWN(0x40faf8, unsigned int sound_frame_serial_sent);
OWN(0x40fb3c, int sound_sync_pending);

void sound_iop_sync_step(void)
{
    /* volatile store: keeps it above the branch, so the channel load fills the delay slot as in the original */
    *(volatile int *)&sound_sync_pending = 0;
    if (sound_frame_serial != sound_frame_serial_sent)
        sndcmd_stream_ack(sndcmd_ack_channel, 0);
    sound_rpc_flush_commands(1);
    sound_system.iop_status = sound_check_iop_error_state();
    sound_frame_serial_sent = sound_frame_serial;
}
