/* vermin_message 0x1424f0: message 10 (damage, data = {amount, type}) is passed on to the attached-to actor when it has an owner (the attachment's parent's own parent word +0x10 of the record; role inferred), else taken by the vermin itself and the vermin is deleted when its health runs out; 0x12 deletes it. Returns 1 when handled, else 0. */
#include "vermin.h"
#include "attach.h"

int vermin_message(Actor *vermin, Actor *sender, int message, void *data, void *reply)
{
    int *hit = (int *)data;

    if (message == 10) {
        Attach *attach = (Attach *)vermin->attach;

        if (attach && attach->parent) {
            actor_send_message(attach->parent, vermin, 10, (int)data, reply);
            return 1;
        }
        actor_take_damage(vermin, sender, hit[0], hit[1]);
        if (ACTOR_HEALTH(vermin) <= 0)
            actor_delete(vermin);
        return 1;
    }
    if (message == 18) {
        actor_delete(vermin);
        return 1;
    }
    return 0;
}
