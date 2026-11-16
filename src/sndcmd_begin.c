/* sndcmd_begin 0x15a660: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since both globals are
 * the file's own gp-relative words).
 * Starts a sound-driver command; complains (printf)
 * if the previous one was never sent; clears the argument count (verified). */
#include "sound.h"
#include "system.h"

/* Both are this file's own gp-relative words (verified: lw/sw -29840/-29844(gp)). */
OWN(0x40fae0, int sndcmd_id);
OWN(0x40fadc, int sndcmd_arg_count);

void sndcmd_begin(int id)
{
    short id16 = id;

    if (sndcmd_id != -1) {
        printf(">>>>> ERROR: SOUND_StartCommand\n");
        printf("Previous command (%d) not completed\n", sndcmd_id);
        printf("To complete a command, it must end with SOUND_EndCommand\n");
    }
    sndcmd_id = id16;
    sndcmd_arg_count = 0;
}
