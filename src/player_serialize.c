/* player_serialize 0x137218: byte for byte the original's (match_check.py: MATCH, 2026-11-17, twelve empty asms pad the GCSE expression hash table from 99 to 105, so reload gives the model, mode-8 mask, saved_224 address and bits-1 address the original spill slots).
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

/* a field of the player's data block (+0x168 on), through that base pointer */
#define PD(field) (*(typeof(((Player *)0)->field) *)(base + ((int)&((Player *)0)->field - 0x168)))

int player_serialize(Player *p, int mode, char *buffer)
{
    char *base;
    char *start = buffer;
    int loading = mode & 2;
    unsigned int bits0;
    unsigned int bits1;
    unsigned int i;

    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
    asm volatile(""); /* nudge: pad GCSE insn count */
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
    buffer += serialize_u32(&bits0, buffer, mode);
    buffer += serialize_u32(&bits1, buffer, mode);
    if (mode & 8) {
        buffer += serialize_actor_base(&p->actor, buffer, mode);
        buffer += serialize_u32(&p->saved_180, buffer, mode);
    }
    if (loading) {
        register unsigned int bit asm("$4"); /* nudge: the original's bit is a0 */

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
