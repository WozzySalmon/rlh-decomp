/* platform_serialize 0x1cf270: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads a platform: the actor base,
 * then moving, rate, remaining, and the references to its previous, target
 * and current stops. On a load (mode bit 1) with a current stop, flag
 * 2 of the actor's flags is cleared. Returns the bytes used (verified). */
#include "platform.h"
#include "save.h"

int platform_serialize(Actor *actor, int mode, char *buffer)
{
    PlatformData *d = PLATFORM(actor);
    char *start = buffer;

    buffer += serialize_actor_base(actor, buffer, mode);
    buffer += serialize_u32(&d->moving, buffer, mode);
    buffer += save_word(&d->rate, buffer, mode);
    buffer += save_word(&d->remaining, buffer, mode);
    buffer += serialize_block(&d->previous_stop, buffer, mode);
    buffer += serialize_block(&d->target_stop, buffer, mode);
    buffer += serialize_block(&d->current_stop, buffer, mode);
    if ((mode & 2) && d->current_stop)
        actor->flags &= ~2;
    return buffer - start;
}
