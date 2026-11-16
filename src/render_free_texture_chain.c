/* render_free_texture_chain 0x1bc880: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * walks a chain of heap blocks and frees the payload of each through mem_free_tracked (inferred from the words).
 */
#include "mem.h"

void render_free_texture_chain(MemBlock *chain)
{
    if (chain) {
        do {
            if (chain->data)
                mem_free_tracked(chain->data);
            chain = chain->next;
        } while (chain);
    }
}
