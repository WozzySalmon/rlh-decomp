/* keypad.h: the keypad puzzle's state (screens 43 and 44; 0x41e230).
 * Verified from the disassembly unless marked. */
#ifndef KEYPAD_H
#define KEYPAD_H
#include "rlh.h"
#include "maths.h"

typedef struct Keypad {
    struct Actor *target;        /* +0x00 keypad_setup's 1st argument: the actor told message 105 when the code is right (verified use in screen43_input) */
    int code;                    /* +0x04 the 2nd argument: the right code, a number (verified use) */
    int entered;                 /* +0x08 the digits entered, as a number (verified) */
    int solved;                  /* +0x0c 1 once the code was right, 0 when closed with Triangle (verified) */
    RwMatrix matrix;             /* +0x10 the keypad model's matrix (keypad_view_init sets scale 1 and z -0.44) */
    float check_timer;           /* +0x50 seconds left before the entered code is judged, once it has as many digits as the code (verified use) */
} Keypad;
extern Keypad keypad AT(0x41e230);

/* The entered digits' text colour (RGBA 150, 255, 130, 200; verified bytes). */
extern unsigned char keypad_text_colour[4] AT_ABS(0x40ffc8);
void screen43_draw(void);                     /* 0x17a960 */
void keypad_view_init(void);                  /* 0x17a930 */
int digit_count(int n);                       /* 0x17aba0: decimal digits, 0 for 0 */
#endif
