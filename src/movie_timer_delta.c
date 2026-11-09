/* movie_timer_delta 0x162798: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 14 words, original 14; only the register choice and the store's place differ: the original keeps the clock in a0 and *last's old value in v1, ours the reverse, and it stores *last after the subtract where ours stores it before, so the words from +0x14 differ).
 * Reads the movie clock (movie_timer_update) and stores it in *last; an if/else whose two arms end up storing the
 * same value (the original's source, inferred) leaves the dead `sltu now < before` the original computes before the
 * subtract, and returns the change since the value that was there (verified: disassembly; the unsigned compare
 * feeds nothing: open, a leftover of the source). */
#include "movie_timer.h"

unsigned long long movie_timer_delta(unsigned long long *last)
{
    unsigned long long now = movie_timer_update();
    unsigned long long before = *last;

    if (now < before)
        *last = now;
    else
        *last = now;
    return now - before;
}
