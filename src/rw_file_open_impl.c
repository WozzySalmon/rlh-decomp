/* rw_file_open_impl 0x159a80: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Opens a file into a new buffered file record (verified: the words). Builds the full cdrom0: path from the name, allocates
 * the 0xa014-byte record (a 0xa000-byte read buffer, then the handle, position, length and buffered-offset words;
 * file.h's RWFILE_ accessors) and parses the fopen-style mode into Sony flags. A mode that parses to 0 returns 0 and the
 * record is NOT freed (verified: the branch skips the free; the original leaks it). Otherwise it opens the path, finds
 * the length by seeking to the end, then seeks back to the start unless the mode is create without truncate (flags
 * & 0x600 == 0x200: append, it stays at the end). Any failure closes, frees the record and returns 0. Success counts
 * the open file (this file's own gp-relative word, which rw_file_close decrements), marks the buffer empty (0xa000)
 * and returns the record. The open count's name is inferred. */
#include "file.h"
#include "mem.h"
#include "movie.h"
#include "save.h"

OWN(0x40fa50, int rw_file_open_count);

void *rw_file_open_impl(const char *name, const char *mode)
{
    char path[256];
    void *file;
    int flags;
    int fd;
    int count;

    cdrom_path_build(name, path);
    file = mem_alloc_tracked(0xa014);
    if (!file)
        return 0;
    flags = rw_file_parse_open_mode(mode);
    if (!flags)
        return 0;
    fd = sceOpen(path, flags);
    RWFILE_HANDLE(file) = fd;
    if (fd < 0) {
        mem_free_tracked(file);
        return 0;
    }
    RWFILE_LENGTH(file) = RWFILE_POSITION(file) = sceLseek(fd, 0, 2);
    if (RWFILE_LENGTH(file) < 0) {
        sceClose(RWFILE_HANDLE(file));
        mem_free_tracked(file);
        return 0;
    }
    if ((flags & 0x600) != 0x200) {
        RWFILE_POSITION(file) = sceLseek(RWFILE_HANDLE(file), 0, 0);
        if (RWFILE_POSITION(file) < 0) {
            sceClose(RWFILE_HANDLE(file));
            mem_free_tracked(file);
            return 0;
        }
    }
    count = rw_file_open_count + 1;
    RWFILE_BUFFERED(file) = RWFILE_BUFFER_SIZE;
    rw_file_open_count = count;
    return file;
}
