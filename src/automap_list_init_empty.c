/* automap_list_init_empty 0x165c40: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets up the automap's list of saved states (automap_states) with its free callback automap_free_sections and
 * compare callback automap_state_compare (verified: disassembly; the export's name and the port's note call it a
 * screen callback, inferred). */
#include "automap.h"

void automap_list_init_empty(void)
{
    list_init(&automap_states, (void (*)(void *))automap_free_sections, automap_state_compare);
}
