/* sound_set_listener_camera 0x15fbf0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the listener hooks (verified: disassembly; roles inferred): -4 if sound is off. A non-null `callback`
 * is stored in this file's listener-callback word. With `arg` null: clears the callback word and flags bit 3
 * and returns -2; else stores `arg` (what the callback gets), sets flags bit 3 and returns 0. */
#include "sound.h"

OWN(0x40fb20, void (*sound_listener_cb)(int arg, RwV3d *listener));
OWN(0x40fb24, int sound_listener_cb_arg);

int sound_set_listener_camera(int arg, void (*callback)(int arg, RwV3d *listener))
{
    if (!(sound_system.flags & 1))
        return -4;
    if (callback != 0)
        sound_listener_cb = callback;
    if (arg == 0) {
        sound_listener_cb = 0;
        sound_system.flags = (int)sound_system.flags & -9;
        return -2;
    }
    sound_listener_cb_arg = arg;
    sound_system.flags |= 8;
    return 0;
}
