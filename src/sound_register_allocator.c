/* sound_register_allocator 0x15f538: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the sound system's memory hooks (verified: disassembly; roles inferred from the port's note):
 * -2 if either pointer is null; else stores them in this file's two words and returns 0. */
#include "sound.h"

OWN(0x40fb0c, void *(*sound_alloc_hook)(unsigned int size));   /* inferred: the allocate hook */
OWN(0x40fb10, void (*sound_free_hook)(void *memory));          /* inferred: the free hook */

int sound_register_allocator(void *(*allocate)(unsigned int size), void (*release)(void *memory))
{
    if (allocate != 0 && release != 0) {
        sound_alloc_hook = allocate;
        sound_free_hook = release;
        return 0;
    }
    return -2;
}
