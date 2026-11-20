/* mem_main_heap_free 0x1bb300: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: it
 * returns mem_heap_free_checked's result, which is why the original calls it (jal) and returns where a call whose
 * result is dropped becomes a tail call (j); it was a forced match before, with an empty asm after the call).
 * Frees through mem_heap_free_checked and returns its result, 0 when freed (verified from the words; that the
 * result is returned is inferred from the call's form, see above). */
#include "mem.h"

void *mem_main_heap_free(void *pointer)
{
    return mem_heap_free_checked(pointer);
}
