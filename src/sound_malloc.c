/* sound_malloc 0x15c2c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Allocates through the hook sound_register_allocator stored, or malloc when none is set (verified: disassembly). */
#include "sound.h"
#include "system.h"

OWN(0x40fb0c, void *(*sound_alloc_hook)(unsigned int size));   /* inferred: the allocate hook */

void *sound_malloc(unsigned int size)
{
    if (sound_alloc_hook)
        return sound_alloc_hook(size);
    return malloc(size);
}
