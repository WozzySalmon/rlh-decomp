/* crt_exit_run_dtors 0x1eb718: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * game_exit takes the code (system.h), so the call is the original's tail call.
 * Runs the global destructors, then libc's _cleanup (flushes every open FILE), then ends the game with the exit code (verified from the words; the name's "exit" role inferred). */
#include "system.h"
#include "level_data.h"

void crt_exit_run_dtors(int code)
{
    crt_run_global_dtors();
    _cleanup();
    game_exit(code);
}
