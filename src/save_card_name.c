/* save_card_name 0x1cc7e0: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 139 words, original 139; in
 * the card's virtual call the table pointer and the function's address swap registers (ours v0 and v1, the
 * original v1 and v0), as in level_choice; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: the zero loop's pointer is written i + save_name_buffer with i =
 * 0x12, so cc1 keeps the symbol's high half and adds the offset after it, instead of folding one address constant
 * and rebuilding it as (sym + 18) - 18 at the following strcpy.
 * Builds a card save name that no save on the card has: the game state's base name, then ".1", ".2" ...
 * while the name is taken (checked against every directory entry). Result in *name. */
#include "save.h"
#include "card.h"
#include "screen.h"
#include "system.h"


/* card_get with the vtable pointer pinned to $3: the original loads the
 * vtable into v1 and the init function into v0, the header's card_get
 * swaps them. nudge: the pin is set and used with no call between, so a
 * caller-saved register is safe here. */
static __inline__ CardObject *card_get3(void)
{
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    return card_object;
}

void save_card_name(int unused, char *name)
{
    char digit[2];
    int count, i, left, done = 0;
    char *entry, *q, *b;
    void *p;
    CardObject *card;

    p = digit;
    memset(p, 0, 2);
    card = card_get3();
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
            card_get3();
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
