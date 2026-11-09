/* anim_clip_load_file 0x158088: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * loads a level animation clip's file whole: file_load_alloc, its result returned
 * (verified: disassembly; the caller anim_clip_register treats it as the clip's data pointer). */
#include "file.h"

void *anim_clip_load_file(char *path)
{
    return file_load_alloc(path);
}
