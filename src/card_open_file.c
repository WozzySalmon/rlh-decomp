/* card_open_file 0x1a1ec8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 *
 * Opens file_name in the save directory dir_name on the port: builds "/" + prefix + game code + dir + "/" + prefix + game code + file name, calls sceMcOpen with the mode (retrying, finishing with sceMcSync), keeps the handle in card->handle and the port in card->current_port (the port when it opened, -1 when it failed) and returns the handle or the error (verified: the words; roles inferred). The retry is card_mkdir's: the decrement runs before the exit test, and only a failed open syncs. */
#include "card.h"
#include "system.h"

int card_open_file(CardObject *card, char *dir_name, char *file_name, int mode, int port)
{
    char path[1023] = "/";
    int result = -1;
    int status, slot, tries;
    char *p;

    card_refresh_status(card);
    if (card->status[port][card->slot].flags & 4) {
        strcat(path, card_region_prefix);
        strcat(path, card_game_code);
        strcat(path, dir_name);
        strcat(path, "/");
        strcat(path, card_region_prefix);
        strcat(path, card_game_code);
        strcat(path, file_name);
        slot = card->slot;
        p = path;
        status = -1;
        tries = card->retries;
        do {
            status = sceMcOpen(port, slot, p, mode);
            if (status >= 0)
                sceMcSync(0, 0, &status);
            tries--;
            if (status >= 0)
                break;
        } while (tries != 0);
        result = status;
        card->handle = result;
        if (result >= 0)
            card->current_port = port;
        else
            card->current_port = -1;
    }
    return result;
}
