/* card_delete_save_dir 0x1a0df0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, the save's status
 * an enum, the retried card calls as inline functions).
 * Deletes the save directory `name` on `port` (verified: the words): needs the card ready (flag 4) and the name
 * in the card's directory list (card_find_dir_entry_index; -1 when not); makes "/" + region prefix + game code +
 * name the current directory (sceMcChdir, retried), lists it ("/*", sceMcGetDir, 8 entries) and marks the save's
 * slot record as size 0, status 3; deletes each listed file that has a size (sceMcDelete on the entry's name; the
 * first two entries, "." and "..", are skipped), then the directory itself (the "/*" cut off the path) and marks
 * the record status 2 (deleted: inferred). Each call is retried card->retries times and finished with sceMcSync;
 * a failure returns its negative result. Returns the last result (the directory's delete). */
#include "card.h"
#include "system.h"

int card_delete_save_dir(CardObject *card, char *name, int port)
{
    int index;
    int result = -1;
    int flags = card_get_status_flags(card, port);

    index = 0;
    if (flags & 4) {
        if (!card_find_dir_entry_index(card, name, &index, port))
            return -1;
        {
            char path[1023] = "/";
            int count;
            int i;

            strcat(path, card_region_prefix);
            strcat(path, card_game_code);
            strcat(path, name);
            result = card_change_dir(card, port, 0, path);
            if (result < 0)
                return result;
            strcat(path, "/*");
            count = card_list_dir(card, port, card->slot, path, 8, card->contents);
            if (count < 0)
                return result;
            card->saves[port][index].status = CARD_SAVE_CORRUPT;
            card->saves[port][index].size = 0;
            result = 0;
            /* the size is card->contents[i].size, its address written as the sum the original adds up (offset, then card) */
            for (i = 2; result >= 0 && i < count; i++) {
                if (*(int *)((char *)card + (i << 6) + 656) != 0) {
                    if (!(card_get_status_flags(card, port) & 4))
                        return -1;
                    result = card_delete_file(card, port, card->slot, card->contents[i].name);
                }
            }
            if (result < 0)
                return result;
            path[strlen(path) - 2] = 0;
            result = card_delete_file(card, port, card->slot, path);
            if (result < 0)
                return result;
            card->saves[port][index].status = CARD_SAVE_DELETED;
            card->saves[port][index].size = 0;
        }
    }
    return result;
}
