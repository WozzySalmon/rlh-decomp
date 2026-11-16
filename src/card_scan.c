/* card_scan 0x1aef78: UNCHECKED (match_check.py: NO MATCH, 102 words differ, ours 120 words, original 127; the
 * read's arm order and its branch-likely store now match, and the scan loop is guarded as the original's is; left:
 * the original keeps i * 40 in a mult with 40 reloaded each pass and does not strength-reduce the save-record
 * pointer or hoist the game-state table, it stores the status field through a base of card + 0x8fc rather than
 * 0x8f4 + 8, and it has a second copy of the loop increment on the "already status 3" path).
 *
 * Scans port 0's saves: sets the saved progress to 2, deletes the entries marked bad when there are any, asks the vtable how many saves there are,
 * then for each one that is not already status 3 opens its header file, reads the 40 bytes into a stack CardSaveHeader and, when all 40 arrive,
 * copies the header into the card object (card +0xc04 + n * 0x28), counts it and raises the saved progress to the journal chapter of the header's
 * game state; a file that fails to open or read is marked status 3 (corrupt). The whole scan repeats while port 0 still has corrupt entries,
 * as many times as card->retries. Returns how many good headers were found (all verified from the words; the roles are inferred). */

#include "card.h"
#include "state.h"

int card_scan(CardObject *card)
{
    int count = 0;
    int tries = card->retries;
    int left;
    CardSaveHeader header;
    int total, i;

    card->saved_progress = 2;
    do {
        left = tries - 1;
        if (card->corrupt_count[0] > 0)
            card_delete_marked_entries(card, 0);
        total = card->vtable->count.fn((char *)card + card->vtable->count.adjust, 0);
        if (total > 0) {
            left = tries - 1;            /* computed twice: the original has an addiu at +084 and another at +090 */
            for (i = 0; i < total; i++) {
                char *name;
                int *status;

                header.size = -1;
                name = card_dir_entry_name(card, i, 0);
                status = &card->saves[0][i].status;
                if (*status != 3) {
                    if (card_open_file(card, name, name, 1, 0) < 0) {
                        *status = 3;
                    } else {
                        if (card_read_file(card, &header, 40) == 40) {
                            int chapter;

                            ((CardSaveHeader *)((char *)card + CARD_HEADERS_OFFSET))[count] = header;
                            count++;
                            chapter = game_state_table[header.level].journal_chapter;
                            if (card->saved_progress < chapter)
                                card->saved_progress = chapter;
                        } else {
                            *status = 3;
                        }
                        card_close_handle_retry(card);
                    }
                }
            }
        }
        tries = left;
    } while (card->corrupt_count[0] > 0 && left != 0);
    return count;
}
