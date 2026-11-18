/* card_scan 0x1aef78: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since the retry counter is
 * decremented once at the bottom of the do loop, with the earlier fences and tied asms removed).

 * The old unchecked source set left = tries - 1 only in the total > 0 arm and read an unset left on a first pass
 * with total <= 0. The original's first guard delay slot computes that decrement on every pass, so this source
 * decrements tries at the bottom of the outer loop. The stores, call arguments and inner passes are unchanged.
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
    CardSaveHeader header;
    int total;
    int three;
    int i;
    char *base;

    card->saved_progress = 2;
    do {
        if (card->corrupt_count[0] > 0)
            card_delete_marked_entries(card, 0);
        total = card->vtable->count.fn((char *)card + card->vtable->count.adjust, 0);
        if (total > 0) {
            three = 3;
            for (i = 0; i < total; i++) {
                char *name;
                int *status;

                header.size = -1;
                three = 3;
                name = card_dir_entry_name(card, i, 0);
                /* the save records seen as bytes: one CardSaveInfo is 0x28 bytes and its status word is 8 bytes
                   in, so save i's status is card + 0x8fc + i * 40. The base is a byte pointer because that is what
                   keeps the original's per-pass `mult` of i by 40 with the base of card + 0x8fc (verified; the
                   indexed form `&card->saves[0][i].status` is strength-reduced to a stepped pointer instead) */
                base = (char *)card + 0x8fc;
                status = (int *)(base + i * 40);
                if ((*status ^ 3) == 0) {
                    continue;
                }
                {
                    if (card_open_file(card, name, name, 1, 0) >= 0) {
                        if (card_read_file(card, &header, 40) == 40) {
                            int chapter;

                            ((CardSaveHeader *)((char *)card + CARD_HEADERS_OFFSET))[count] = header;
                            count++;
                            chapter = game_state_table[header.level].journal_chapter;
                            if (card->saved_progress < chapter)
                                card->saved_progress = chapter;
                        } else {
                            *status = three;
                        }
                        card_close_handle_retry(card);
                    } else {
                        *status = three;
                    }
                }
            }
        }
        tries = tries - 1;
    } while (card->corrupt_count[0] > 0 && tries != 0);
    return count;
}

