/* shield_type_counts 0x12fd60: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Whether a damage type counts as a hit for a shield or recharge station: true below 9 and above 14 (verified: disassembly;
 * the kinds in between are not counted; roles inferred from the port's note). The nested else keeps GCC from turning
 * the test into a conditional move (verified: the source shapes it needs). */
#include "gameplay.h"

int shield_type_counts(int type)
{
    if (type > 14)
        return 1;
    else {
        if (type < 9)
            return 1;
        else
            return 0;
    }
}
