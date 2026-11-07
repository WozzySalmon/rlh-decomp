/* card_saved_progress 0x1afee8: the highest save progress found on the card. */
#include "card.h"

int card_saved_progress(CardObject *card)
{
    return card->saved_progress;
}
