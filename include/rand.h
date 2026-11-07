/* rand.h: the game's random helpers (0x1cf628-0x1cf778), over libc's rand(). */
#ifndef RAND_H
#define RAND_H
#include "rlh.h"

int rand_short(void);   /* rand() & 0xffff (the port's notes) */
int rand_index(int count);   /* 0x1cf648: 0 .. count-1 or 0..count (open) */
float rand_float_range(float low, float high);   /* 0x1cf700 */
int rand_angle(void);                          /* 0x1cf758: 0 to 2047, a full turn */

extern int rand_bell_index AT(0x41060c);       /* next index into the bell table; negative until first use (verified) */
extern float rand_bell_table[4096] AT(0x3b7c08);   /* bell-shaped numbers in -1..1 (verified: function-notes) */
int rand_int_range(int lo, int hi);   /* 0x1cf6a0 */
float rand_bell(void);   /* 0x1cf778: -1..1, bell-shaped */

#endif
