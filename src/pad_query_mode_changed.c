/* pad_query_mode_changed 0x1ac750: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the null
 * checks return 0 and the last test falls to a goto'd shared return 0, and $4 pins the port record's address so
 * the array base takes v0 and the index a0).
 * Asks the pad for its mode twice (scePadInfoMode, term 1) into *a and *b; returns 1 when the mode now in *a
 * differs from the one kept for the port, 0 otherwise or when a query gives nothing (verified). */
#include "input.h"

int pad_query_mode_changed(int port, int *a, int *b)
{
    /* $4 pins the record's address: indexing the array in the test makes the
     * allocator put the array base in v1 and the index in v0, the original has
     * them the other way round (a0 and v0). The pin covers one small block
     * with no call in it. */
    register PadPort *record asm("$4");
    int v;

    if (a == 0 || b == 0)
        return 0;
    v = scePadInfoMode(port, 0, 1, 0);
    *a = v;
    if (v == 0)
        goto out;
    v = scePadInfoMode(port, 0, 1, 0);
    *b = v;
    if (v > 0)
        *a = v;
    record = &pad_ports[port];
    if (*a != record->mode_id)
        return 1;
out:
    return 0;
}
