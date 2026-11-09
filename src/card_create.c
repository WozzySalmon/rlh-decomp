/* card_create 0x1ae9e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Allocates the 0xd80-byte memory-card object and initialises it (verified from the words). */
#include "card.h"
#include "screen.h"

CardObject *card_create(void)
{
    return card_object_init(game_alloc(3456));
}
