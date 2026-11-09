/* file_load_into_buffer 0x157b10: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * opens `name` on the disc; with size 0 it takes the file's length and seeks to
 * the start; reads into the buffer with file_read_wait, polls sceIoctl command 1 once more until done, closes
 * the file and returns file_read_wait's result (0 when it cannot be opened) (verified: disassembly). */
#include "file.h"

int file_load_into_buffer(void *buffer, const char *name, int size)
{
    int result = 0;
    int status;
    int fd = file_open_read(name, 1);

    if (fd >= 0) {
        if (size == 0) {
            size = file_length_from_handle(fd);
            file_seek(fd, 0, 0);
        }
        result = file_read_wait(fd, buffer, size);
        do {
            sceIoctl(fd, 1, &status);
        } while (status != 0);
        file_close(fd);
    }
    return result;
}
