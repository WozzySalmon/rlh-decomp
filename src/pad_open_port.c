/* pad_open_port 0x157d30: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 79 words, original 82 (the original's range ends with 3 dead words); the stores at +0x110..+0x120: the original keeps the port, slot and zero stores in source order and fills the branch delay slot with the +0x120 store, ours schedules the three zero words before port and slot and fills it with +0x118).
 * sets up a pad record (PadRecord, input.h) for a port and slot: clears the actuator bytes
 * at +0x148..+0x14d (small and large motor and their neighbours) and sets +0x14e..+0x153 to 0xff, clears
 * +0x13c..+0x147, then sets +0x14e to 0 and +0x14f to 1; stores the port (+0x110) and slot (+0x114); the first
 * time only, initialises libpad (scePadInit with the port) and prints "Pad: Initialised Pad Module"; clears
 * +0x130..+0x13b, opens the port with the record as the DMA buffer (scePadPortOpen), stores `value` at +0x128,
 * clears +0x100..+0x10f and prints the port and slot by a tail call (verified: disassembly; roles of the
 * cleared bytes are open). The four +0x100..+0x10c clears are written in the order that compiles to the original's
 * +0x100, +0x104, +0x108, +0x10c sequence (this compiler's scheduler pulls a run's last store to the front).
 * PadRecord has no names for these fields, so the record is addressed by bytes. */
#include "input.h"
#include "system.h"

OWN(0x40f9dc, int pad_library_ready);   /* set once scePadInit has run (inferred) */

void pad_open_port(PadRecord *pad, int port, int slot, int value)
{
    unsigned char *b = (unsigned char *)pad;
    unsigned char *spare = b + 0x13c;
    unsigned char *motors = b + 0x148;
    unsigned char *gains = b + 0x14e;
    int i;

    for (i = 0; i < 6; i++) {
        motors[i] = 0;
        gains[i] = 0xff;
    }
    for (i = 0; i < 12; i++)
        spare[i] = 0;
    b[0x14e] = 0;
    b[0x14f] = 1;
    pad->port = port;
    pad->slot = slot;
    *(int *)(b + 0x11c) = 0;
    *(short *)(b + 0x118) = 0;
    *(int *)(b + 0x12c) = 0;
    *(int *)(b + 0x120) = 0;
    if (!pad_library_ready) {
        scePadInit(port);
        debug_printf("Pad: Initialised Pad Module\n");
        pad_library_ready = 1;
    }
    b[0x130] = 0;
    b[0x131] = 0;
    b[0x132] = 0;
    b[0x133] = 0;
    *(short *)(b + 0x134) = 0;
    *(short *)(b + 0x136) = 0;
    *(short *)(b + 0x138) = 0;
    *(short *)(b + 0x13a) = 0;
    scePadPortOpen(port, slot, pad);
    *(int *)(b + 0x128) = value;
    *(int *)(b + 0x104) = 0;
    *(int *)(b + 0x108) = 0;
    *(int *)(b + 0x10c) = 0;
    *(int *)(b + 0x100) = 0;
    debug_printf("Pad: port=%d slot=%d opened\n", port, slot);
}
