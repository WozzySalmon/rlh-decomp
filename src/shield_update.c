/* shield_update 0x130098: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 57 words, original 57; schedule only: the original loads the owner (lw a0,56(s1)) before building the two float constants, ours after them, and ors the flag in v0/v1 where ours uses v1/v0; tried locals, macros, order)
 * Per-frame update of a shield actor (verified: disassembly; roles inferred from the port's note). On the first update
 * (flag 2) it finds its owner by the declared index in data +0x14 (-1: none) into data +0x38 and attaches a shield effect to
 * the owner's first atomic. With no owner it deletes itself. Otherwise it asks the owner for its position (message 126),
 * sets flags2 0x40000 and moves its body there. */
#include "gameplay.h"
#include "anim.h"
#include "model.h"
#include "script_actions.h"
#include "player.h"

void shield_update(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    RwV3d pos;
    void *atomic;

#define OWNER (*(Actor **)(d + 0x38))

    if (actor->flags & 2) {
        if (*(int *)(d + 0x14) != -1) {
            OWNER = actor_by_decl_index(*(int *)(d + 0x14));
            if (OWNER) {
                atomic = model_first_atomic(OWNER->anim->clump);


                shield_effect_attach(0.03f, 0.2f, OWNER, atomic, 0x80ff8080, 8);
            }
        } else {
            OWNER = 0;
        }
    }
    if (OWNER == 0) {
        actor_delete(actor);
        return;
    }
    (void)actor_send_message(OWNER, actor, 126, (int)&pos, 0);
    actor->flags2 |= 0x40000;
    actor_set_body_position(actor, &pos);
}
