/* cct_update 0x100740: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The shared script entity update. */
#include "cct.h"

void cct_update(Actor *actor)
{
    scriptent_update_common(actor);
}
