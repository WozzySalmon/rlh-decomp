/* ceil_log2 0x1610d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Log2 of x rounded up: 1 gives 0, 4 gives 2, 5 gives 3 (verified: the port's note, disassembly). Counts the
 * shifts to bring x down to 1, and adds one if any lower bit was set. x == 0 ends the program: the loop
 * calls the runtime's exit when the shift empties x (verified: disassembly). The movie subtitle font loader calls it. */
#include "cutscene.h"
#include "system.h"

int ceil_log2(unsigned int x)
{
    int bits = 0;
    int inexact = 0;
    int result;

    if (x != 1) {
        do {
            if (x & 1)
                inexact = 1;
            bits++;
            x >>= 1;
            if (x == 0)
                crt_exit_run_dtors(0);
        } while (x != 1);
    }
    result = bits + 1;
    if (inexact ^ 1)
        result = bits;
    return result;
}
