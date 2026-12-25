/* movie_player_fire 0x102280: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fires a movie player: sets its trigger (data +0x3c), prints a debug line, and if word +0x14 is zero sets it to
 * 255; plays the movie named by movie_names[data +0x38] when its file exists, else calls movie_finish_trigger
 * with data +0x1c (verified: disassembly; roles inferred). */
#include "scriptent.h"
#include "timer.h"
#include "screen.h"
#include "system.h"

typedef struct MoviePlayerData {
    char unknown_00[0x14];       /* words 0-4: movie_player_fire does not read them (verified) */
    int played;                  /* +0x14 zero until the movie has been started (then 255) (verified use) */
    int unknown_18;              /* word 6: movie_player_fire does not read them (verified) */
    int finish_trigger;          /* +0x1c passed to movie_finish_trigger when the movie is not played (verified) */
    char unknown_20[0x18];       /* words 8-13: movie_player_fire does not read them (verified) */
    int movie;                   /* +0x38 index into movie_names (verified) */
    int trigger;                 /* +0x3c trigger set at once (verified) */
} MoviePlayerData;

void movie_player_fire(Actor *actor)
{
    MoviePlayerData *d = (MoviePlayerData *)ACTOR_DATA(actor);

    trigger_set(d->trigger, 1);
    debug_printf("Activating movie player for movie #%d.\n", d->movie);
    if (d->played == 0)
        d->played = 255;
    if (file_exists(movie_names[d->movie])) {
        movie_play(movie_names[d->movie], 1);
        return;
    }
    movie_finish_trigger(d->finish_trigger);
}
