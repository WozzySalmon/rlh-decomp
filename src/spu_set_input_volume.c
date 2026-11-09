/* spu_set_input_volume 0x156d60: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the SPU external input volume of both cores through libsd's remote call:
 * register 0xf80 (3968) and 0x1080 (4224) of command 0x8010 (verified: disassembly; the register names are open).
 * The second call is a tail call, so the original returns its result (the prototype in movie_audio.h is void). */
#include "movie_audio.h"

void spu_set_input_volume(int volume)
{
    sceSdRemote(1, 0x8010, 0xf80, volume);
    sceSdRemote(1, 0x8010, 0x1080, volume);
}
