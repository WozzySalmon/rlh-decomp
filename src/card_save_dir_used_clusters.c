/* card_save_dir_used_clusters 0x1a12d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * How many 1024-byte clusters the save directory `name` takes on `port` (verified: the words; the unit and the
 * overhead are inferred from card_pad's use): when the card is ready (flag 4), builds the path "/" + region prefix +
 * game code + name, makes it the current directory (sceMcChdir with retries), lists it ("/*", sceMcGetDir into the
 * card's contents table, 18 entries asked) and returns 2 + the sum of each entry's size in clusters (rounded up),
 * skipping the first two entries, + (count - 1) / 2; a negative result of either call, or -1 when the card isn't
 * ready, is returned as it is. */
#include "card.h"
#include "system.h"

int card_save_dir_used_clusters(CardObject *card, char *name, int port)
{
    int result = -1;
    int status, status_list, tries, slot, i, count, sum;
    char *dir, *dir2;

    if (card_get_status_flags(card, port) & 4) {
        char path[1023] = "/";

        strcat(path, card_region_prefix);
        strcat(path, card_game_code);
        strcat(path, name);
        status = result;
        dir = path;
        tries = card->retries;
        do {
            status = sceMcChdir(port, 0, dir, 0);
            if (status >= 0)
                sceMcSync(0, 0, &status);
            tries--;
            if (status >= 0)
                break;
        } while (tries != 0);
        result = status;
        if (result >= 0) {
            strcat(path, "/*");
            slot = card->slot;
            tries = card->retries;
            status_list = -1;
            dir2 = path;
            do {
                status_list = sceMcGetDir(port, slot, dir2, 0, 18, card->contents);
                if (status_list >= 0)
                    sceMcSync(0, 0, &status_list);
                tries--;
                if (status_list >= 0)
                    break;
            } while (tries != 0);
            count = status_list;
            result = count;
            if (result >= 0) {
                sum = 0;
                for (i = 2; i < count; i++)
                    sum += (*(int *)((char *)card + (i << 6) + 656) + 1023) / 1024;   /* card->contents[i].size, written as the address sum: the field form hoists card + 656 out of the loop and the original does not */
                sum += (count - 1) / 2;
                result = sum + 2;
            }
        }
    }
    return result;
}
