/* sound_free 0x15c2f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees through the hook sound_register_allocator stored, or free when none is set (verified: disassembly). */
#include "sound.h"
#include "system.h"

OWN(0x40fb10, void (*sound_free_hook)(void *memory));   /* the free hook (verified: gp-relative here) */

void sound_free(void *memory)
{
    if (sound_free_hook)
        sound_free_hook(memory);
    else
        free(memory);
}
