/* crt_run_global_dtors 0x1eb5f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Calls the global destructors from the list at global_dtor_cursor, in order,
 * until a null entry; the cursor moves past each before it is called (verified). */
#include "level_data.h"

void crt_run_global_dtors(void)
{
    while (*global_dtor_cursor)
        (*(++global_dtor_cursor - 1))();
}
