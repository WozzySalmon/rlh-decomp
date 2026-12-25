/* save_card_name 0x1cc7e0: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since card.h's
 * CardInitEntry.fn returns a value, which gives the card's virtual call the original's registers). What it needs: the
 * zero loop's pointer is written i + save_name_buffer with i =
 * 0x12, so cc1 keeps the symbol's high half and adds the offset after it, instead of folding one address constant
 * and rebuilding it as (sym + 18) - 18 at the following strcpy.
 * Builds a card save name that no save on the card has: the game state's base name, then ".1", ".2" ...
 * while the name is taken (checked against every directory entry). Result in *name. */
#include "save.h"
#include "card.h"
#include "screen.h"
#include "system.h"

void save_card_name(int unused, char *name)
{
    char digit[2];
    int count, i, left, done = 0;
    char *entry, *q, *b;
    void *p;
    CardObject *card;

    p = digit;
    memset(p, 0, 2);
    card = card_get();
    count = card->vtable->count.fn((char *)card + card->vtable->count.adjust, 0);
    left = count;
    /* i first: save_name_buffer + 0x12 is one address constant to this cc1,
     * which then rebuilds it below as (sym + 18) - 18 at the strcpy; the
     * base plus a separate offset is the original's two instructions. */
    i = 0x12;
    q = i + save_name_buffer;
    for (; i >= 0; i--)
        *q-- = 0;
    strcpy(name, save_state_names[game_state]);
    strcpy(save_name_buffer, name);
    digit[0] = '1';
    while (!done && count > 0) {
        for (i = 0; i < count; i++) {
            b = save_name_buffer;
            card_get();
            entry = card_dir_entry_name(card_object, i, 0);
            if (strcmp(b, entry) == 0) {
                if (strcmp(save_name_buffer, name) != 0)
                    strcpy(b, name);
                left = count;
                strcat(b, save_name_separator);
                strcat(b, digit);
                digit[0]++;
                break;
            }
            left--;
        }
        if (left == 0)
            done = 1;
    }
    strcpy(name, save_name_buffer);
}
