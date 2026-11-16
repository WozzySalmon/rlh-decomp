/* formation_free 0x126258: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Frees the squad table squad_load loaded, if any (verified). */
#include "creature.h"
#include "save.h"

OWN(0x40f6a8, SquadRecord *squad_records);

void formation_free(void)
{
    if (squad_records) {
        mem_free_tracked(squad_records);
        squad_records = 0;
    }
}
