/* collision_body_list 0x1a9700: The address of the body vector's element count (0x523680, which is the body pool's
 * +0x20; verified). */
#include "collision.h"

int *collision_body_list(void)
{
    int offset;

    offset = 0x20;   /* nudge: the count's offset (BODY_POOL_COUNT's 0x20) from a variable, as the original adds it */
    return (int *)((char *)&body_pool + offset);
}
