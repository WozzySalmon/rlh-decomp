/* movie_timer.h: the movie clock, counted from EE hardware timer 0
 * (0x10000000-). Addresses from the disassembly (verified); roles inferred. */
#ifndef MOVIE_TIMER_H
#define MOVIE_TIMER_H
#include "rlh.h"

/* EE timer 0's registers (verified: the stores and the load in movie_timer_update). */
extern volatile unsigned int ee_timer0_count AT(0x10000000);   /* T0_COUNT: low 16 bits count */
extern volatile unsigned int ee_timer0_mode AT(0x10000010);    /* T0_MODE: 0x83 starts it */
extern volatile unsigned int ee_timer0_comp AT(0x10000020);    /* T0_COMP */
extern volatile unsigned int ee_timer0_hold AT(0x10000030);    /* T0_HOLD */

extern int movie_timer_state AT(0x40fb90);                 /* 0 counting; 1 returns to 0 and 3 goes to 2 on the next update, 2 does nothing (verified: the branches; role open) */
extern int movie_timer_result_flag AT(0x40fb94);            /* cleared by every update (open) */
extern int movie_timer_reset AT(0x40fb98);                  /* set to restart the clock from zero (inferred) */
extern unsigned long long movie_timer_total AT(0x40fba0);   /* timer ticks counted so far (verified) */

extern unsigned long long movie_clock_last AT(0x40fa38);   /* the clock value movie_mpeg_init stores (movie_timer_update's result) and movie_decode_loop hands to movie_timer_delta (inferred) */

unsigned long long movie_timer_update(void);                /* 0x1626b0 */
unsigned long long movie_timer_delta(unsigned long long *last);   /* 0x162798 */
#endif
