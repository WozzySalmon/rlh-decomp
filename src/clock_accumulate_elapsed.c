/* clock_accumulate_elapsed 0x1b36b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, both globals
 * are this file's own: declared OWN, the game's assembler reaches them gp-relative as the original does).
 * Adds the whole 3000-cycle units of the CPU Count register since the
 * last add to a running total, and returns the total (verified: card_prompt
 * stores the returned v0). */
#include "timer_clock.h"

OWN(0x410464, unsigned int clock_last_count);   /* this file's own small data: the original reaches each with one
                                                   gp-relative load or store, which is what the match build needs */
OWN(0x410460, unsigned int clock_elapsed);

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
