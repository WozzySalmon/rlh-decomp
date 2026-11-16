/* model_group_anim_set 0x19a918: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the case
 * bodies' order in the original is its source order, not ascending: 8, 55, 62, 72, 85, 65, 66, 27, 80, 30, 39, 41,
 * 90, 42, 33).
 * The model group whose animations this one uses: a table of groups 8 to 94 that share another's set; any other
 * group is its own. (verified: the jump table at 0x3f93e0) */
#include "anim.h"

int model_group_anim_set(int group)
{
    switch (group) {
    case 8:
        return 7;
    case 55:
    case 56:
        return 54;
    case 62:
    case 63:
    case 87:
    case 88:
        return 61;
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 92:
    case 94:
        return 71;
    case 85:
    case 93:
        return 84;
    case 65:
        return 14;
    case 66:
        return 64;
    case 27:
    case 28:
    case 29:
        return 13;
    case 80:
        return 79;
    case 30:
    case 31:
    case 32:
    case 34:
    case 35:
        return 22;
    case 39:
        return 38;
    case 41:
    case 43:
    case 44:
    case 45:
    case 47:
    case 49:
    case 50:
        return 20;
    case 90:
        return 89;
    case 42:
    case 48:
        return 10;
    case 33:
        return 12;
    default:
        return group;
    }
}
