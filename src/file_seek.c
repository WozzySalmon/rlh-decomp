/* file_seek 0x157bc8: sceLseek, called and its result returned (verified: disassembly). */
#include "file.h"

int file_seek(int fd, int offset, int whence)
{
    return sceLseek(fd, offset, whence);
}
