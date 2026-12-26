/* thread_yield 0x158fc0: Yields the CPU by rotating the ready queue of priority 1 threads: a tail call (verified). */
#include "movie.h"

void thread_yield(void)
{
    RotateThreadReadyQueue(1);
}
