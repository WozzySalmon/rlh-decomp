/* card_pad 0x1af8e0: UNCHECKED (match_check.py: NO MATCH, 173 words differ, ours 201 words, original 197; a first
 * translation only, written with gotos from the original's block order: the register assignment differs from the
 * first instruction (the original keeps the "Filler" address in s7 across the calls), and the failure handlers'
 * blocks are not in the original's order).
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
    int used, free_clusters, chunks, rest, done, result, handle, tries, status;

    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);

        free_clusters = e->fn((char *)card + e->adjust);
    }
    if (free_clusters - used < 2)
        return 0;
    result = card_open_file(card, name, card_filler_name, 514, port);
    if (result == 0) {
        memset(buffer, 0xff, 0x6000);
        result = card_write_file_chunked(card, buffer, 1024);
        card_close_handle_retry(card);
        if (result < 0)
            return result;
    }
    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);
        int divisor = 24;

        chunks = (e->fn((char *)card + e->adjust) - used) / divisor;
        rest = (((CardFreeEntry *)((char *)card->vtable + 0x28))->fn((char *)card + e->adjust) - used) - chunks * divisor;
    }
    if (chunks <= 0)
        return result;
    result = card_open_file(card, name, card_filler_name, 2, port);
    if (result != 0) {
        printf("****MEMCARD PAD_SIZE = %d****\n", chunks);
        return result;
    }
    handle = CARD_HANDLE(card);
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
    goto write_chunk;
write_chunk:
    do {
        result = card_write_file_chunked(card, buffer, 0x6000);
        done++;
        if (result == 0)
            goto short_write;
        if (result <= 0 || result == 0x6000)
            goto check;
short_write:
        if (chunks - done < 6) {
            printf("****MEMCARD ****PAD < PAD_SIZE - O.K. i=%d****\n", chunks);
            done = chunks;
            result = 0x6000;
            goto finish;
        }
        printf("****MEMCARD FAILURE****PADDING FILE****\n");
        result = -1;
        goto finish;
check:
        if (result == -1) {
            if (chunks - done < 6) {
                printf("****MEMCARD ****PAD < PAD_SIZE - O.K. result was -1 i=%d****\n", chunks);
                done = chunks;
                result = 0x6000;
                goto finish;
            }
            printf("****MEMCARD FAILURE****PADDING FILE****\n");
            goto finish;
        }
    } while (result == 0x6000 && done < chunks);
finish:
    if (done < chunks || result != 0x6000) {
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
