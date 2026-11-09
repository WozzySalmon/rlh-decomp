/* sound_register_listener_callbacks 0x15f4d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the two listener hooks (verified: disassembly; role inferred): -4 if sound is off; 0 (nothing done) if
 * already registered (flags bit 4); -2 if either function pointer is null; else stores them in this file's
 * two words and sets flags bit 4. Returns 0. */
#include "sound.h"

OWN(0x40fafc, void (*sound_user_position_cb)(int user, RwV3d *out));
OWN(0x40fb00, long (*sound_user_present_cb)(int user));

int sound_register_listener_callbacks(void (*position)(int user, RwV3d *out), long (*present)(int user))
{
    if (!(sound_system.flags & 1))
        return -4;
    if (!((sound_system.flags >> 4) & 1)) {
        if (position != 0 && present != 0) {
            sound_user_position_cb = position;
            sound_system.flags |= 0x10;
            sound_user_present_cb = present;
        } else {
            return -2;
        }
    }
    return 0;
}
