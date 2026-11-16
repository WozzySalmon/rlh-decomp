/* actor_detach_from_parent 0x192a20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * writing the attached-child field as Actor * (its real type, a different alias set from the header macro's struct
 * Actor * in GCC 2.9) makes the compiler reload attach->parent after the store, and the copy of the actor waits
 * for the branch's delay slot).
 * Detaches an attached actor from its
 * parent: clears the parent's attached-child link and releases the
 * attachment. */
#include "attach.h"

void actor_detach_from_parent(Actor *actor)
{
    Attach *attach = actor->attach;

    if (attach == 0)
        return;
    /* Actor * here, not the header macro's struct Actor *: GCC 2.9 gives the two spellings different alias sets,
     * and only this one reloads attach->parent after the store, as the original does (the reload lands in the
     * tail jump's delay slot). */
    ACTOR_FIELD(attach->parent, Actor *, 0x278) = 0;
    attach_release(attach->parent, actor);
}
