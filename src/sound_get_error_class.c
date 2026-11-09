/* sound_get_error_class 0x15f620: UNCHECKED (match_check.py: NO MATCH, 19 words differ, ours 16 words, original 19; the original branches on -1, on >= 0 and on -2 and keeps a branch to the next instruction when the status is positive, GCC here makes movz of the -2 test).
 * Classifies the IOP's last status (verified: disassembly): 2 when sound_check_iop_error_state last saw -1
 * (CD error) or -2 (stalled), else 1. */
#include "sound.h"

int sound_get_error_class(void)
{
    int status = sound_iop_status;

    if (status == -1)
        return 2;
    if (status < 0) {
        if (status == -2)
            return 2;
        return 1;
    }
    if (status != 0)
        return 1;
    return 1;
}
