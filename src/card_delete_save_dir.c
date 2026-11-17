/* card_delete_save_dir 0x1a0df0: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 221 words, original
 * 221; the first save-record block still puts the 40 and 320 strides in v0 and a0 where the original has a0 and
 * v1, with the index reload and the two address sums moved with them).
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
    int result = -1;
    int status;
    int status_list, status_file, status_dir, tries, count;
    register int i asm("$19");   /* nudge: the original keeps the index in s3 */
    register int next asm("$17");   /* nudge: and the incremented index in s1 */
    register int guard asm("$2"); /* nudge: the back-edge test's result stays in v0, as in the original */
    register int slot asm("$21");   /* nudge: the original keeps the first slot in s5 */
    int slot_file, slot_dir;
    char *dir1;
    char *dir2;
    char *dir3;

    name = n;
    port = po;
    {
        int flags = card_get_status_flags(card, port);
        index = 0;
        if (flags & 4) {
        if (!card_find_dir_entry_index(card, name, &index, port))
            return -1;
        {   /* the original declares the path buffer after the lookup (its initialiser's code follows the call) */
            char path[1023] = "/";

            strcat(path, card_region_prefix);
            strcat(path, card_game_code);
            strcat(path, name);
            status = result;
            dir1 = path;
            tries = card->retries;
            do {
                status = sceMcChdir(port, 0, dir1, 0);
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
            dir2 = path;
            do {
                status_list = sceMcGetDir(port, slot, dir2, 0, 8, card->contents);
                if (status_list >= 0)
                    sceMcSync(0, 0, &status_list);
                tries--;
                if (status_list >= 0)
                    break;
            } while (tries != 0);
            count = status_list;
            if (count < 0)
                return result;
            {
                register int ix asm("$4"); /* nudge: an a0 copy of the index moves one address word onto the
                                             * original's in this block */
                ix = index;
                card->saves[port][ix].status = 3;
                card->saves[port][ix].size = 0;
            }
            result = 0;
            i = 2;
            if (i < count) {
                do {
                if (*(int *)((char *)card + (i << 6) + 656) != 0) {   /* card->contents[i].size */
                    if (!(card_get_status_flags(card, port) & 4))
                        return -1;
                    slot_file = card->slot;
                    status_file = -1;
                    tries = card->retries;
                    {
                        char *fname = (char *)card + (i << 6) + 672;
                        do {
                            status_file = sceMcDelete(port, slot_file, fname);
                        if (status_file >= 0)
                            sceMcSync(0, 0, &status_file);
                        tries--;
                            if (status_file >= 0)
                                break;
                        } while (tries != 0);
                    }
                    result = status_file;
                }
                next = i + 1;
                if (result < 0)
                    return result;
                i = next;
                    asm("" : "=r"(next) : "0"(next)); /* nudge: keep the incremented index for the back-edge
                                                         * test */
                } while ((guard = (next < count), guard));
            }
            if (result < 0)
                return result;
            path[strlen(path) - 2] = 0;
            slot_dir = card->slot;
            status_dir = -1;
            tries = card->retries;
            dir3 = path;
            do {
                status_dir = sceMcDelete(port, slot_dir, dir3);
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
    }
    asm volatile("" : : "r"(*&port)); /* nudge: the extra copy of port shifts the record block's allocator;
                                        * no code */
    return result;
}
