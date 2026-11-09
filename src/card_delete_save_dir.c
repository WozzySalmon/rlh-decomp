/* card_delete_save_dir 0x1a0df0: UNCHECKED (match_check.py: NO MATCH, 211 words differ, ours 219 words, original 221; the flow, the calls and the stack slots are the original's, but the register assignment differs from the first instruction (the original keeps the name in s0, the result in s5, the port in s7 and a hoisted -1 in s8 and spills both card+2296 and card+2300; ours has the result in s0, the name in s1 and keeps one of the pointers in s8) and the file loop is strength-reduced where the original recomputes card + (i << 6) from an index it copies through a temporary; neither moved in about 17 runs).
 * Deletes the save directory `name` on `port` (verified: the words): needs the card ready (flag 4) and the name in
 * the card's directory list (card_find_dir_entry_index; -1 when not); makes "/" + region prefix + game code + name the
 * current directory (sceMcChdir, retried), lists it ("/*", sceMcGetDir, 8 entries) and marks the save's slot record
 * as size 0, status 3; deletes each listed file that has a size (sceMcDelete on the entry's name; the first two
 * entries, "." and "..", are skipped), then the directory itself (the "/*" cut off the path) and marks the record
 * status 2 (deleted: inferred). Each call is retried card->retries times and finished with sceMcSync; a failure
 * returns its negative result. Returns the last result (the directory's delete). */
#include "card.h"
#include "system.h"

int card_delete_save_dir(CardObject *card, char *name, int port)
{
    int result = -1;
    int index = 0;
    int status, status_list, status_file, status_dir, tries, slot, i, count;
    char *dir;

    if (card_get_status_flags(card, port) & 4) {
        char path[1023] = "/";

        if (!card_find_dir_entry_index(card, name, &index, port))
            return -1;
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
        if (result < 0)
            return result;
        strcat(path, "/*");
        slot = card->slot;
        tries = card->retries;
        status_list = -1;
        dir = path;
        do {
            status_list = sceMcGetDir(port, slot, dir, 0, 8, card->contents);
            if (status_list >= 0)
                sceMcSync(0, 0, &status_list);
            tries--;
            if (status_list >= 0)
                break;
        } while (tries != 0);
        count = status_list;
        if (count < 0)
            return result;
        card->saves[port][index].size = 0;
        card->saves[port][index].status = 3;
        result = 0;
        for (i = 2; i < count; i++) {
            if (*(int *)((char *)card + (i << 6) + 656) != 0) {   /* card->contents[i].size */
                if (!(card_get_status_flags(card, port) & 4))
                    return -1;
                slot = card->slot;
                status_file = -1;
                tries = card->retries;
                do {
                    status_file = sceMcDelete(port, slot, (char *)card + (i << 6) + 672);
                    if (status_file >= 0)
                        sceMcSync(0, 0, &status_file);
                    tries--;
                    if (status_file >= 0)
                        break;
                } while (tries != 0);
                result = status_file;
                if (result < 0)
                    return result;
            }
        }
        if (result < 0)
            return result;
        path[strlen(path) - 2] = 0;
        slot = card->slot;
        status_dir = -1;
        tries = card->retries;
        dir = path;
        do {
            status_dir = sceMcDelete(port, slot, dir);
            if (status_dir >= 0)
                sceMcSync(0, 0, &status_dir);
            tries--;
            if (status_dir >= 0)
                break;
        } while (tries != 0);
        result = status_dir;
        if (result < 0)
            return result;
        card->saves[port][index].size = 0;
        card->saves[port][index].status = 2;
    }
    return result;
}
