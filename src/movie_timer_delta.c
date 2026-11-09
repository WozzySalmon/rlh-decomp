/* movie_timer_delta 0x162798: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 12 words, original 14; the original copies the clock to a0, computes a dead `sltu now < before` and stores *last after the subtract).
 * Reads the movie clock (movie_timer_update), stores it in *last and returns the change since the value that was
 * there (verified: disassembly; the unsigned compare feeds nothing, a leftover of the source: open). */
#include "movie_timer.h"

unsigned long long movie_timer_delta(unsigned long long *last)
{
    unsigned long long now = movie_timer_update();
    unsigned long long before = *last;

    *last = now;
    return now - before;
}
