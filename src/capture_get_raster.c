/* capture_get_raster 0x18a8e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * The screen capture's raster, the word capture_create stores at 0x410104
 * (verified: its definition is one load of that word; the original's words load it before the return and put a
 * nop in the return's delay slot). Its callers hand it to RwRenderStateSet, which takes it as an int, hence this
 * return type. The load is written volatile so the assembler can't make it this file's own gp-relative data and
 * slip it into the return's delay slot (a nudge; the original's words show the address built). */
#include "renderware.h"

int capture_get_raster(void)
{
    return *(volatile int *)&capture_raster;
}
