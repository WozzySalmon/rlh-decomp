/* mem_free_any 0x1ae3d8: Frees a block through mem_free_tracked (verified from the words: a tail call). */
#include "mem.h"
#include "save.h"

void mem_free_any(void *pointer)
{
    mem_free_tracked(pointer);
}
