/* shield_update 0x130098: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since a $2 pin on the
 * flags2 or-value (nudge) gives the original's v0/v1 split).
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
    char *d = ACTOR_DATA(actor);
    RwV3d pos;
    void *atomic;

#define OWNER (*(Actor **)(d + 0x38))

    if (actor->flags & 2) {
        if (*(int *)(d + 0x14) != -1) {
            OWNER = actor_by_decl_index(*(int *)(d + 0x14));
            if (OWNER) {
                atomic = model_first_atomic(OWNER->anim->clump);


                shield_effect_attach(OWNER, atomic, 0x80ff8080, 8, 0.03f, 0.2f);
            }
        } else {
            OWNER = 0;
        }
    }
    if (OWNER == 0) {
        actor_delete(actor);
        return;
    }
    (void)actor_send_message(OWNER, actor, MSG_AIM_POINT, (int)&pos, 0);
    {
        register unsigned int fl asm("$2"); /* nudge: original ors in v0 */
        fl = actor->flags2;
        fl |= 0x40000;
        actor->flags2 = fl;
    }
    actor_set_body_position(actor, &pos);
}
