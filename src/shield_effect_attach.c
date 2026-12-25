/* shield_effect_attach 0x1b9e28: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the second
 * to fourth colour bytes' offsets are added to the table's address at run time through an inlined helper (the
 * original rematerialises %lo from $t6), and the second float's offset is a variable (decomp-permuter)).
 * Binds a shield effect to an actor (verified from the disassembly; names inferred): takes the
 * effect slot already owned by the actor, else the first free of the 4 (printing an error when all are taken), and stores the two floats,
 * the atomic, the colour's four bytes as floats, the flash count (twice), the owner, and marks it active. A null atomic only prints an error.
 * The second to fourth colour bytes are written as offsets from the table's address, added at run time by
 * shield_effect_at's inlined call: the original rebuilds `addiu v0,t6,%lo(shield_effects)` (t6 holds the high part)
 * and adds the field offset to that, where an offset written into the expression is folded into `lui
 * %hi(shield_effects+K)` instead (verified: both forms' words). The second float's offset is likewise a variable. */
#include "shield.h"
#include "script_actions.h"
#include "system.h"

/* The table's address plus a byte offset. A call the compiler inlines keeps the offset a run-time add on top of the
 * table's address, so the address comes from the high part the original keeps in $t6 and the add is separate. */
static __inline__ char *shield_effect_at(int offset)
{
    return (char *)shield_effects + offset;
}

void shield_effect_attach(Actor *actor, void *atomic, float a, unsigned int colour, float b, int count)
{
    int e;
    char *b_field;                       /* &shield_effects[e] + b_offset, the second float */
    int b_offset;                        /* its offset: kept in a variable so the original's add and copy come out */

    for (e = 0; e < 4; e++) {
        if (!shield_effects[e].owner || shield_effects[e].owner == actor)
            break;
    }
    if (e == 4) {
        printf("[ShieldFxSetParams]\tERROR : Two many actors with shields (limit = %d)\n", 4);
        return;
    }
    if (atomic) {
        shield_effects[e].flash_count = count;
        shield_effects[e].owner = actor;
        SHIELD_EFFECT_ATOMIC(&shield_effects[e]) = atomic;
        *(unsigned int *)((char *)shield_effects + 0x14 + e * (int)sizeof(shield_effects[0])) = count;
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->a = a;
        *(float *)((char *)shield_effects + 4 + e * (int)sizeof(shield_effects[0])) = colour & 0xff;
        *(float *)(shield_effect_at(8) + e * (int)sizeof(shield_effects[0])) = (colour >> 8) & 0xff;
        *(float *)(shield_effect_at(12) + e * (int)sizeof(shield_effects[0])) = (colour >> 16) & 0xff;
        *(float *)(shield_effect_at(16) + e * (int)sizeof(shield_effects[0])) = (colour >> 24) & 0xff;
        b_offset = 0xb8;
        b_field = (char *)&shield_effects[e] + b_offset;
        shield_effects[e].active = 1;
        *(float *)b_field = b;
    } else {
        printf("[ShieldFxSetParams]\tERROR : NULL atomic!\n");
    }
}
