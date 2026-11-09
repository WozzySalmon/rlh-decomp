/* wait_vblank 0x15c210: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Waits until the vblank counter changes (verified: disassembly; the port's note). If the vblank handler is not
 * installed it first calls the sound error callback with "[_vsync]\tERROR : Vsync disabled!!!\n" (verified). */
#include "sound.h"
#include "screen.h"

OWN(0x40fb40, volatile int wait_vblank_last);   /* the counter's value when the wait began (verified: gp-relative in the original) */
OWN(0x40fb14, void (*sound_error_callback)(void));   /* the sound error callback (verified: gp-relative here, read outside a delay slot) */

void wait_vblank(void)
{
    if (vblank_handler_installed == 0)
        ((void (*)(const char *))sound_error_callback)("[_vsync]\tERROR : Vsync disabled!!!\n");
    wait_vblank_last = vblank_count;
    while (wait_vblank_last == vblank_count)
        ;
}
