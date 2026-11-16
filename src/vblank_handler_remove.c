/* vblank_handler_remove 0x1d00a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Removes the vertical-blank interrupt handler if it is installed: RemoveIntcHandler(2, id), the id back to -1,
 * vblank_handler_installed cleared (verified). */
#include "engine_init.h"
#include "screen.h"

OWN(0x410648, int vblank_handler_id);   /* see vblank_handler_install */

void vblank_handler_remove(void)
{
    if (vblank_handler_id != -1) {
        RemoveIntcHandler(2, vblank_handler_id);
        vblank_handler_id = -1;
        vblank_handler_installed = 0;
    }
}
