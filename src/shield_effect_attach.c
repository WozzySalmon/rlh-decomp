/* shield_effect_attach 0x1b9e28: UNCHECKED (match_check.py: NO MATCH, 122 words differ, ours 133 words, original 138; the logic and the per-field store shape are the same but the register allocation differs: the original keeps the actor, atomic, colour and slot index in t1, t4, t3, t2 and the shield table's lui in t6, ours leaves the colour in a2). Binds a shield effect to an actor (verified from the disassembly; names inferred): takes the
 * effect slot already owned by the actor, else the first free of the 4 (printing an error when all are taken), and stores the two floats,
 * the atomic, the colour's four bytes as floats, the flash count (twice), the owner, and marks it active. A null atomic only prints an error. */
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
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->flash_count_copy = count;
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->a = a;
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->colour[0] = colour & 0xff;
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->colour[1] = (colour >> 8) & 0xff;
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->colour[2] = (colour >> 16) & 0xff;
        SHIELD_EFFECT_PARAMS(&shield_effects[e])->colour[3] = (colour >> 24) & 0xff;
        shield_effects[e].active = 1;
        SHIELD_EFFECT_B(&shield_effects[e]) = b;
    } else {
        printf("[ShieldFxSetParams]\tERROR : NULL atomic!\n");
    }
}
