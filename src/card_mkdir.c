/* card_mkdir 0x1a1da8: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 72 words, original 71; the words are the original's but for the end of the retry loop: ours fills the `bgez` delay slot with the result copy `daddu s2,v1,zero` (and repeats it after the loop), the original puts the loop's `addiu s0,s0,-1` there).
 *
 * Makes the save directory BA + game code + name on the port's card: refreshes the status, and when the slot's flag 4 is set builds the path "/" + region prefix + game code + name, calls sceMcMkdir (retrying card->retries times, finishing each with sceMcSync) and returns its result, else -1 (verified: the words). The path buffer is 1023 bytes initialised from the string "/" at 0x3f9600. */
#include "card.h"
#include "system.h"

int card_mkdir(CardObject *card, char *name, int port)
{
    char path[1023] = "/";
    int result = -1;
    int status, slot, tries;
    char *dir;

    card_refresh_status(card);
    if (card->status[port][card->slot].flags & 4) {
        strcat(path, card_region_prefix);
        strcat(path, card_game_code);
        strcat(path, name);
        slot = card->slot;
        dir = path;
        status = -1;
        tries = card->retries;
        do {
            status = sceMcMkdir(port, slot, dir);
            if (status >= 0)
                sceMcSync(0, 0, &status);
        } while (status < 0 && --tries != 0);
        result = status;
    }
    return result;
}
