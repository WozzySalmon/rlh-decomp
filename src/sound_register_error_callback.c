/* sound_register_error_callback 0x15f5c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the function the sound system calls when its error flag is set (verified: disassembly; the
 * caller's role inferred from the port's note): -2 if null; else stores it in this file's word, returns 0. */
#include "sound.h"

OWN(0x40fb14, void (*sound_error_callback)(void));

int sound_register_error_callback(void (*callback)(void))
{
    if (callback == 0)
        return -2;
    sound_error_callback = callback;
    return 0;
}
