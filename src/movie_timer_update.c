/* movie_timer_update 0x1626b0: UNCHECKED (match_check.py: NO MATCH, 19 words differ, ours 57 words, original 58;
 * GCC drops the second read of the total in the state-3 arm as redundant, where the original reads it again (one
 * load and the branch targets after it move; reading it once at the join instead is as far off); 2026-11-20: was a
 * forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the EE timer
 * registers are absolute pointers (lui+ori per store), the file's own three globals are OWN, and the timer total
 * is read twice with a barrier nudge.
 * Reads and restarts hardware timer 0, adds its count (low 16 bits) to the running total (restarting the total
 * from zero when movie_timer_reset is set), and returns total * 60 / 1000. */
#include "movie_timer.h"

/* The EE timer 0 registers by absolute address: the original builds each one in
 * its own register (lui + ori, then the store at 0(reg)), where a named AT()
 * global goes through the assembler's symbol macro (verified). */
#define T0_COUNT (*(volatile unsigned int *)0x10000000)   /* movie_timer.h: ee_timer0_count */
#define T0_MODE  (*(volatile unsigned int *)0x10000010)   /* ee_timer0_mode */
#define T0_COMP  (*(volatile unsigned int *)0x10000020)   /* ee_timer0_comp */
#define T0_HOLD  (*(volatile unsigned int *)0x10000030)   /* ee_timer0_hold */

OWN(0x40fb90, int movie_timer_state);                   /* movie_timer.h names it; the original reaches it gp-relative */
OWN(0x40fb98, int movie_timer_reset);
OWN(0x40fba0, unsigned long long movie_timer_total);

unsigned long long movie_timer_update(void)
{
    unsigned long long total;

    movie_timer_result_flag = 0;
    if (movie_timer_reset) {
        T0_COMP = 0;
        T0_HOLD = 0;
        T0_COUNT = 0;
        T0_MODE = 0x83;
        movie_timer_total = 0;
        movie_timer_reset = 0;
        movie_timer_state = 0;
        total = 0;
    } else {
        if (movie_timer_state == 0) {
            total = movie_timer_total;          /* the total is loaded into the sum's own register (verified) */
            total += T0_COUNT & 0xffff;
            movie_timer_total = total;
        } else if (movie_timer_state == 1) {
            total = movie_timer_total;
            movie_timer_state = 0;
        } else {
            total = movie_timer_total;
            if (movie_timer_state == 3) {
                movie_timer_state = 2;
                (void)T0_COUNT;                 /* the count is read only to clear it below (verified: the load's value is unused) */
                total = movie_timer_total;   /* the original reads the total a second time here (verified: two ld) */
            }
        }
        T0_COUNT = 0;
        T0_MODE = 0x83;
    }
    return total * 60 / 1000;
}
