/* sound_get_error_class 0x15f620: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since a switch
 * with case 0 first, then -1 and -2 as separate labels gives GCC's compare tree (-1, >= 0, 0, -2) with the
 * original's blocks).
 * Classifies the IOP's last status (verified: disassembly): 2 when sound_check_iop_error_state last saw -1
 * (CD error) or -2 (stalled), else 1. The status is read as sound_system.iop_status (verified: the original loads
 * it with a built address, +0x6c off the system block, not through sound_iop_status's own symbol).
 * The switch lists case 0 first, then -1 and -2 (each its own label): GCC's compare tree then tests -1, then
 * >= 0 and 0, then -2, as the original does. */
#include "sound.h"

int sound_get_error_class(void)
{
    switch (sound_system.iop_status) {
    case 0:
        return 1;
    case -1:
        return 2;
    case -2:
        return 2;
    }
    return 1;
}
