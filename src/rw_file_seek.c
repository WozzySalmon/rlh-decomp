/* rw_file_seek 0x159eb8: UNCHECKED (match_check.py: NO MATCH, 77 word(s) differ, ours 95 words, original 98; a complete translation: the file register and the seek cases are the original's, but the original's "buffer was empty" flag is a conditional move (movn) where ours is sltiu, the original duplicates the file+0x8000 set-up in the seek paths and the saved registers are allocated differently, so most words after +0x4c are shifted).
 * fseek for the game's file record (verified: the words; RenderWare's offset is a long). Asserts the record (skyfs.cpp line 369, "fptr"), marks the
 * buffer empty (0xa000) and remembers whether it already was, then by whence: 0 seeks to the offset and 2 seeks from the end with sceLseek,
 * 1 (current) stays inside the buffer when position + offset (a 64-bit sum) falls within the 0xa000 bytes the buffer covers (the new position
 * and the offset into the buffer are set) and otherwise seeks to position + offset; any other whence returns -1. If the buffer was empty before it
 * stays empty; a result of -1 from the seek restores the old position, empties the buffer and returns -1; else 0. */
#include "card.h"
#include "file.h"

int rw_file_seek(void *file, long offset, int whence)
{
    int buffered;
    int position;
    int start;
    int fresh;
    int target;

    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 369, "fptr");
    fresh = 1;
    buffered = RWFILE_BUFFERED(file);
    position = RWFILE_POSITION(file);
    RWFILE_BUFFERED(file) = RWFILE_BUFFER_SIZE;
    start = position - buffered;
    if (buffered != RWFILE_BUFFER_SIZE)
        fresh = 0;
    switch (whence) {
    case 1:
        if (position + offset < start || position + offset >= start + RWFILE_BUFFER_SIZE) {
            RWFILE_POSITION(file) = sceLseek(RWFILE_HANDLE(file), position + (int)offset, 0);
        } else {
            target = position + (int)offset;
            RWFILE_POSITION(file) = target;
            RWFILE_BUFFERED(file) = target - start;
        }
        break;
    case 2:
        RWFILE_POSITION(file) = sceLseek(RWFILE_HANDLE(file), (int)offset, 2);
        break;
    case 0:
        RWFILE_POSITION(file) = sceLseek(RWFILE_HANDLE(file), (int)offset, 0);
        break;
    default:
        return -1;
    }
    if (fresh)
        RWFILE_BUFFERED(file) = RWFILE_BUFFER_SIZE;
    if (RWFILE_POSITION(file) == -1) {
        RWFILE_POSITION(file) = position;
        RWFILE_BUFFERED(file) = RWFILE_BUFFER_SIZE;
        return -1;
    }
    return 0;
}
