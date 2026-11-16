/* timer_expire 0x104c98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a local pointer to each
 * id array (int *sounds = d->sound) makes the original's base build once into a1 (addiu a1,s0,84; addu a0,a0,a1)
 * instead of folding the offset into the load).
 * The timer fires: plays a random one of its sounds or voice-overs (or starts its movie, else ends the movie
 * trigger), rumbles, sets its output trigger. */
#include "timer.h"
#include "system.h"
#include "weapon.h"
#include "screen.h"


void timer_expire(Actor *actor)
{
    TimerData *d = TIMER_DATA(actor);
    Actor *target = actor_by_decl_index(d->actor_decl);
    int id;

    if (d->sound[0] || d->sound[1] || d->sound[2]) {
        int *sounds = d->sound;
        id = sounds[rand() % 3];
        if (id)
            actor_play_sound(id, target, 0, 0.0f, 0.0f, 0);
    } else if (d->voice_over[0] || d->voice_over[1] || d->voice_over[2]) {
        int *voices = d->voice_over;
        id = voices[rand() % 3];
        if (id)
            voice_over_play(id, 0, 0);
    } else if (d->movie) {
        if (file_exists(movie_names[d->movie]))
            movie_play(movie_names[d->movie], 1);
        else
            movie_finish_trigger(d->trigger_out);
    }
    if (d->rumble)
        rumble_large(0, d->rumble, d->rumble_seconds, d->rumble_arg);
    trigger_set(d->trigger_out, 1);
    debug_printf("Timer fired\n");
}
