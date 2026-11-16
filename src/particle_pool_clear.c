/* particle_pool_clear 0x1c43d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * zeroes the 32 spark bursts, 0x1200 bytes at 0x38b2c0 (verified from the words and the port's note). */
#include "fx.h"
#include "system.h"

void particle_pool_clear(void)
{
    memset(spark_bursts, 0, sizeof(spark_bursts));
}
