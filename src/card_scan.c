/* card_scan 0x1aef78: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 125 words, original 127; the scan
 * body matches word for word, and what is left is 2 words at the outer loop's tail, where the original has an
 * unconditional `b` over a second copy of the loop test's `lw v0,1164(s0)` and ours has that load once, and the
 * 5-word block that enters the inner loop, where the original's first `blez s6` has a copy of `left = tries - 1`
 * in its delay slot and a second `addiu s4,s1,-1` after `i = 0`, while ours fills the slot from the loop tail and
 * emits one such addiu).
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
    register int left asm("$20");  /* nudge: the original keeps left in s4 */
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
            left = tries - 1;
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
        tries = left;
        asm volatile("" ::: "memory");  /* nudge: keep the count load at the loop test */
    } while (card->corrupt_count[0] > 0 && left != 0);
    return count;
}

