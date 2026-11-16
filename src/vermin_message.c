/* vermin_message 0x1424f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two message
 * tests are a switch with its case bodies after the tree, and actor_take_damage takes the vermin's armour (+0x184)
 * as its fifth argument, which needs the proposal's actor.h line).
 * Message 10 (damage, data = {amount, type}) is passed on to the attached-to actor when it has an owner (the
 * attachment's parent's own parent word +0x10 of the record; role inferred), else taken by the vermin itself and
 * the vermin is deleted when its health runs out; 0x12 deletes it. Returns 1 when handled, else 0. A switch, not
 * two ifs: the original's bodies sit after the compare tree and `return 0` between them (verified: the layout).
 * actor_take_damage's fifth argument is the vermin's armour, which the original loads with `lw t0,388(s0)`
 * in the jal's delay slot (needs the header line below). */
#include "vermin.h"
#include "attach.h"

int vermin_message(Actor *vermin, Actor *sender, int message, void *data, void *reply)
{
    int *hit = (int *)data;

    switch (message) {
    case MSG_HIT: {
        Attach *attach = (Attach *)vermin->attach;

        if (attach && attach->parent) {
            actor_send_message(attach->parent, vermin, MSG_HIT, (int)data, reply);
            return 1;
        }
        actor_take_damage(vermin, sender, hit[0], hit[1], ((Vermin *)vermin)->armour);
        if (ACTOR_HEALTH(vermin) <= 0)
            actor_delete(vermin);
        return 1;
    }
    case MSG_DELETE:
        actor_delete(vermin);
        return 1;
    }
    return 0;
}
