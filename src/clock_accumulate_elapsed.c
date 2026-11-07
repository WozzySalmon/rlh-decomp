/* clock_accumulate_elapsed 0x1b36b8: adds the whole 3000-cycle units of the
 * CPU Count register since the last add to a running total, and returns the
 * total (verified: card_prompt stores the returned v0). */
#include "timer_clock.h"

unsigned int clock_accumulate_elapsed(void)
{
    unsigned int now, units;

    __asm__ __volatile__("mfc0 %0, $9" : "=r"(now));
    units = (now - clock_last_count) / 3000;
    if (units) {
        clock_last_count = now;
        clock_elapsed += units;
    }
    return clock_elapsed;
}
