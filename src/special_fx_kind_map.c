/* special_fx_kind_map 0x1c2920: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Maps the tweaker script's effect kind to the internal one: 4 to 1, 5 to 5, 6 to 4, 7 to 2, 8 to 3, anything else to 0 (verified from the words and the jump table at 0x3fa8c0). */
#include "special_fx.h"

int special_fx_kind_map(int kind)
{
    switch (kind) {
    case 4:
        return 1;
    case 5:
        return 5;
    case 6:
        return 4;
    case 7:
        return 2;
    case 8:
        return 3;
    default:
        return 0;
    }
}
