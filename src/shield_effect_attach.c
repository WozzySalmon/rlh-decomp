/* shield_effect_attach 0x1b9e28: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 138 words, original 138; 6 left: for the second to fourth colour stores ours rebuilds the table address with `lui %hi(shield_effects+K)`, the original rematerialises `%lo` from the register holding its high part; the other 2: `active` and the second float are stored in the other order, with the two register copies that follow). Binds a shield effect to an actor (verified from the disassembly; names inferred): takes the
 * effect slot already owned by the actor, else the first free of the 4 (printing an error when all are taken), and stores the two floats,
 * the atomic, the colour's four bytes as floats, the flash count (twice), the owner, and marks it active. A null atomic only prints an error.
 * The params block and the colour bytes are written as byte offsets from the table: the original adds the field offset to
 * `shield_effects` *before* the slot index (`addiu v0,t6,%lo(shield_effects)`, `addiu v0,v0,K`, then `addu` with
 * e * sizeof(ShieldEffect)), which a `->field` on `&shield_effects[e]` does not give (verified: that form folds the
 * offset into the load/store). */
#include "shield.h"
#include "script_actions.h"
#include "system.h"

void shield_effect_attach(Actor *actor, void *atomic, unsigned int colour, int count, float a, float b)
{
    int e;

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
        *(float *)((char *)shield_effects + 8 + e * (int)sizeof(shield_effects[0])) = (colour >> 8) & 0xff;
        *(float *)((char *)shield_effects + 12 + e * (int)sizeof(shield_effects[0])) = (colour >> 16) & 0xff;
        *(float *)((char *)shield_effects + 16 + e * (int)sizeof(shield_effects[0])) = (colour >> 24) & 0xff;
        shield_effects[e].active = 1;
        SHIELD_EFFECT_B(&shield_effects[e]) = b;
    } else {
        printf("[ShieldFxSetParams]\tERROR : NULL atomic!\n");
    }
}
