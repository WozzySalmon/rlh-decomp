/* game_exit 0x1000b8: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * The export's range is 16 bytes;
 * the last 8 (addiu v1,zero,35; syscall) are a libc system-call stub merged after it, not compared.
 * Ends the game: libc_exit_to_kernel(0), whatever code it is given (verified: a0 = 0 in the tail call's delay slot;
 * crt_exit_run_dtors passes the exit code). Round 2 recorded it NOT-C before match_check.py compared merged ranges. */
#include "system.h"

void game_exit(int code)
{
    libc_exit_to_kernel(0);
}
