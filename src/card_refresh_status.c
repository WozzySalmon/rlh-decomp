/* card_refresh_status 0x1a2158: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the two compare
 * trees written with goto'd out-of-line bodies in the original's order, the retry counter decremented before the
 * result test, and the three field addresses pinned to s6, s5 and s4).
 * Asks sceMcGetInfo about every port and slot (retrying while it fails, finishing the call with sceMcSync) and
 * rebuilds each status flag word: 0x100 formatted; 0x20 / 0x40 / 0x80 / 0x200 by card type 1 / 2 / 3 / other; 1,
 * 2, 4 or 0x10 by the call's result -1, -2, 0 or anything else (the flags' meanings are inferred). */
#include "card.h"

void card_refresh_status(CardObject *card)
{
    int port, slot;

    for (port = 0; port < card_port_count; port++) {
        for (slot = 0; slot < card_slot_count; slot++) {
            CardStatus *status = &card->status[port][slot];
            int tries = card->retries;
            int result = -1;
            /* nudges: the original keeps the three field addresses in s6, s5 and s4, which leaves s3 for
               the port counter; without the pins GCC hands the shorter-lived format address s3 and the port s4 */
            register int *p_type asm("$22");
            register int *p_free asm("$21");
            register int *p_format asm("$20");

            p_type = &status->type;
            p_free = &status->free_blocks;
            p_format = &status->formatted;

            do {
                result = sceMcGetInfo(port, slot, p_type, p_free, p_format);
                if (result >= 0)
                    sceMcSync(0, 0, &result);
                tries--;
            } while (result < 0 && tries != 0);
            status->flags = 0;
            if (status->formatted == 1)
                status->flags = 0x100;
            if (status->type == 2)
                goto type2;
            if (status->type < 3) {
                if (status->type == 1)
                    goto type1;
                status->flags |= 0x200;
                goto type_done;
            }
            if (status->type == 3)
                goto type3;
            status->flags |= 0x200;
            goto type_done;
        type1:
            status->flags |= 0x20;
            goto type_done;
        type2:
            status->flags |= 0x40;
            goto type_done;
        type3:
            status->flags |= 0x80;
        type_done:
            if (result == -1)
                goto result_minus1;
            if (result >= 0)
                goto result_nonneg;
            if (result == -2)
                goto result_minus2;
            status->flags |= 0x10;
            goto result_done;
        result_nonneg:
            if (result != 0)
                goto result_other;
            status->flags |= 4;
            goto result_done;
        result_minus1:
            status->flags |= 1;
            goto result_done;
        result_minus2:
            status->flags |= 2;
            goto result_done;
        result_other:
            status->flags |= 0x10;
        result_done:
            ;
        }
    }
}
