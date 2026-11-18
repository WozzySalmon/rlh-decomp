/* sound_actor_update 0x12b468: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the slots
 * pointer local, two index locals and the clamp's last local give the original's registers, addu order and clamp).
 * Starts and stops a sound actor's sound as
 * sound_actor_active says, and repeats it after a random delay, choosing
 * among its slots (sequentially, or at random for repeat mode 2 or more
 * with the multi flag). Matching is shaping only: the `slots` pointer local (no pointer field in the address, so the
 * original's index-first `addu`), its assignment just before the `multi` test (its `addiu` sits in that branch's
 * delay slot), two index locals (i random, n sequential: one register otherwise), the clamp's 8 in a `last` local
 * (a literal folds to `slti` + `movz`; the original has `slt` + `movn`), and the clamp's arms as `if (n >= 0)` with
 * the negative case last (the original's `bltz` puts `n = last` out of line). */
#include "gameplay.h"
#include "rand.h"

void sound_actor_update(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)(ACTOR_DATA(actor));
    int i, n;
    int *slots;

    if (sound_actor_active(actor)) {
        if (!s->playing) {
            s->handle = actor_play_sound(s->sound, actor, 0, s->play_arg_a, s->play_arg_b, s->play_arg);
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
    slots = s->slots;
    if (s->multi && s->repeat >= 2) {
        do {
            i = rand_index(8);
        } while (i == s->slot || slots[i] == 0);
        s->slot = i;
    } else {
        int last = 8;

        do {
            n = s->slot + 1;
            if (n >= 0) {
                if (last < n)
                    n = 0;
            } else {
                n = last;
            }
            s->slot = n;
        } while (slots[n] == 0);
    }
    s->handle2 = actor_play_sound(slots[s->slot], actor, 0, s->play_arg_a, s->play_arg_b, s->play_arg);
    s->timer = rand_float_range(s->gap_min, s->gap_max);
}
