/* sound_check_iop_error_state 0x15c038: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * four IOP flags it owns are this file's gp-relative data (OWN), the stall block reads the globals where the
 * original does (no local held across the calls, so only the print arm reloads stream_stall), and the printed
 * texts are the original's).
 * Reacts to the IOP's CD error and stall flags (prints, acks, retries); returns -1 on a CD error, -2 while
 * stalled, else 0. */
#include "sound.h"
#include "system.h"

/* this file's own gp-relative data (sound.h names them) */
OWN(0x40fab0, unsigned char iop_cd_error);
OWN(0x40fab1, unsigned char iop_stream_stall);
OWN(0x40faec, int iop_stall_seen);
OWN(0x40faf0, int iop_cd_error_seen);

int sound_check_iop_error_state(void)
{
    if (iop_cd_error == 1) {
        if (iop_cd_error_seen == 0)
            printf("\nMultiStream CD Error detected. All audio streams are now paused\n");
        iop_cd_error_seen = iop_cd_error;
        sndcmd_check_disc_ready();
        sndcmd_stream_ack(-1, 0);
        while (sound_rpc_flush_commands(0) < 0)
            ;
        if (iop_cd_valid == 0) {
            printf("CD is valid. IOP will now request last stream again..\n");
            sndcmd_cd_error_retry();
            sound_rpc_flush_commands(0);
        }
    } else {
        iop_cd_error_seen = 0;
    }
    if (iop_stall_seen == 1 && iop_stream_stall == 0) {
        printf("Data requested during CD error is loaded\n");
        printf("MultiStream fully functional again\n");
    }
    iop_stall_seen = iop_stream_stall;
    if (iop_cd_error == 1)
        return -1;
    return iop_stream_stall == 1 ? -2 : 0;
}
