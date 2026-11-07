/* sndcmd_set_file_window 0x15b9d8: command 41 (file, offset, length): the byte range of the file the next load or stream uses. */
#include "sound.h"

void sndcmd_set_file_window(int file, unsigned int offset, unsigned int length)
{
    sndcmd_begin(0x29);
    sndcmd_arg(file);
    sndcmd_arg_u32(offset);
    sndcmd_arg_u32(length);
    sndcmd_send();
}
