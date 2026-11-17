/* card_pad 0x1af8e0: UNCHECKED (match_check.py: NO MATCH, 161 words differ, ours 196 words, original 197; the saved-register assignment still differs from the first instruction: ours keeps card in s3 where the original has s2 and does not save s8 for rest, so the frame is 24736 against 24752 and every save slot is offset; ours also builds the Filler file's address as a bare %hi in s7 with the %lo added at each call where the original has the whole address in s7, and the write loop's PAD_SIZE failure handlers are in a different block order).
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
    register int divisor asm("$16") = 24;      /* nudge: the original keeps 24 in s0 across the function */
    register int result asm("$17");            /* nudge: s1 */
    register int chunks asm("$20");            /* nudge: s4 */
    register int rest asm("$24");              /* nudge: s8 */
    int used, free_clusters, done, handle, tries, status;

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
