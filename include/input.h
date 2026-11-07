/* input.h: the pad's stick axes. */
#ifndef INPUT_H
#define INPUT_H
#include "rlh.h"

float stick_axis_value(int raw);   /* 0x1acef8: -128..127 as -1..1, dead zone 0.35 (verified) */

/* A pad's record (0x34fdc0 is the live one; the layout is only what the
 * actuator calls and the snapshot use). */
typedef struct PadRecord {
    char unknown_00[0x110];
    int port;                    /* +0x110 scePadSetActDirect's port (verified) */
    int slot;                    /* +0x114 its slot (verified) */
    char unknown_118[0x30];
    unsigned char small_motor;   /* +0x148 first actuator byte (verified) */
    unsigned char large_motor;   /* +0x149 second actuator byte (verified) */
    char unknown_14a[0x16];
} PadRecord;
extern int pad_state AT(0x34ff1c);   /* the pad's mode; 4 and 7 take actuator commands (inferred role) */
extern int pad_words[] AT(0x34fdc0); /* the live pad record as words (pad_state_snapshot_save) */
extern int pad_saved[21] AT(0x2db7d0);   /* what pad_state_snapshot_save keeps (verified) */
int scePadSetActDirect(int port, int slot, unsigned char *data);   /* Sony's */
void pad_set_small_motor_actuator(PadRecord *pad, int level);     /* 0x157cb0 */
void pad_set_large_motor_actuator(PadRecord *pad, int level);     /* 0x157cf0 */
void pad_update_ports(void);                                       /* 0x1ab9c8 */
void pad_state_snapshot_save(void);                                /* 0x157e78 */

#endif
