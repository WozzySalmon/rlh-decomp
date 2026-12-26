/* stream_file_path_build 0x1d9170: Makes the disc path of `name` in `path`: a backslash, the name, ";1", then upper
 * case with every slash turned into a backslash (verified from the words).
 * Written this way to match: the strupr call in a block of its own. */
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
