/* movie_timer_update 0x1626b0: reads and restarts hardware timer 0, adds its count (low 16 bits) to the running total (restarting the total from zero when movie_timer_reset is set), and returns total * 60 / 1000. */
#include "movie_timer.h"

unsigned long long movie_timer_update(void)
{
    unsigned long long total;

    movie_timer_result_flag = 0;
    if (movie_timer_reset) {
        ee_timer0_comp = 0;
        ee_timer0_hold = 0;
        ee_timer0_count = 0;
        ee_timer0_mode = 0x83;
        movie_timer_total = 0;
        movie_timer_reset = 0;
        movie_timer_state = 0;
        total = 0;
    } else {
        if (movie_timer_state == 0) {
            total = movie_timer_total + (ee_timer0_count & 0xffff);
            movie_timer_total = total;
        } else if (movie_timer_state == 1) {
            total = movie_timer_total;
            movie_timer_state = 0;
        } else {
            total = movie_timer_total;
            if (movie_timer_state == 3) {
                (void)ee_timer0_count;
                movie_timer_state = 2;
            }
        }
        ee_timer0_count = 0;
        ee_timer0_mode = 0x83;
    }
    return total * 60 / 1000;
}
