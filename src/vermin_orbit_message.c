/* vermin_orbit_message 0x143420: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the message is a
 * switch whose cases break to one shared return 1 (the default returns vermin_message's), the damage is taken off
 * the health and read back before the test, and the record's timer and max_health are read through the +0x168
 * base).
 * The messages of an orbiting vermin. 10 (damage; data = the amount
 * as a 16-bit word) takes it off the health: the timer is then set to health x 5 / max_health, and at
 * 0 or below the vermin is deleted. 0x12 and 0x22 delete it. 0x23 puts it back to orbiting unless it
 * is dying. 0x4e: the sender is told (message 0x21) its owner's health x 10 + 0.5 (the armour
 * record's first word), or the vermin's own health without an armour record. The rest goes to
 * vermin_message (verified from the disassembly). The record's words are read through the +0x168
 * base: max_health at +0x18, timer at +0x20 (as vermin.h's Vermin has them). */
#include "vermin.h"

int vermin_orbit_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    char *record = ACTOR_DATA(actor);

    switch (message) {
    case MSG_HIT:
        {
            short health;

            ACTOR_HEALTH(actor) = ACTOR_HEALTH(actor) - *(unsigned short *)data;
            health = ACTOR_HEALTH(actor);
            if (health <= 0) {
                *(float *)(record + 0x20) = 0.0f;
                actor_delete(actor);
                break;
            }
            *(float *)(record + 0x20) = (float)health * 5.0f / (float)*(unsigned int *)(record + 0x18);
            break;
        }
    case 0x4e:
        {
            ActorArmor *armor = ACTOR_ARMOR(sender);
            int value;

            if (armor != 0)
                value = (int)((float)armor->max_health * 10.0f + 0.5f);
            else
                value = ACTOR_HEALTH(actor);
            actor_send_message(sender, actor, MSG_HEAL, value, 0);
            break;
        }
    case MSG_DELETE:
    case 0x22:
        actor_delete(actor);
        break;
    case 0x23:
        if (actor->update != vermin_state_dying)
            actor->update = vermin_state_orbit;
        break;
    default:
        return vermin_message(actor, sender, message, data, reply);
    }
    return 1;
}
