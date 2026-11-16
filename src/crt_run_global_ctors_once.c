/* crt_run_global_ctors_once 0x1eb6f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Runs the global constructors the first time it is called (verified). */
#include "level_data.h"

void crt_run_global_ctors_once(void)
{
    if (!global_ctors_ran) {
        global_ctors_ran = 1;
        crt_run_global_ctors();
    }
}
