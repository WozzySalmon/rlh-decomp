/* message_box.h: the message box's state (screens 0x24 and 0x25). Apart from
 * screen.h because message_box_show there declares message_box_set without
 * arguments (it passes its own through; verified). */
#ifndef MESSAGE_BOX_H
#define MESSAGE_BOX_H
#include "rlh.h"
#include "maths.h"

/* The message box (screens 0x24, 0x25; 0x41e5b0, 0x64 bytes). message_box_set
 * fills it from its five arguments (verified); roles open unless noted. */
typedef struct MessageBox {
    int first;                   /* +0x00 message_box_set's 1st argument (verified) */
    int first_copy;              /* +0x04 the same (verified) */
    int next_page;               /* +0x08 set by screen36_input when Cross is pressed with text left; screen36_draw
                                  * then moves first to the rest and clears it (verified) */
    int active;                  /* +0x0c 1 while screen 0x24 is up (screen36_enter / exit; verified) */
    RwMatrix matrix;             /* +0x10 the model's matrix (message_box_matrix_init sets it; verified) */
    int second;                  /* +0x50 2nd argument (verified) */
    int zero_54;                 /* +0x54 cleared by message_box_set, set to 1 when Cross closes the box; nothing reads
                                  * it (verified) */
    int third;                   /* +0x58 3rd argument; screen37_enter starts the screen tint only when it is 0 (verified use; role open) */
    int fourth;                  /* +0x5c 4th argument (verified) */
    int fifth;                   /* +0x60 5th argument (verified) */
} MessageBox;
extern MessageBox message_box AT(0x41e5b0);
void screen36_draw(void);   /* 0x17b1d0 */
void message_box_matrix_init(void);   /* 0x17b160 */

#endif
