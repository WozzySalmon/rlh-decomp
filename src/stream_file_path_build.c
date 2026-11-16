/* stream_file_path_build 0x1d9170: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * strupr call in a block of its own (decomp-permuter, 2026-11-13)).
 * Makes the disc path of `name` in `path`: a backslash, the name, ";1", then upper case with every slash turned
 * into a backslash (verified from the words). Not a match: 7 of its 36 words differ, all in the last loop, where
 * the original keeps its loaded byte in v1 and the constant 92 in a0 and ours swaps those registers; the same C
 * shape in 20 variants gave the same result. */
#include "stream.h"
#include "system.h"

void stream_file_path_build(char *path, const char *name)
{
    memcpy(path, stream_path_prefix, 2);
    strcat(path, name);
    strcat(path, stream_path_suffix);
    do {   /* nudge: a block of its own keeps the original's instruction order */
        strupr(path);
    } while (0);
    while (*path != 0) {
        if (*path == '/')
            *path = '\\';
        path++;
    }
}
