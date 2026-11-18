/* sndcmd_send 0x15a6c0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the position
 * advances in two steps (sndcmd_pos += 2, then += sndcmd_arg_count), which gives the original's one accumulator
 * (addiu a0,t0,2; addu a0,a0,t1), and the three gp-relative globals are the file's OWN).
 * Appends the open command (id, argument count, arguments)
 * to sndcmd_buffer, counts it in word 0 and closes it. Prints an error when none
 * is open, or when the buffer (1024 words) would overflow (verified).
 * The position advances in two steps (`+= 2`, then `+= sndcmd_arg_count`): that gives the original's one
 * accumulator register (`addiu a0,t0,2`, `addu a0,a0,t1`) where `+= 2 + count` puts the partial in another. */
#include "sound.h"
#include "system.h"

OWN(0x40fa78, int sndcmd_pos);
OWN(0x40fadc, int sndcmd_arg_count);
OWN(0x40fae0, int sndcmd_id);

void sndcmd_send(void)
{
    unsigned int i;

    if (sndcmd_id == -1) {
        printf(">>>>> ERROR: SOUND_EndCommand\n");
        printf("This function is called before a SOUND_StartCommand has\n");
        printf("been called. Exiting\n");
        return;
    }
    if (sndcmd_pos + sndcmd_arg_count + 3 >= 1024U) {
        printf("*** Function:SOUND_AddIOPCommand - IOP Buffer full ***\n");
        return;
    }
    sndcmd_buffer[sndcmd_pos + 1] = sndcmd_id;
    sndcmd_buffer[sndcmd_pos + 2] = sndcmd_arg_count;
    for (i = 0; i < sndcmd_arg_count; i++)
        sndcmd_buffer[sndcmd_pos + i + 3] = sndcmd_args[i];
    sndcmd_pos += 2;
    sndcmd_pos += sndcmd_arg_count;
    sndcmd_buffer[0]++;
    sndcmd_id = -1;
    sndcmd_arg_count = 0;
}
