/* screen_noop_query 0x1d0020: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Returns 0, the word render_engine_init hands RwEngineOpen as its open parameters
 * (verified: two words, `jr ra` then v0 = 0). The export's range also holds vblank_handler (0x1d0028), written below. */
#include "engine_init.h"
#include "screen.h"

int screen_noop_query(void)
{
    return 0;
}

/* vblank_handler 0x1d0028 (no export entry: the export folds it into screen_noop_query's range, so it is written
 * here, right after it, and compared as part of it). The INTC handler vblank_handler_install registers: it stops
 * at a `break 1` when vblank_handler_installed is 0, counts the vblank in vblank_count, then `sync` and `ei`.
 * It sets no return value: v0 keeps the new count, as the original's does (verified from the words). */
int vblank_handler(int cause)
{
    if (!vblank_handler_installed)
        __asm__ volatile("break 1");
    vblank_count++;
    __asm__ volatile("sync\n\tei");
}
