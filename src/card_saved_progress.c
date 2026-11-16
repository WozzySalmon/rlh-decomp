/* card_saved_progress 0x1afee8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The highest save progress found on the card. */
#include "card.h"

int card_saved_progress(CardObject *card)
{
    return card->saved_progress;
}
