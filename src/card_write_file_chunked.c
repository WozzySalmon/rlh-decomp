/* card_write_file_chunked 0x1a2350: UNCHECKED (match_check.py: NO MATCH, 96 words differ, ours 178 words, original 178; registers and the loops' shape are the original's, left: the chunk size (the original sets `s5 = 0x6000; movn s5,s6,(s6 < 0x6000)`, ours `slt` against 24575), the early `return -1` (the original keeps a `beq`/`b` pair), the order of the slot and port loads in the free-space check, and the retry loops' `bgez` delay slot).
 *
 * Writes size bytes of data to the open file in chunks of at most 0x6000: asserts (CurrentPort>=0 line 1053, buffer 1054, bytes_to_write>0 1055), returns -1 when the card's free space (free_blocks * 1024) is below size, then while the card is ready (flag 4), the file open, the last result positive, bytes remain and tries remain, writes the chunk with sceMcWrite (retrying, finishing with sceMcSync; asserts chunk_size>0, line 1088); a short write seeks back to the written count (sceMcSeek) and uses up one of the outer tries; at the end sceMcFlush (result unused) and returns the bytes written, or the failing result (verified: the words; roles inferred). */
#include "card.h"

int card_write_file_chunked(CardObject *card, void *data, int size)
{
    int written, remaining, chunk, result, tries, tries2, handle, status, seek_status, flush_status;
    int seek_handle, flush_handle;
    unsigned int flags;
    int ret;
    char *src;

    if (CARD_CURRENT_PORT(card) < 0)
        __assert(memcard_source_file, 1053, "CurrentPort>=0");
    if (!data)
        __assert(memcard_source_file, 1054, "buffer");
    if (size <= 0)
        __assert(memcard_source_file, 1055, "bytes_to_write>0");
    remaining = size;
    chunk = size < 0x6000 ? remaining : 0x6000;
    flags = card_get_status_flags(card, 0);
    result = -1;
    if (card->status[CARD_CURRENT_PORT(card)][card->slot].free_blocks << 10 >= remaining) {
    written = 0;
    if (CARD_HANDLE(card) >= 0 && (flags & 4)) {
        tries = card->retries;
        do {
            if (flags & 4) {
                handle = CARD_HANDLE(card);
                src = (char *)data + written;
                status = -1;
                tries2 = card->retries;
                do {
                    status = sceMcWrite(handle, src, chunk);
                    if (status >= 0)
                        sceMcSync(0, 0, &status);
                } while (status < 0 && --tries2 != 0);
                result = status;
                if (chunk <= 0)
                    __assert(memcard_source_file, 1088, "chunk_size>0");
                if (result == chunk) {
                    written += result;
                    remaining -= result;
                    chunk = remaining;
                    if (!(size - written < result))
                        chunk = result;
                } else {
                    seek_handle = CARD_HANDLE(card);
                    seek_status = -1;
                    tries2 = card->retries;
                    do {
                        seek_status = sceMcSeek(seek_handle, written, 0);
                        if (seek_status >= 0)
                            sceMcSync(0, 0, &seek_status);
                    } while (seek_status < 0 && --tries2 != 0);
                    result = seek_status;
                    if (result >= 0)
                        tries--;
                }
            }
            flags = card_get_status_flags(card, 0);
        } while ((flags & 4) && result > 0 && written != size && tries != 0);
    }
    if (result < 0)
        ret = result;
    else {
    flush_status = -1;
    tries2 = card->retries;
    flush_handle = CARD_HANDLE(card);
    do {
        flush_status = sceMcFlush(flush_handle);
        if (flush_status >= 0)
            sceMcSync(0, 0, &flush_status);
    } while (flush_status < 0 && --tries2 != 0);
    ret = written;
    }
    } else
        ret = -1;
    return ret;
}
