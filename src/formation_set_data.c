/* formation_set_data 0x126810: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written; the
 * original stores squad before spacing, so the two statements are in that order).
 * Sets formation n's squad index and spacing scale (n under 32 only). */
#include "creature.h"
#include "script_actions.h"

void formation_set_data(int n, int squad, float spacing)
{
    if ((unsigned int)n < 32) {
        formation_rows[n].squad = squad;
        formation_rows[n].spacing = spacing;
    }
}
