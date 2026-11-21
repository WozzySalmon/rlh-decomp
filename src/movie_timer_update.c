/* movie_timer_update 0x1626b0: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since reading
 * the total in each arm of the state-3 test keeps the original's second load).
 * The EE timer registers are absolute pointers (lui+ori per store), the file's own three globals are OWN,
 * and the state-3 arm reads the total again after clearing the count (verified).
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
            if (movie_timer_state == 3) {
                movie_timer_state = 2;
                (void)T0_COUNT;                 /* the count is read only to clear it below (verified) */
                /* The two arms each read the total (verified: the original has two ld). Written once at
                 * the join, GCC folds the second read away; in the arms it stays. */
                total = movie_timer_total;
            } else {
                total = movie_timer_total;
            }
        }
        T0_COUNT = 0;
        T0_MODE = 0x83;
    }
    return total * 60 / 1000;
}
