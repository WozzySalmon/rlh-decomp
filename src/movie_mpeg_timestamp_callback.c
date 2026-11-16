/* movie_mpeg_timestamp_callback 0x163e20: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the next record of the MPEG timestamp queue and stores its first two words in the picture at +8, then
 * returns 1 (verified: disassembly; role inferred from the port's note). */
#include "movie_queue.h"

int movie_mpeg_timestamp_callback(void *mpeg, MoviePicture *picture)
{
    MovieTimestamp timestamp;

    mpeg_timestamp_queue_pop(mpeg_timestamp_queue, &timestamp);
    picture->timestamp[0] = timestamp.first;
    picture->timestamp[1] = timestamp.second;
    return 1;
}
