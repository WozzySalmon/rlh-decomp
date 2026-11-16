/* movie_timer_delta 0x162798: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the else arm
 * stores in a once-run do-while and again after it).
 * Reads the movie clock (movie_timer_update) and stores it in *last; an if/else whose two arms end up storing the
 * same value (the original's source, inferred) leaves the dead `sltu now < before` the original computes before the
 * subtract, and returns the change since the value that was there (verified: disassembly; the unsigned compare
 * feeds nothing: open, a leftover of the source). */
#include "movie_timer.h"

unsigned long long movie_timer_delta(unsigned long long *last)
{
    unsigned long long now = movie_timer_update();
    unsigned long long before = *last;
    int again;

    if (now < before) {
        *last = now;
    } else {
        /* nudge: a do-while that runs once (its flag is 0), then the same store again: *last gets `now` twice, and
           the original's code has the second store after the loop's test (found by the permuter) */
        again = 0;
        do {
            *last = now;
        } while (again);
        *last = now;
    }
    return now - before;
}
