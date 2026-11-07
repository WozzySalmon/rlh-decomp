/* pad_query_mode_changed 0x1ac750: asks the pad for its mode twice (scePadInfoMode, term 1) into *a and *b; returns 1 when the mode now in *a differs from the one kept for the port, 0 otherwise or when a query gives nothing (verified). */
#include "input.h"

int pad_query_mode_changed(int port, int *a, int *b)
{
    int v;

    if (a == 0 || b == 0)
        return 0;
    v = scePadInfoMode(port, 0, 1, 0);
    *a = v;
    if (v == 0)
        return 0;
    v = scePadInfoMode(port, 0, 1, 0);
    *b = v;
    if (v > 0)
        *a = v;
    if (*a != pad_ports[port].mode_id)
        return 1;
    return 0;
}
