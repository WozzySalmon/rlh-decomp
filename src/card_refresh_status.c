/* card_refresh_status 0x1a2158: asks sceMcGetInfo about every port and slot (retrying while it fails, finishing the call with sceMcSync) and rebuilds each status flag word: 0x100 formatted; 0x20 / 0x40 / 0x80 / 0x200 by card type 1 / 2 / 3 / other; 1, 2, 4 or 0x10 by the call's result -1, -2, 0 or anything else (the flags' meanings are inferred). */
#include "card.h"

void card_refresh_status(CardObject *card)
{
    int port, slot;

    for (port = 0; port < card_port_count; port++) {
        for (slot = 0; slot < card_slot_count; slot++) {
            CardStatus *status = &card->status[port][slot];
            int tries = card->retries;
            int result = -1;

            do {
                result = sceMcGetInfo(port, slot, &status->type, &status->free_blocks, &status->formatted);
                if (result >= 0)
                    sceMcSync(0, 0, &result);
            } while (result < 0 && --tries != 0);
            status->flags = 0;
            if (status->formatted == 1)
                status->flags = 0x100;
            if (status->type == 2)
                status->flags |= 0x40;
            else if (status->type < 3) {
                if (status->type == 1)
                    status->flags |= 0x20;
                else
                    status->flags |= 0x200;
            } else if (status->type == 3)
                status->flags |= 0x80;
            else
                status->flags |= 0x200;
            if (result == -1)
                status->flags |= 1;
            else if (result >= 0) {
                if (result != 0)
                    status->flags |= 0x10;
                else
                    status->flags |= 4;
            } else if (result == -2)
                status->flags |= 2;
            else
                status->flags |= 0x10;
        }
    }
}
