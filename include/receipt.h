/* receipt.h: the pickup receipt's state (screens 14 and 15; 0x41e1e0). The
 * One block of 0x60 bytes: the words receipt_set and the screens use, then
 * the receipt model's matrix floats (+0x10..) that receipt_matrix_init writes.
 * Verified from the disassembly unless marked. */
#ifndef RECEIPT_H
#define RECEIPT_H
#include "rlh.h"

typedef struct ReceiptState {
    void *items;                 /* +0x00 receipt_set's 1st argument: the items shown (inferred from receipt_show's caller in container.h) */
    int count;                   /* +0x04 receipt_set's 2nd argument (inferred: item count) */
    int active;                  /* +0x08 1 while screen 14 is up (screen14_enter / exit) */
    char unknown_0c[0x04];       /* +0x0c open: no src file reads or writes it (inferred: padding before model at +0x10) */
    float model[0x14];           /* +0x10..+0x5f the receipt model's matrix block; receipt_matrix_init sets +0x10, +0x24, +0x38, +0x40, +0x44, +0x48 (roles open); the rest is not touched by decompiled code */
} ReceiptState;
typedef char receipt_state_size_check[sizeof(ReceiptState) == 0x60 ? 1 : -1];
extern ReceiptState receipt_state AT(0x41e1e0);

void receipt_matrix_init(void);   /* 0x178ea0 */
#endif
