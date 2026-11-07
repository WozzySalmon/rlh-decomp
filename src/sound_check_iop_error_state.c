/* sound_check_iop_error_state 0x15c038: reacts to the IOP's CD error and stall flags (prints, acks, retries); returns -1 on a CD error, -2 while stalled, else 0. */
#include "sound.h"
#include "system.h"

int sound_check_iop_error_state(void)
{
    if (iop_cd_error == 1) {
        if (iop_cd_error_seen == 0)
            printf("MultiStream CD Error detected. Aborting...\n");
        iop_cd_error_seen = iop_cd_error;
        sndcmd_check_disc_ready();
        sndcmd_stream_ack(-1, 0);
        while (sound_rpc_flush_commands(0) < 0)
            ;
        if (iop_cd_valid == 0) {
            printf("CD is valid. IOP will now request data...\n");
            sndcmd_cd_error_retry();
            sound_rpc_flush_commands(0);
        }
    } else {
        iop_cd_error_seen = 0;
    }
    {
        unsigned int stall = iop_stream_stall;

        if (iop_stall_seen == 1 && stall == 0) {
            printf("Data requested during CD error is now arriving\n");
            printf("MultiStream fully functional again\n");
            stall = iop_stream_stall;
        }
        iop_stall_seen = stall;
    }
    if (iop_cd_error == 1)
        return -1;
    return iop_stream_stall == 1 ? -2 : 0;
}
