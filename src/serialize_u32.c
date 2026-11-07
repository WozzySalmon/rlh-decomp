/* serialize_u32 0x1cc170: writes (mode bit 0) or reads one word at the
 * buffer rounded up to 4 bytes; returns the bytes used, padding included. */
#include "save.h"

int serialize_u32(void *field, char *buffer, int mode)
{
    int *slot = (int *)(((unsigned int)buffer + 3) & ~3u);

    if (mode & 1)
        *slot = *(int *)field;
    else
        *(int *)field = *slot;
    return (char *)slot - buffer + 4;
}
