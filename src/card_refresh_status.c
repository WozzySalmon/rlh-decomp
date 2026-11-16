/* card_refresh_status 0x1a2158: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the type and
 * result flags as switches on the card type and the call's result, the retry counter decremented before the result
 * test, and the three member addresses handed straight to sceMcGetInfo).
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

            /* sceMcGetInfo fills type, free_blocks and formatted; a call that reports success is finished by
               sceMcSync, and a failing one is retried until card->retries runs out */
            do {
                result = sceMcGetInfo(port, slot, &status->type, &status->free_blocks,
                                      &status->formatted);
                if (result >= 0)
                    sceMcSync(0, 0, &result);
                tries--;
            } while (result < 0 && tries != 0);
            status->flags = 0;
            if (status->formatted == 1)
                status->flags = 0x100;
            /* the card type's flag, then the flag for the last call's result */
            switch (status->type) {
            case 1:
                status->flags |= 0x20;
                break;
            case 2:
                status->flags |= 0x40;
                break;
            case 3:
                status->flags |= 0x80;
                break;
            default:
                status->flags |= 0x200;
                break;
            }
            /* nudge: the cases are listed 0, -1, -2 because that is the order that lays the arms out as the
               original has them; with -1 first 3 words differ */
            switch (result) {
            case 0:
                status->flags |= 4;
                break;
            case -1:
                status->flags |= 1;
                break;
            case -2:
                status->flags |= 2;
                break;
            default:
                status->flags |= 0x10;
                break;
            }
        }
    }
}
