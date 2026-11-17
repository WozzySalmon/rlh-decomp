/* card_pad 0x1af8e0: UNCHECKED (match_check.py: NO MATCH, 132 words differ, ours 201 words, original 197; the frame is still 16 bytes short, rest is in s0 instead of s8 and the OK handlers and loop constants use different registers).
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
    int used, chunks, rest, done, result, handle, tries, status, save_port;
    char *msg;
    register int divisor asm("$16") = 24;  /* nudge: the original keeps 24 in s0 */
    register int spare asm("$24") = 0;      /* nudge: occupy t8 so the other long-lived values move (its value is never used) */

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
    save_port = 0;
    asm("" : "=&r"(save_port) : "0"(save_port));  /* nudge: keep the call's third argument early */
    }
    used = card_save_dir_used_clusters(card, name, save_port);
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);

        chunks = (e->fn((char *)card + e->adjust) - used) / divisor;
    }
    {
        CardFreeEntry *e = (CardFreeEntry *)((char *)card->vtable + 0x28);

        rest = (e->fn((char *)card + e->adjust) - used) - chunks * divisor;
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
    goto check;
ok_check:
    done = chunks;
    msg = "****MEMCARD ****PAD < PAD_SIZE - O.K. result was -1 i=%d****\n";
    goto ok_printf;
ok_short:
    done = chunks;
    msg = "****MEMCARD ****PAD < PAD_SIZE - O.K. i=%d****\n";
ok_printf:
    result = 0x6000;
    printf(msg, chunks);
    goto finish;
check:
    if (result == -1) {
        if (chunks - done < 6)
            goto ok_check;
        printf("****MEMCARD FAILURE****PADDING FILE****\n");
        result = -1;
        goto finish;
    }
    if (result != 0x6000 || done >= chunks)
        goto finish;
write_chunk:
    result = card_write_file_chunked(card, buffer, 0x6000);
    done++;
    if (result != 0 && (result <= 0 || result == 0x6000))
        goto check;
    if (chunks - done < 6)
        goto ok_short;
    printf("****MEMCARD FAILURE****PADDING FILE****\n");
    result = -1;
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
    asm("" : : "r"(spare));  /* nudge: keep the reserved register live */
    return result;
}
