/* sound_status_error_callback 0x15c270: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When the error trap is on (system flag bit 10; verified), passes the message to the registered error callback;
 * with none registered it prints the message and traps with a break (verified: disassembly). */
#include "sound.h"
#include "system.h"

OWN(0x40fb14, void (*sound_error_callback)(void));   /* the sound error callback (verified: gp-relative here, read outside a delay slot) */

void sound_status_error_callback(const char *message)
{
    if ((sound_system.flags >> 10) & 1) {
        if (sound_error_callback) {
            ((void (*)(const char *))sound_error_callback)(message);
        } else {
            printf(message);
            __asm__ volatile("break 1");
        }
    }
}
