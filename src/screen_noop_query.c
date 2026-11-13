/* screen_noop_query 0x1d0020: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Returns 0, the word render_engine_init hands RwEngineOpen as its open parameters
 * (verified: two words, `jr ra` then v0 = 0). The export's range runs 14 words further into the vblank handler's body
 * at 0x1d0028, another routine (engine_init.h). */
#include "engine_init.h"

int screen_noop_query(void)
{
    return 0;
}
