/* pool_set_name 0x1ba898: Copies the name into the pool (+0x24) (verified). */
#include "pool.h"
#include "system.h"

void pool_set_name(Pool *pool, const char *name)
{
    strcpy(pool->name, name);
}
