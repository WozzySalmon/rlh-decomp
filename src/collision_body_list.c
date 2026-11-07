/* collision_body_list 0x1a9700: the address of the body vector's element count (0x523680, which is the body pool's +0x20; verified). */
#include "collision.h"

int *collision_body_list(void)
{
    return &BODY_POOL_COUNT();
}
