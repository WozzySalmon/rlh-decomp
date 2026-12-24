/* player_serialize 0x137218: byte for byte the original's (match_check.py: MATCH, 2026-12-24, each word saved by an
 * inline helper that returns the buffer past it, which gives the compiler's expression table the original's size and
 * four values the original's stack slots).
 * Saves or loads the player (mode bit 1 loads,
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

/* A field of the player's data block, named through Player: base is actor + 0x168. */
#define PD(field) (DATA_OWNER(Player, base)->field)

/* One word, and the buffer moved past it. An inline function of the original's (inferred: with the calls written out, the
 * compiler sees 16 instructions fewer and gives four values other stack slots). */
static __inline__ char *serialize_next_u32(void *v, char *buffer, int mode)
{
    return buffer + serialize_u32(v, buffer, mode);
}

int player_serialize(Player *p, int mode, char *buffer)
{
    char *base;
    char *start = buffer;
    int loading = mode & 2;
    unsigned int bits0;
    unsigned int bits1;
    unsigned int i;

    bits0 = 0;
    bits1 = 0;
    if (!loading) {
        unsigned int bit = 1;

        for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
            if (weapon_enabled[i].primary)
                bits0 += bit;
            if (weapon_enabled[i].alternate)
                bits1 += bit;
            bit <<= 1;
        }
    }
    base = ACTOR_DATA(p);
    buffer = serialize_next_u32(&p->saved_190, buffer, mode);
    buffer = serialize_next_u32(&p->weapon, buffer, mode);
    buffer = serialize_next_u32(&p->weapon_type, buffer, mode);
    buffer = serialize_next_u32(&p->saved_1f4, buffer, mode);
    buffer = serialize_next_u32(&p->saved_17c, buffer, mode);
    buffer = serialize_next_u32(&p->saved_228, buffer, mode);
    buffer = serialize_next_u32(&p->saved_224, buffer, mode);
    buffer = serialize_next_u32(&p->actor.model, buffer, mode);
    buffer = serialize_next_u32(&weapon_class_slots[0], buffer, mode);
    buffer = serialize_next_u32(&weapon_class_slots[1], buffer, mode);
    buffer = serialize_next_u32(&weapon_class_slots[2], buffer, mode);
    buffer = serialize_next_u32(&player_switch_lock, buffer, mode);
    buffer = serialize_next_u32(&bits0, buffer, mode);
    buffer = serialize_next_u32(&bits1, buffer, mode);
    if (mode & 8) {
        buffer += serialize_actor_base(&p->actor, buffer, mode);
        buffer = serialize_next_u32(&p->saved_180, buffer, mode);
    }
    if (loading) {
        unsigned int bit;

        if (p->actor.model == 8)
            actor_change_model(&p->actor, 8);
        p->stats[1] = (unsigned short)PD(saved_228);
        p->stats[0] = (unsigned short)PD(saved_180);
        if (PD(weapon) != 0)
            PD(weapon) = (Weapon *)inventory_find(PD(weapon_type));
        bit = 1;
        for (i = 0; i < WEAPON_TYPE_COUNT; i++) {
            weapon_enabled[i].primary = (bits0 & bit) != 0;
            weapon_enabled[i].alternate = (bits1 & bit) != 0;
            bit <<= 1;
        }
    }
    buffer += journal_serialize(buffer, mode);
    return buffer - start;
}
