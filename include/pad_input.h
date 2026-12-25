/* pad_input.h: the mapped pad word player_build_input builds (message 0x73). */
#ifndef PAD_INPUT_H
#define PAD_INPUT_H
#include "rlh.h"

/* One row of a control scheme's table (3 words; 14 rows a scheme; verified). */
typedef struct PadMapRow {
    unsigned int mask;           /* +0 the pad bits it reads */
    unsigned int pressed_bits;   /* +4 added to the word when one is newly pressed (verified) */
    unsigned int held_bits;      /* +8 added while one is held (verified) */
} PadMapRow;
extern PadMapRow *control_scheme_tables[3] AT(0x341bd0);   /* the three scheme tables (verified) */
extern unsigned char control_scheme AT_ABS(0x34ff80);           /* 0 Type A, 1 Type B, 2 Type C (verified) */

/* The double-tap tracker of one mapped bit (4 of them, from 0x341960; verified layout). */
typedef struct DoubleTap {
    int time;                    /* +0 frame clock when the phase began */
    int state;                   /* +4 0 idle, 1 first press in a stick-like press, 2 released, waiting for the second, 3 done / wait for release, 4 first press (inferred roles) */
    unsigned int mask;           /* +8 the mapped bit it watches */
} DoubleTap;
extern DoubleTap double_taps[4] AT(0x341960);

extern float pad_stick_right[2] AT(0x34ff58);   /* x, y of the right stick, -1..1 (verified: pad_update_ports; pad_ports[0] +0x198 / +0x19c) */
extern float pad_stick_left[2] AT(0x34ff60);    /* x, y of the left stick, -1..1 (verified: pad_update_ports; pad_ports[0] +0x1a0 / +0x1a4) */
extern float pad_stick_seen_x AT(0x411274);    /* the stick player_build_input read last, x (verified; two variables: the original puts the */
extern float pad_stick_seen_y AT(0x411278);    /* second's store and load in branch slots, which GCC does only for a small global of its own) */
extern int pad_toggle_flag AT(0x40fee0);        /* toggled by a fresh L3 press while L1+L2 are held (verified; role open) */

int cinematic_ready(void);                      /* 0x1d0968 */
#endif
