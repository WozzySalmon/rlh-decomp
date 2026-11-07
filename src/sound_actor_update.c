/* sound_actor_update 0x12b468: starts and stops a sound actor's sound as
 * sound_actor_active says, and repeats it after a random delay, choosing
 * among its slots (sequentially, or at random for repeat mode 2 or more
 * with the multi flag). */
#include "gameplay.h"
#include "rand.h"

void sound_actor_update(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)((char *)actor + 0x168);
    int i;

    if (sound_actor_active(actor)) {
        if (!s->playing) {
            s->handle = actor_play_sound(s->sound, actor, 0, s->play_arg, s->play_arg_a, s->play_arg_b);
            trigger_set(s->start_trigger, 1);
            trigger_set(s->stop_trigger, 0);
            s->playing = 1;
            if (s->repeat)
                s->timer = rand_float_range(s->gap_min, s->gap_max);
        }
    } else if (s->playing) {
        actor_sound_stop(s->handle, s->fade);
        actor_sound_stop(s->handle2, s->fade);
        s->handle = 0;
        s->handle2 = 0;
        trigger_set(s->start_trigger, 0);
        s->playing = 0;
    }
    if (!s->playing || !s->repeat)
        return;
    s->timer = s->timer - 0.033333335f;
    if (!(s->timer < 0.0f))
        return;
    if (s->stop_on_repeat)
        actor_sound_stop(s->handle2, s->fade);
    if (s->multi && s->repeat >= 2) {
        do {
            i = rand_index(8);
        } while (i == s->slot || s->slots[i] == 0);
        s->slot = i;
    } else {
        do {
            i = s->slot + 1;
            if (i < 0)
                i = 8;
            else if (8 < i)
                i = 0;
            s->slot = i;
        } while (s->slots[i] == 0);
    }
    s->handle2 = actor_play_sound(s->slots[s->slot], actor, 0, s->play_arg, s->play_arg_a, s->play_arg_b);
    s->timer = rand_float_range(s->gap_min, s->gap_max);
}
