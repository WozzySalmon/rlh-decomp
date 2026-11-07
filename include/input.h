/* input.h: the pad's stick axes. */
#ifndef INPUT_H
#define INPUT_H
#include "rlh.h"

float stick_axis_value(int raw);   /* 0x1acef8: -128..127 as -1..1, dead zone 0.35 (verified) */

#endif
