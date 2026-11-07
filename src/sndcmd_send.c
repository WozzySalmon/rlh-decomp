/* sndcmd_send 0x15a6c0: appends the open command (id, argument count, arguments)
 * to sndcmd_buffer, counts it in word 0 and closes it. Prints an error when none
 * is open, or when the buffer (1024 words) would overflow (verified). */
#include "sound.h"

int printf(const char *format, ...);

void sndcmd_send(void)
{
    int pos, n, i;

    if (sndcmd_id == -1) {
        printf(">>>>> ERROR: SOUND_EndCommand\n");
        printf("This function is called before a SOUND_StartCommand has\n");
        printf("been called. Exiting\n");
        return;
    }
    pos = sndcmd_pos;
    n = sndcmd_arg_count;
    if (!((unsigned int)(pos + n + 3) < 1024)) {
        printf("*** Function:SOUND_AddIOPCommand - IOP Buffer full ***\n");
        return;
    }
    sndcmd_buffer[pos + 1] = sndcmd_id;
    sndcmd_buffer[pos + 2] = sndcmd_arg_count;
    for (i = 0; i < n; i++)
        sndcmd_buffer[pos + 3 + i] = sndcmd_args[i];
    sndcmd_buffer[0]++;
    sndcmd_pos = pos + 2 + n;
    sndcmd_id = -1;
    sndcmd_arg_count = 0;
}
