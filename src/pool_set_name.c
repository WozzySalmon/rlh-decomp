/* pool_set_name 0x1ba898: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Copies the name into the pool (+0x24) (verified). */
#include "pool.h"
#include "system.h"

void pool_set_name(Pool *pool, const char *name)
{
    strcpy(pool->name, name);
}
