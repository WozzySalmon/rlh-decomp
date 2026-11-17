/* card_pad 0x1af8e0: UNCHECKED (match_check.py: NO MATCH, 119 words differ, ours 202 words, original 197; the
 * original's 24752-byte frame and write-first padding path are back, but the Filler/rest registers, the loop
 * constants, the FAILURE string high part and the seek retry loop's layout still differ).
 * Behaviour fix verified from the original's words (2026-11-17, r1704): after a successful seek the padding
 * starts with a write (0x1f8: `addiu s6,zero,-1`, then `beq` to 0x23c, `jal card_write_file_chunked` with
 * 0x6000); the earlier file went to the result check first, where the seek's status is never 0x6000, so it
 * wrote nothing and returned -1. The seek retries while the status after sceMcSync is negative (0x190 reloads
 * it, 0x194 `bgez`), as before.
 *
 * Pads the save `name` (port `port`) with a "Filler" file of 0xff bytes until the card's free clusters are used up: returns 0 when fewer than
 * 2 clusters would be left to fill; otherwise makes the file (a first 1024 bytes), then writes (free - used) / 24 chunks of 0x6000 bytes at the end of the file
 * (seeking with retries) and the remaining clusters * 1024 bytes, reporting with printf ("PAD_SIZE", and the O.K. / FAILURE messages when a chunk
 * fails near the end, which the original treats as success when fewer than 6 chunks remain). Returns the close result, a negative error, or -1
 * (all read from the words; the cluster arithmetic and the roles are inferred). */

#include "card.h"
#include "system.h"

int card_pad(CardObject *card, char *name, int port)
{
    char buffer[0x6000];
    int used, chunks, rest, done, result, handle, tries, status;
    int full, minus_one;

    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);

        if (e->fn((char *)card + e->adjust) - used < 2)
            return 0;
    }
    result = card_open_file(card, name, card_filler_name, 514, port);
    if (result == 0) {
        memset(buffer, 0xff, 0x6000);
        result = card_write_file_chunked(card, buffer, 1024);
        card_close_handle_retry(card);
        if (result < 0)
            return result;
        asm volatile("");  /* nudge: keep the return value in the branch's delay slot */
    }
    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);

        chunks = (e->fn((char *)card + e->adjust) - used) / 24;
    }
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);

        rest = (e->fn((char *)card + e->adjust) - used) - chunks * 24;
    }
    if (chunks <= 0)
        return result;
    result = card_open_file(card, name, card_filler_name, 2, port);
    if (result != 0) {
        printf("****MEMCARD PAD_SIZE = %d****\n", chunks);
        return result;
    }
    full = 0x6000;
    handle = card->handle;
    status = -1;
    done = 0;
    tries = card->retries;
    do {
        status = sceMcSeek(handle, 0, 2);
        if (status >= 0)
            sceMcSync(0, 0, &status);
    } while (status < 0 && --tries != 0);
    result = status;
    if (result < 0) {
        card_close_handle_retry(card);
        printf("****MEMCARD **** McSeek failed\n");
        return result;
    }
    minus_one = -1;
    goto write_chunk;
ok_check:
    done = chunks;
    result = full;
    printf("****MEMCARD ****PAD < PAD_SIZE - O.K. result was -1 i=%d****\n", chunks);
    goto finish;
ok_short:
    done = chunks;
    result = full;
    printf("****MEMCARD ****PAD < PAD_SIZE - O.K. i=%d****\n", chunks);
    goto finish;
check:
    if (result == minus_one) {
        if (chunks - done < 6)
            goto ok_check;
        printf("****MEMCARD FAILURE****PADDING FILE****\n");
        result = -1;
        goto finish;
    }
    if (result != full || done >= chunks)
        goto finish;
write_chunk:
    result = card_write_file_chunked(card, buffer, full);
    done++;
    if (result != 0 && (result <= 0 || result == full))
        goto check;
    if (chunks - done < 6)
        goto ok_short;
    printf("****MEMCARD FAILURE****PADDING FILE****\n");
    result = -1;
finish:
    if (done < chunks || result != full) {
        card_close_handle_retry(card);
        return -1;
    }
    if (rest > 0) {
        int bytes = rest << 10;

        if (card_write_file_chunked(card, buffer, bytes) != bytes) {
            card_close_handle_retry(card);
            return -1;
        }
    }
    result = card_close_handle_retry(card);
    printf("****MEMCARD PAD_SIZE = %d****\n", chunks);
    return result;
}
