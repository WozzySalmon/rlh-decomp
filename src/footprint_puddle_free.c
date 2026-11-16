/* footprint_puddle_free 0x1b2c50: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the whole footprint trail table. */
#include "footprint.h"
#include "save.h"

void footprint_puddle_free(void)
{
    memset(footprint_trails, 0, sizeof(footprint_trails));
}
