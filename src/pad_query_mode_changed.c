/* pad_query_mode_changed 0x1ac750: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the null
 * checks return 0 and the last test falls to a goto'd shared return 0).
 * Asks the pad for its mode twice (scePadInfoMode, term 1) into *a and *b; returns 1 when the mode now in *a
 * differs from the one kept for the port, 0 otherwise or when a query gives nothing (verified). */
#include "input.h"

int pad_query_mode_changed(int port, int *a, int *b)
{
    PadPort *record;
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
