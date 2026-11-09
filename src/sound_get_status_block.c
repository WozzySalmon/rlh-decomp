/* sound_get_status_block 0x15e9a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies the whole sound_system block (0x70 bytes, not the 96 the header's comment says: the copy loops cover
 * 96 and a 16-byte tail; verified: disassembly) to `out` with memcpy's inline expansion, which checks the
 * alignment of both sides. -4 when sound is off. */
#include "sound.h"
#include "level.h"
#include "system.h"

int sound_get_status_block(void *out)
{
    if (!(sound_system.flags & 1))
        return -4;
    if (out != 0)
        memcpy(out, &sound_system, 0x70);
    return 0;
}
