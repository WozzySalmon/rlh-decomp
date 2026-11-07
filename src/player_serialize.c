/* player_serialize 0x137218: saves or loads the player (mode bit 1 loads,
 * bit 3 (8) includes the actor base and +0x180). Fields in order: +0x190,
 * the held weapon, its type, +0x1f4, +0x17c, +0x228, +0x224, the model,
 * the three weapon-class slots, the switch lock, the weapon enable flags
 * packed as two bit masks, then (mode 8) the actor base and +0x180, and
 * the journal. After a load: the model is forced to 8, two shorts go to
 * the stat block, the weapon is looked up again by its type, and the enable
 * table is unpacked. Returns the bytes used. */
#include "player.h"
#include "save.h"
#include "inventory.h"
#include "journal.h"

int player_serialize(Player *p, int mode, char *buffer)
{
    char *start = buffer;
    int loading = mode & 2;
    unsigned int bits[2];
    int i;

    bits[0] = 0;
    bits[1] = 0;
    if (!loading) {
        unsigned int bit = 1;

        for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
            if (weapon_enabled[i].primary)
                bits[0] += bit;
            if (weapon_enabled[i].alternate)
                bits[1] += bit;
            bit <<= 1;
        }
    }
    buffer += serialize_u32(&p->saved_190, buffer, mode);
    buffer += serialize_u32(&p->weapon, buffer, mode);
    buffer += serialize_u32(&p->weapon_type, buffer, mode);
    buffer += serialize_u32(&p->saved_1f4, buffer, mode);
    buffer += serialize_u32(&p->saved_17c, buffer, mode);
    buffer += serialize_u32(&p->saved_228, buffer, mode);
    buffer += serialize_u32(&p->saved_224, buffer, mode);
    buffer += serialize_u32(&p->actor.model, buffer, mode);
    buffer += serialize_u32(&weapon_class_slots[0], buffer, mode);
    buffer += serialize_u32(&weapon_class_slots[1], buffer, mode);
    buffer += serialize_u32(&weapon_class_slots[2], buffer, mode);
    buffer += serialize_u32(&player_switch_lock, buffer, mode);
    buffer += serialize_u32(&bits[0], buffer, mode);
    buffer += serialize_u32(&bits[1], buffer, mode);
    if (mode & 8) {
        buffer += serialize_actor_base(&p->actor, buffer, mode);
        buffer += serialize_u32(&p->saved_180, buffer, mode);
    }
    if (loading) {
        unsigned int bit = 1;

        if (p->actor.model != 8)
            actor_change_model(&p->actor, 8);
        p->stats[1] = (unsigned short)p->saved_228;
        p->stats[0] = (unsigned short)p->saved_180;
        if (p->weapon != 0)
            p->weapon = (Weapon *)inventory_find(p->weapon_type);
        for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
            weapon_enabled[i].primary = (bits[0] & bit) != 0;
            weapon_enabled[i].alternate = (bits[1] & bit) != 0;
            bit <<= 1;
        }
    }
    buffer += journal_serialize(buffer, mode);
    return buffer - start;
}
