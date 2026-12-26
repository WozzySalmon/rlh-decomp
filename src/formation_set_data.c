/* formation_set_data 0x126810: Sets formation n's squad index and spacing scale (n under 32 only).
 * Written this way to match: the original stores squad before spacing, so the two statements are in that order. */
#include "creature.h"
#include "script_actions.h"

void formation_set_data(int n, int squad, float spacing)
{
    if ((unsigned int)n < 32) {
        formation_rows[n].squad = squad;
        formation_rows[n].spacing = spacing;
    }
}
