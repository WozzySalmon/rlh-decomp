/* receipt.h: the pickup receipt's state (screens 14 and 15; 0x41e1e0). The
 * same block as screen.h's receipt_matrix, whose float view receipt_matrix_init
 * writes (matrix at +0x10). Verified from the disassembly unless marked. */
#ifndef RECEIPT_H
#define RECEIPT_H
#include "rlh.h"

typedef struct ReceiptState {
    void *items;                 /* +0x00 receipt_set's 1st argument: the items shown (inferred from receipt_show's caller in container.h) */
    int count;                   /* +0x04 receipt_set's 2nd argument (inferred: item count) */
    int active;                  /* +0x08 1 while screen 14 is up (screen14_enter / exit) */
    char unknown_0c[0x04];
} ReceiptState;
extern ReceiptState receipt_state AT(0x41e1e0);

void receipt_matrix_init(void);               /* 0x178ea0 */
#endif
