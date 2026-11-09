/* card_open_file 0x1a1ec8: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 101 words, original 100; the same retry-loop tail as card_mkdir: the original fills the `bgez` delay slot with the loop's decrement, ours with `bgezl` and the result copy).
 *
 * Opens file_name in the save directory dir_name on the port: builds "/" + prefix + game code + dir + "/" + prefix + game code + file name, calls sceMcOpen with the mode (retrying, finishing with sceMcSync), keeps the handle at card +0x480 and the port at +0x494 (-1 when it failed) and returns the handle or the error (verified: the words; roles inferred). */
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
        } while (status < 0 && --tries != 0);
        result = status;
        CARD_HANDLE(card) = result;
        if (result < 0)
            CARD_CURRENT_PORT(card) = -1;
        else
            CARD_CURRENT_PORT(card) = port;
    }
    return result;
}
