/* examine_fire 0x101968: the examine object fires: clears its trigger, picks a voice-over (the first on the first
 * play, then one of the other two at random, falling back to the other), plays it, and tells the receiver once
 * (message 0x42). */
#include "container.h"
#include "system.h"

void examine_fire(Actor *actor)
{
    ExamineData *d = EXAMINE_DATA(actor);
    int voice;
    Actor *target;

    if (d->voice[0]) {
        trigger_set(d->flag_a, 0);
        if (d->played == 0) {
            debug_printf("Examine triggered: first play\n");
            voice = d->voice[0];
            d->played = 1;
        } else {
            if (!(rand() & 1)) {
                voice = d->voice[2];
                if (voice == 0)
                    voice = d->voice[1];
                debug_printf("Examine triggered: second play, 2nd choice\n");
            } else {
                voice = d->voice[1];
                if (voice == 0)
                    voice = d->voice[2];
                debug_printf("Examine triggered: second play, 1st choice\n");
            }
        }
        if (actor_by_decl_index(d->speaker_decl) == 0)
            debug_printf("WARNING: No actor assigned to examine object ActorPlayingSound field\n");
        else if (voice != 0)
            voice_over_play(voice, 0, 0);
    }
    if (d->fires_message) {
        if (d->sent_decl == -1 || d->near_decl == -1)
            return;
        target = actor_by_decl_index(d->near_decl);
        if (!target)
            return;
        actor_send_message(target, 0, 0x42, 0, 0);
        d->sent_decl = -1;
    }
}
