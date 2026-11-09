/* fire_init_hook 0x1b01b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * An empty function, called once from game init (verified: the port's note, and the words: `jr ra` and its nop). The export's 16 bytes
 * also hold the next routine at 0x1b01c0, `sw a1,0x4103a8` (the debug text cursor's y; inferred), which has no export entry and is not compared. */

#include "fire.h"

void fire_init_hook(void)
{
}
