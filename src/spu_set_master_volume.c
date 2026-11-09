/* spu_set_master_volume 0x156cf8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the SPU master volume of both cores through libsd's remote call: for core
 * 0 and 1, registers 0x980 + core and 0xa80 + core of command 0x8010 get the volume (verified: disassembly; the
 * register names are open). */
#include "movie.h"
#include "movie_audio.h"

void spu_set_master_volume(int volume)
{
    int core;

    for (core = 0; core < 2; core++) {
        sceSdRemote(1, 0x8010, core | 0x980, volume);
        sceSdRemote(1, 0x8010, core | 0xa80, volume);
    }
}
