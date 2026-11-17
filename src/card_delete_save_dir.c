/* card_delete_save_dir 0x1a0df0: UNCHECKED (match_check.py: NO MATCH, 72 words differ, ours 221 words, original 221; the -1, result and status-list temporaries are s2/s3 where the original uses s5/s2, the index's zeroing sits after the lookup's argument moves where the original has it in the branch's delay slot, and the save record's two address computations are spilled in the other order).
 * Deletes the save directory `name` on `port` (verified: the words): needs the card ready (flag 4) and the name in
 * the card's directory list (card_find_dir_entry_index; -1 when not); makes "/" + region prefix + game code + name the
 * current directory (sceMcChdir, retried), lists it ("/*", sceMcGetDir, 8 entries) and marks the save's slot record
 * as size 0, status 3; deletes each listed file that has a size (sceMcDelete on the entry's name; the first two
 * entries, "." and "..", are skipped), then the directory itself (the "/*" cut off the path) and marks the record
 * status 2 (deleted: inferred). Each call is retried card->retries times and finished with sceMcSync; a failure
 * returns its negative result. Returns the last result (the directory's delete). */
#include "card.h"
#include "system.h"

int card_delete_save_dir(CardObject *card, char *n, int po)
{
    register char *name asm("$16");   /* the original keeps the name in s0 */
    register int port asm("$23");     /* and the port in s7 */

    int index;
    int result;
    int status;
    int status_list, status_file, status_dir, tries, i, count, next;
    register int slot asm("$21");   /* nudge: the original keeps the slot in s5 */
    register char *dir asm("$18");   /* nudge: the original keeps the path pointer in s2 */

    name = n;
    port = po;
    result = -1;
    if (card_get_status_flags(card, port) & 4) {
        index = 0;
        if (!card_find_dir_entry_index(card, name, &index, port))
            return -1;
        {   /* the original declares the path buffer after the lookup (its initialiser's code follows the call) */
            char path[1023] = "/";

            strcat(path, card_region_prefix);
            strcat(path, card_game_code);
            strcat(path, name);
            status = -1;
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
            status_list = -1;
            tries = card->retries;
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
            i = 2;
            while (i < count) {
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
                }
                next = i + 1;
                if (result < 0)
                    return result;
                i = next;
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
    }
    return result;
}
