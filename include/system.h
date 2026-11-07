/* system.h: the library and debug functions game code calls. */
#ifndef SYSTEM_H
#define SYSTEM_H
#include "rlh.h"

int rand(void);                               /* libc: 0 to 0x7fffffff (RAND_MAX, verified by rand_int_range) */
int debug_printf(const char *format, ...);    /* 0x1b3868: the debug console (a sink in replays) */

/* The soft-float routines this compiler calls for doubles, by the names
 * it uses: the game's libgcc has them as __extendsfdf2, __fixunssfsi and one compare
 * for every relation, gcc_fp_cmp_d (verified: the game calls it for <
 * and >). */
double fptodp(float x) AT(0x1ed218);
float dptofp(double x) AT(0x1ecf28);      /* the game's __truncdfsf2 (verified: camera_set_view_window) */
double tan(double x);                      /* 0x281cc8 */
unsigned int fptoui(float x) AT(0x1ed150);   /* the game's __fixunssfsi */
int dpcmp(double a, double b) AT(0x1eccb8);
double dpsub(double a, double b) AT(0x1ec728);   /* the game's __subdf3 (verified: spline_newton_crossing) */
float sqrtf(float x);
float acosf(float x);                         /* libm 0x282620 */

/* The FPU's square root as the game's compiler inlined it: sqrt.s, and
 * libm's sqrtf only for a NaN (verified: body_collide_walls). */
static __inline__ float fpu_sqrt(float x)
{
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    if (r != r)
        r = sqrtf(x);
    return r;
}

#endif
