/* file_close 0x157a08: A jump to sceClose (verified: disassembly). The original returns sceClose's result; the
 * prototype in file.h is void. */
#include "file.h"

void file_close(int fd)
{
    sceClose(fd);
}
