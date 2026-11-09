/* sound_stream_channel_find_free 0x15aac8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Returns the first stream channel below the stream limit whose state is 0 (free) or 3 (stopped); when there is none
 * it prints two lines and returns -1 (verified: the words and the strings). The state array is read as signed
 * chars (lb), so the cast: the header's unsigned char differs from the original's type (inferred). The limit is
 * this file's own gp-relative word (OWN). */
#include "sound.h"
#include "system.h"

OWN(0x40facc, int sndcmd_stream_limit);

int sound_stream_channel_find_free(void)
{
    int i;

    for (i = 0; i < sndcmd_stream_limit; i++) {
        if (((signed char *)sndcmd_channel_state)[i] == 0 || ((signed char *)sndcmd_channel_state)[i] == 3)
            return i;
    }
    printf("SOUND_FindFreeStream\n");
    printf("No Spare streams free\n");
    return -1;
}
