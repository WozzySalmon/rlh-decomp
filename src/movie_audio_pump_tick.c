/* movie_audio_pump_tick 0x159328: A tail call of movie_audio_pump_to_iop on the soundtrack's stream record at 0x2dbf78
 * (verified: disassembly). */
#include "movie.h"
#include "ring_buffer.h"

void movie_audio_pump_tick(void)
{
    movie_audio_pump_to_iop(&movie_audio_stream);
}
