/* save_bytes 0x1cc360: copies size bytes to (mode bit 0) or from the
 * buffer rounded up to 4; returns size, not counting the padding
 * (verified). */
#include "save.h"

int save_bytes(void *data, int size, char *buffer, int mode)
{
    char *slot = (char *)(((unsigned int)buffer + 3) & ~3u);

    if (mode & 1)
        memcpy(slot, data, size);
    else
        memcpy(data, slot, size);
    return size;
}
