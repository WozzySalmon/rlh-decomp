/* movie_audio_pump_to_iop 0x1568c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies the soundtrack waiting in the ring (the EE side) to the IOP buffer in whole 1 KB blocks and returns the
 * bytes copied. The IOP-side spans to fill depend on the state: 1 (primed, not playing): from the start of the
 * buffer's unplayed part; 2 (playing): from the SPU's playback position (a libsd remote call) via
 * movie_audio_ring_read_spans; 0 and 3 do nothing (verified from the words; names inferred). The ring side: the
 * unsent bytes start at (write_pos - bytes_written) modulo ring_size. */
#include "movie_audio.h"

int movie_audio_pump_to_iop(MovieAudio *m)
{
    int spans[4];
    int copied = 0;
    int p2, position, ring, src1, start, whole, len1, len2;

    switch (m->state) {
    case 1:
        spans[0] = m->buffer_base + m->bytes_sent % m->size;
        spans[1] = m->size - m->bytes_sent;
        spans[2] = 0;
        spans[3] = 0;
        break;
    case 2:
        position = sceSdRemote(1, 0x8100, 0) & 0xffffff;
        movie_audio_ring_read_spans(&spans[0], &spans[1], &spans[2], &spans[3], m, position - m->buffer_base);
        break;
    case 0:
    case 3:
        return 0;
    }
    ring = m->ring_data;
    whole = (m->bytes_written / 1024) * 1024;
    start = (m->write_pos - m->bytes_written + m->ring_size) % m->ring_size;
    src1 = ring + start;
    len1 = m->ring_size - start;
    if (whole < len1)
        len1 = whole;
    len2 = whole - len1;
    if (!(spans[1] + spans[3] < 1024) && !(len1 + len2 < 1024)) {
        p2 = spans[2];
        copied = movie_audio_copy_spans_to_iop(spans[0], spans[1], p2, spans[3],
                                               src1, len1, ring, len2);
    }
    m->bytes_written = m->bytes_written - copied;
    m->bytes_sent += copied;
    m->read_pos = (m->read_pos + copied) % m->size;
    return copied;
}
