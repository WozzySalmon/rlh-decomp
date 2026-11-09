/* sound_get_error_class 0x15f620: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 15 words, original 19; the original's two error tests branch to one shared `return 2` block at its end (plain beq, nop delay slot, jr ra with the 2 in its delay slot) and its status >= 0 block keeps a branch to the return-1 tail; ours uses beql with the 2 in the delay slot, an inverted bltz for the >= 0 test and one fewer return block).
 * Classifies the IOP's last status (verified: disassembly): 2 when sound_check_iop_error_state last saw -1
 * (CD error) or -2 (stalled), else 1. The status is read as sound_system.iop_status (verified: the original loads
 * it with a built address, +0x6c off the system block, not through sound_iop_status's own symbol).
 * The while keeps the original's branch on the status in the >= 0 block; an if is folded to a plain return 1. */
#include "sound.h"

int sound_get_error_class(void)
{
    int status = sound_system.iop_status;

    if (status == -1)
        goto two;
    if (status >= 0) {
        while (status != 0)
            return 1;
        return 1;
    }
    if (status == -2)
        goto two;
    return 1;
two:
    return 2;
}
