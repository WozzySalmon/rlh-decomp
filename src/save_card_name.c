/* save_card_name 0x1cc7e0: builds a card save name that no save on the card
 * has: the game state's base name, then ".1", ".2" ... while the name is
 * taken (checked against every directory entry). Result in *name. */
#include "save.h"
#include "card.h"
#include "screen.h"
#include "system.h"

void save_card_name(int unused, char *name)
{
    char digit[2];
    int count, i, found, done = 0;
    char *entry;

    memset(digit, 0, 2);
    count = card_get()->vtable->count.fn((char *)card_get() + card_get()->vtable->count.adjust, 0);
    for (i = 0x12; i >= 0; i--)
        save_name_buffer[i] = 0;
    strcpy(name, save_state_names[game_state]);
    strcpy(save_name_buffer, name);
    digit[0] = '1';
    while (count > 0 && !done) {
        found = 0;
        for (i = 0; i < count; i++) {
            entry = card_dir_entry_name(card_get(), i, 0);
            if (strcmp(save_name_buffer, entry) == 0) {
                if (strcmp(save_name_buffer, name) != 0)
                    strcpy(save_name_buffer, name);
                strcat(save_name_buffer, save_name_separator);
                strcat(save_name_buffer, digit);
                digit[0]++;
                found = 1;
                break;
            }
        }
        if (!found)
            done = 1;
    }
    strcpy(name, save_name_buffer);
}
