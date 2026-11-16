/* movie_shutdown_hook_noop 0x163fe8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Does nothing; called when the movie threads shut down (verified: two instructions; role inferred). */
#include "movie_queue.h"

void movie_shutdown_hook_noop(void)
{
}
