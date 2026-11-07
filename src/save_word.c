/* save_word 0x1cc1b0: as serialize_u32 but the word goes through a float
 * register (a float field); same bytes either way (verified). */
#include "save.h"

int save_word(void *field, char *buffer, int mode)
{
    float *slot = (float *)(((unsigned int)buffer + 3) & ~3u);

    if (mode & 1)
        *slot = *(float *)field;
    else
        *(float *)field = *slot;
    return (char *)slot - buffer + 4;
}
