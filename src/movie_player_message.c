/* movie_player_message 0x102328: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The movie player's message handler:
 * message 0x29 (fire) plays the movie (movie_player_fire 0x102280, an
 * unnamed-in-batch routine called with the actor only); any other goes to
 * the common "use" entity handler. Returns 1 for 0x29. */
#include "scriptent.h"

int movie_player_message(Actor *actor, int sender, int message, void *data, void *data2)
{
    if (message == 0x29) {
        movie_player_fire(actor);
        return 1;
    }
    return scriptent_use_message(actor, sender, message, data, data2);
}
