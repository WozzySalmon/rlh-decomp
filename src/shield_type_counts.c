/* shield_type_counts 0x12fd60: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 6 words, original 6; the original is a branch (slti v1,a0,15; beq v1,zero; li v0,1 in the slot; slti v0,a0,9), ours a branch-free movz)
 * Whether a damage type counts as a hit for a shield or recharge station: true below 9 and above 14 (verified: disassembly;
 * the kinds in between are not counted; roles inferred from the port's note). */
#include "gameplay.h"

int shield_type_counts(int type)
{
    return type > 14 ? 1 : type < 9;
}
