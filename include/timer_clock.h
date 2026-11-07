/* timer_clock.h: the girder module's cycle clock (0x1b36b8). */
#ifndef TIMER_CLOCK_H
#define TIMER_CLOCK_H
#include "rlh.h"

extern unsigned int clock_last_count AT(0x410464);   /* the Count register at the last whole unit (verified) */
extern unsigned int clock_elapsed AT(0x410460);      /* running total of 3000-cycle units (verified; role inferred) */
unsigned int clock_accumulate_elapsed(void);   /* 0x1b36b8: returns the running total (verified) */

#endif
