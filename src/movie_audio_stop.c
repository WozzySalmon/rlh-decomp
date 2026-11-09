/* movie_audio_stop 0x156648: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets state 3, mutes the SPU input volume, reads the playback position from the sound chip (masked to 24 bits,
 * minus the buffer base) into buffer_offset, then makes a second libsd remote call (inferred). */
#include "movie_audio.h"

void movie_audio_stop(MovieAudio *m)
{
    int pos;

    m->state = 3;
    spu_set_input_volume(0);
    pos = sceSdRemote(1, 0x80e0, 0, 2, 0, 0);
    m->buffer_offset = (pos & 0xffffff) - m->buffer_base;
    sceSdRemote(1, 0x80d0, 0, 0, m->control_block, 0x4000, 0x800);
}
