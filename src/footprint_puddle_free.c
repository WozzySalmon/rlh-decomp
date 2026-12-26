/* footprint_puddle_free 0x1b2c50: Clears the whole footprint trail table. */
#include "footprint.h"
#include "save.h"

void footprint_puddle_free(void)
{
    memset(footprint_trails, 0, sizeof(footprint_trails));
}
