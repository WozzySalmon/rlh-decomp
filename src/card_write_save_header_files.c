/* card_write_save_header_files 0x1a2618: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 *
 * Makes the save directory current and writes its two header files: when the slot's flag 4 is set, builds "/" + prefix + game code + name, sceMcChdir to it (retrying, finishing with sceMcSync); on success card_create_and_write_file("icon.sys", card->icon_sys, 964 bytes), then the second file (name icons[0].info.name, data pointer icons[0].icon_data, size icons[0].info.size); returns the last result, -1 on any failure or when not ready (verified: the words; roles inferred). */
#include "card.h"
#include "system.h"

int card_write_save_header_files(CardObject *card, char *dir_name, int port)
{
    int result;

    card_refresh_status(card);
    result = -1;
    if (card->status[port][card->slot].flags & 4) {
        char path[1023] = "/";
        int status, slot, tries;
        char *dir;

        strcat(path, card_region_prefix);
        strcat(path, card_game_code);
        strcat(path, dir_name);
        slot = card->slot;
        dir = path;
        status = result;
        tries = card->retries;
        do {
            status = sceMcChdir(port, slot, dir, 0);
            if (status >= 0)
                sceMcSync(0, 0, &status);
            tries--;
            if (status >= 0)
                break;
        } while (tries != 0);
        if (status == 0)
            result = card_create_and_write_file(card, port, card->slot, "icon.sys", card->icon_sys, 964);
        else
            result = -1;
        if (result == 0)
            result = card_create_and_write_file(card, port, card->slot, card->icons[0].info.name, card->icons[0].icon_data, card->icons[0].info.size);
        else
            result = -1;
    }
    return result;
}
