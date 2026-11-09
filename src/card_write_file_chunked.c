/* card_write_file_chunked 0x1a2350: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 *
 * Writes size bytes of data to the open file in chunks of at most 0x6000: asserts (CurrentPort>=0 line 1053, buffer 1054, bytes_to_write>0 1055), returns -1 when the card's free space (free_blocks * 1024) is below size, then while the card is ready (flag 4), the file open, the last result positive, bytes remain and tries remain, writes the chunk with sceMcWrite (retrying, finishing with sceMcSync; asserts chunk_size>0, line 1088); a short write seeks back to the written count (sceMcSeek) and uses up one of the outer tries; at the end sceMcFlush (result unused) and returns the bytes written, or the failing result (verified: the words; roles inferred). The next chunk is the rest or the size just written, whichever is smaller (verified: the `slt` on size - written and the `movz`). */
#include "card.h"

int card_write_file_chunked(CardObject *card, void *data, int size)
{
    int written, remaining, chunk, result, status, tries, tries2, handle, seek_status, flush_status;
    int seek_handle, flush_handle;
    unsigned int flags;
    char *src;

    if (CARD_CURRENT_PORT(card) < 0)
        __assert(memcard_source_file, 1053, "CurrentPort>=0");
    if (!data)
        __assert(memcard_source_file, 1054, "buffer");
    if (size <= 0)
        __assert(memcard_source_file, 1055, "bytes_to_write>0");
    remaining = size;
    chunk = 0x6000;
    if (chunk > remaining)
        chunk = remaining;
    flags = card_get_status_flags(card, 0);
    result = -1;
    written = 0;
    if (card->status[CARD_CURRENT_PORT(card)][card->slot].free_blocks << 10 < remaining) {
        return -1;
    } else {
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
                        tries2--;
                        if (status >= 0)
                            break;
                    } while (tries2 != 0);
                    result = status;
                    if (chunk <= 0)
                        __assert(memcard_source_file, 1088, "chunk_size>0");
                    if (result == chunk) {
                        written += result;
                        remaining -= result;
                        chunk = size - written < result ? remaining : result;
                    } else {
                        seek_handle = CARD_HANDLE(card);
                        seek_status = -1;
                        tries2 = card->retries;
                        do {
                            seek_status = sceMcSeek(seek_handle, written, 0);
                            if (seek_status >= 0)
                                sceMcSync(0, 0, &seek_status);
                            tries2--;
                            if (seek_status >= 0)
                                break;
                        } while (tries2 != 0);
                        result = seek_status;
                        if (result >= 0)
                            tries--;
                    }
                }
                flags = card_get_status_flags(card, 0);
            } while ((flags & 4) && result > 0 && written != size && tries != 0);
        }
        if (result >= 0) {
            flush_handle = CARD_HANDLE(card);
            flush_status = -1;
            tries2 = card->retries;
            do {
                flush_status = sceMcFlush(flush_handle);
                if (flush_status >= 0)
                    sceMcSync(0, 0, &flush_status);
                tries2--;
                if (flush_status >= 0)
                    break;
            } while (tries2 != 0);
            result = written;
        }
        return result;
    }
}
