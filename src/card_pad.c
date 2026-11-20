/* card_pad 0x1af8e0: UNCHECKED (match_check.py: NO MATCH, 42 words differ, ours 197 words, original 197; the
 * address's high half and two values sit in other saved registers (s6, s7 and s8 rotated) from the original's, and
 * in the last loop the original keeps a high half in s0 and the -1 in s6 where ours puts the -1 in s0; 2026-11-20:
 * was a forced match, its register pin and three empty asms dropped by the owner's rule of 2026-11-19). The forced
 * match's notes: the FAILURE string's high half is built in the write-loop preheader in a
 * $16-pinned int and kept live by two tied empty asms at the printf sites, and the done >= chunks write path goes
 * through finish before tail.
 * The string's %hi is now built in the write-loop preheader by `hi` pinned to $16, and two tied empty asms keep
 * it live so each printf adds the low half to s0 (verified from the original's words and the compiled words).
 * On the write path where done >= chunks, control goes through `finish` before `tail`: the original's branch at
 * 0x234 reaches the result != full test there, while src/ went straight to tail (verified from the original's
 * words; that path is not reached by the replays).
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
    int full, minus_one, ok;

    int hi;
    used = card_save_dir_used_clusters(card, name, 0);
    {
        CardFreeEntry *e = &card->vtable->free_clusters;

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
        CardFreeEntry *e = &card->vtable->free_clusters;

        chunks = (e->fn((char *)card + e->adjust) - used) / 24;
    }
    {
        CardFreeEntry *e = &card->vtable->free_clusters;

        rest = (e->fn((char *)card + e->adjust) - used) - chunks * 24;
    }
    if (chunks <= 0)
        return result;
    result = card_open_file(card, name, card_filler_name, 2, port);
    if (result != 0)
        goto pad_size;
    handle = card->handle;
    status = -1;
    done = 0;
    full = 0x6000;
    tries = card->retries;
    for (;;) {
        status = sceMcSeek(handle, 0, 2);
        if (status >= 0)
            sceMcSync(0, 0, &status);
        tries--;
        if (status >= 0)
            break;
        if (tries == 0)
            break;
    }
    result = status;
    if (result < 0) {
        card_close_handle_retry(card);
        printf("****MEMCARD **** McSeek failed\n");
        return result;
    } else
        goto pad_loop;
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
pad_loop:
    hi = ((int)"****MEMCARD FAILURE****PADDING FILE****\n" >> 16); /* nudge: build the %hi in the write-loop preheader */
    minus_one = -1;
    ok = 0x6000;
    goto write_chunk;

    for (;;) {
check:
    if (result == minus_one) {
        if (chunks - done < 6)
            goto ok_check;
        printf("****MEMCARD FAILURE****PADDING FILE****\n");
        goto finish;
    }
    if (result != ok)
        goto finish;
    if (done >= chunks)
        goto finish;
write_chunk:
    result = card_write_file_chunked(card, buffer, full);
    done++;
    if (result != 0 && (result <= 0 || result == full))
        continue;
    if (chunks - done < 6)
        goto ok_short;
        printf("****MEMCARD FAILURE****PADDING FILE****\n");
    result = -1;
    break;
    }
finish:
    if (done < chunks || result != full) {
        card_close_handle_retry(card);
        return -1;
    }
tail:
    if (rest > 0) {
        int bytes = rest << 10;

        if (card_write_file_chunked(card, buffer, bytes) != bytes) {
            card_close_handle_retry(card);
            return -1;
        }
    }
    result = card_close_handle_retry(card);
    goto pad_size;
pad_size:
    printf("****MEMCARD PAD_SIZE = %d****\n", chunks);
    return result;
}
