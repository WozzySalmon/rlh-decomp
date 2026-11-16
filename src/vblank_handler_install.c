/* vblank_handler_install 0x1d0060: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Installs the vertical-blank interrupt handler (INTC cause 2, vblank_handler, added last) once: when its id is
 * still -1 it keeps the id and sets vblank_handler_installed (verified). */
#include "engine_init.h"
#include "screen.h"

OWN(0x410648, int vblank_handler_id);   /* the handler's id from AddIntcHandler, -1 when not installed (verified) */

void vblank_handler_install(void)
{
    if (vblank_handler_id == -1) {
        vblank_handler_id = AddIntcHandler(2, vblank_handler, -1);
        vblank_handler_installed = 1;
    }
}
