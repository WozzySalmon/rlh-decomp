/* card_pad 0x1af8e0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the write loop is a
 * plain for (;;) with a break where it stops).
 * Pads the save `name` (port `port`) with a "Filler" file of 0xff bytes until it takes the 200 clusters of a full
 * save (card_save_clusters): returns 0 when fewer than 2 are left to fill; otherwise makes the file (a first 1024 bytes), then
 * writes (200 - used) / 24 chunks of 0x6000 bytes at the end of the file (seeking with retries) and the remaining
 * clusters * 1024 bytes, reporting with printf ("PAD_SIZE", and the O.K. / FAILURE messages when a chunk fails near
 * the end, which the original treats as success when fewer than 6 chunks remain). Returns the close result, a
 * negative error, or -1 (all read from the words; the cluster arithmetic and the roles are inferred). */
#include "card.h"
#include "system.h"

int card_pad(CardObject *card, char *name, int port)
{
    char buffer[0x6000];
    int used, chunks, rest, done, result, handle, tries, status, full;

    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardClustersEntry *e = &card->vtable->save_clusters;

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
    }
    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardClustersEntry *e = &card->vtable->save_clusters;

        chunks = (e->fn((char *)card + e->adjust) - used) / 24;
    }
    {
        CardClustersEntry *e = &card->vtable->save_clusters;

        rest = (e->fn((char *)card + e->adjust) - used) - chunks * 24;
    }
    if (chunks <= 0)
        return result;
    result = card_open_file(card, name, card_filler_name, 2, port);
    if (result == 0) {
        handle = card->handle;
        status = -1;
        done = 0;
        full = 0x6000;
        tries = card->retries;
        do {
            status = sceMcSeek(handle, 0, 2);
            if (status >= 0)
                sceMcSync(0, 0, &status);
            tries--;
        } while (status < 0 && tries != 0);
        result = status;
        if (result < 0) {
            card_close_handle_retry(card);
            printf("****MEMCARD **** McSeek failed\n");
            return result;
        }
        for (;;) {
            result = card_write_file_chunked(card, buffer, 0x6000);
            done++;
            if (result == 0 || (result > 0 && result != full)) {
                if (chunks - done < 6) {
                    done = chunks;
                    result = 0x6000;
                    printf("****MEMCARD ****PAD < PAD_SIZE - O.K. i=%d****\n", chunks);
                } else {
                    printf("****MEMCARD FAILURE****PADDING FILE****\n");
                    result = -1;
                }
                break;
            }
            if (result == -1) {
                if (chunks - done < 6) {
                    done = chunks;
                    result = 0x6000;
                    printf("****MEMCARD ****PAD < PAD_SIZE - O.K. result was -1 i=%d****\n", chunks);
                } else {
                    printf("****MEMCARD FAILURE****PADDING FILE****\n");
                }
                break;
            }
            if (result != 0x6000 || done >= chunks)
                break;
        }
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
    }
    printf("****MEMCARD PAD_SIZE = %d****\n", chunks);
    return result;
}
