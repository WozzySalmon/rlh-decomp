/* save_word 0x1cc1b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since it is serialize_u32's
 * shape: the alignment is in place on the buffer parameter and its start stays in a second local, as the
 * original's copy at entry and a1 for the aligned pointer show).
 * As serialize_u32 but the word goes through a float
 * register (a float field); same bytes either way (verified). */
#include "save.h"

int save_word(void *field, char *buffer, int mode)
{
    char *start = buffer;

    buffer = (char *)(((unsigned int)buffer + 3) & ~3u);
    if (mode & 1)
        *(float *)buffer = *(float *)field;
    else
        *(float *)field = *(float *)buffer;
    return buffer - start + 4;
}
