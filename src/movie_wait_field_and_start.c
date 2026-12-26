/* movie_wait_field_and_start 0x157970: Waits (sceGsSyncV, mode 0) until the GS field is not `field`, then sets the
 * vsync handler's enable word, clears the vsync count and the missed-frame count (verified: disassembly; the roles of
 * the words are inferred from movie_vsync_handler). */
#include "movie.h"

OWN(0x40f9c8, volatile int movie_vsync_enabled);
OWN(0x40f9cc, volatile int movie_vsync_count);

void movie_wait_field_and_start(int field)
{
    while (sceGsSyncV(0) == field)
        ;
    movie_vsync_enabled = 1;
    movie_missed_frames = 0;
    movie_vsync_count = 0;
}
