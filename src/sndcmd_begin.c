/* sndcmd_begin 0x15a660: starts a sound-driver command; complains (printf)
 * if the previous one was never sent; clears the argument count (verified). */
#include "sound.h"

int printf(const char *format, ...);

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
