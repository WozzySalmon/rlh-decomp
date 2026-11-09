/* movie_player_init 0x1023a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the movie-player entity: a tail call of scriptent_init_common, which arms it (verified: disassembly). */
#include "scriptent.h"

void movie_player_init(Actor *actor)
{
    scriptent_init_common(actor);
}
