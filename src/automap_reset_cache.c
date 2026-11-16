/* automap_reset_cache 0x1648b8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Frees every cached automap state, clears the list and sets it up again with its free and compare callbacks. */
#include "automap.h"

void automap_reset_cache(void)
{
    list_free_all(&automap_states);
    memset(&automap_states, 0, 20);
    list_init(&automap_states, (void (*)(void *))automap_free_sections, automap_state_compare);
}
