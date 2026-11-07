/* vermin_orbit_message 0x143420: the messages of an orbiting vermin. 10 (damage; data = the amount
 * as a 16-bit word) takes it off the health: the timer is then set to health x 5 / max_health, and at
 * 0 or below the vermin is deleted. 0x12 and 0x22 delete it. 0x23 puts it back to orbiting unless it
 * is dying. 0x4e: the sender is told (message 0x21) its owner's health x 10 + 0.5 (the armour
 * record's first word), or the vermin's own health without an armour record. The rest goes to
 * vermin_message (verified from the disassembly). */
#include "vermin.h"

int vermin_orbit_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    Vermin *vermin = (Vermin *)actor;

    if (message == 0x22 || message == 0x12) {
        actor_delete(actor);
        return 1;
    }
    if (message == 10) {
        short health = (unsigned short)ACTOR_HEALTH(actor) - *(unsigned short *)data;

        ACTOR_HEALTH(actor) = health;
        if (health > 0) {
            vermin->timer = (float)health * 5.0f / (float)vermin->max_health;
            return 1;
        }
        vermin->timer = 0.0f;
        actor_delete(actor);
        return 1;
    }
    if (message == 0x23) {
        if (actor->update != vermin_state_dying)
            actor->update = vermin_state_orbit;
        return 1;
    }
    if (message == 0x4e) {
        ActorArmor *armor = ACTOR_ARMOR(sender);
        int value;

        if (armor != 0)
            value = (int)((float)armor->max_health * 10.0f + 0.5f);
        else
            value = ACTOR_HEALTH(actor);
        actor_send_message(sender, actor, 0x21, value, 0);
        return 1;
    }
    return vermin_message(actor, sender, message, data, reply);
}
