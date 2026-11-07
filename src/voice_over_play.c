/* voice_over_play 0x155b70: starts voice-over `id` (sound 6000 + id, group
 * 0x1f), stopping the one playing. With a position it plays there; with an
 * actor (and no position) it plays on the actor, owned by the actor's
 * serial and with flag 4 set so one playing is reused; else it is a plain
 * sound with a fresh serial. Returns the handle and ducks group 0x1f. */
#include "actor.h"
#include "sound.h"
#include "system.h"

void *memset(void *s, int c, unsigned int n);

#define VOICE_GROUP 0x1f
#define FLAGS_POSITION 0x802     /* bit 1 and bit 11 (verified from the 64-bit or/and mask) */
#define FLAGS_ACTOR    0x803     /* with bit 0 */

int voice_over_play(int id, RwV3d *position, Actor *actor)
{
    SoundDescriptor d;
    int owner;
    RwV3d *at;

    if (voice_over_handle != 0)
        voice_over_stop(voice_over_handle);
    memset(&d, 0, sizeof(d));
    d.sound = id + 6000;
    d.group = VOICE_GROUP;
    if (position != 0) {
        d.flags = FLAGS_POSITION;
        owner = sound_serial;
        sound_serial = owner + 1;
        at = position;
        actor = 0;
    } else if (actor != 0) {
        d.flags = FLAGS_ACTOR;
        at = 0;
        owner = actor->serial;
    } else {
        at = 0;
        owner = sound_serial;
        sound_serial = owner + 1;
    }
    voice_over_handle = sound_play_descriptor(&d, (int)actor, at, owner);
    if (voice_over_handle != 0)
        sound_duck_apply(d.group);
    return voice_over_handle;
}
