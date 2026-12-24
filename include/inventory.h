/* inventory.h: the player's item table, and the item and inventory calls
 * of 0x1b3b20-0x1b4300. The weapon tables (weapon_slots, ammo_reserve,
 * weapon_class_slots) are in weapon.h. Offsets from the disassembly
 * (verified) unless marked. */
#ifndef INVENTORY_H
#define INVENTORY_H
#include "rlh.h"
#include "weapon.h"

#define INVENTORY_ITEM_SLOTS 40   /* slots of the item table (verified: bound in inventory_count) */

/* The items held other than weapons, packed from slot 0 with no gaps
 * (verified: inventory_remove closes the gap; inventory_count stops at the
 * first empty slot). Every item is laid out like a Weapon in the words
 * used here: the template id at +0x174 and a stack count at +0x17c. */
extern Weapon *item_table[INVENTORY_ITEM_SLOTS] AT(0x2b8a00);

/* item_table, weapon_slots (0x2b8aa0, 40 words after it) and ammo_reserve (0x2b8af0) as one record: cheat_weapon_held,
 * inventory_take_into_slot, inventory_weapon_count and player_reload reach them from item_table's base (one base
 * register, the offsets in the loads; inferred from their words). Cast item_table to it. */
struct ItemAndWeaponTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];
    Weapon *weapons[WEAPON_TYPE_COUNT];   /* weapon_slots */
    int ammo_reserve[WEAPON_TYPE_COUNT];   /* 0x2b8af0 */
    int class_slots[3];                    /* weapon_class_slots, 0x2b8b40 (inventory_list_rows reaches it from item_table's base) */
};

/* The item templates: 0x100 bytes each, the id at +0xc (verified: item_template_find). */
struct ItemTemplate;
extern struct ItemTemplate *item_templates AT(0x410a00);
extern unsigned short item_template_count AT(0x410a04);

/* Weapon-type range inventory_remove / inventory_find treat as weapons:
 * 0x11e-0x133 (verified bounds; 0x11e is not a weapon type, role open). */

Weapon *inventory_take(Weapon *item);                  /* 0x1b3b20 */
void inventory_clear(void);   /* 0x1b39c0: empties the item and weapon tables and frees the class slots, without freeing actors (inferred) */
Weapon *inventory_add_item(Weapon *item);   /* 0x1b3bd8 */
void inventory_remove(Weapon *item);                   /* 0x1b3c80 */
int inventory_is_storable(Actor *actor);               /* 0x1b3e60 */
int item_class_for_type(int type);                     /* 0x1b3ed8 */
Actor *item_spawn(int type);                           /* 0x1b3fd8 */
void inventory_free_all(void);   /* 0x1b3a58: frees every inventory item (called by persist_reset on a fresh start; inferred from the name) */
int inventory_count(void);                             /* 0x1b4080 */
int inventory_weapon_count(void);   /* 0x1b40d0 */
Weapon *inventory_item_at(int slot);                   /* 0x1b4110 */
Weapon *inventory_weapon_by_order(int order);          /* 0x1b4128 */
int inventory_item_slot(Weapon *item);   /* 0x1b4170 */
unsigned char inventory_index_of(Weapon *item);   /* 0x1b4178: the item table slot holding item, 0 when none (verified) */
void inventory_replace(Weapon *old_item, Weapon *new_item);   /* 0x1b4318: puts new_item in the slot old_item holds (arguments inferred from merge_items' one call) */
int inventory_load_item(Weapon **slot, char *buffer, int mode);   /* 0x1b4670: reads one saved item (class, type), recreates it at the player, stores the actor in *slot; returns the bytes read (inferred) */
int inventory_load(char *buffer, int mode);   /* 0x1b4928: reads the weapon and item tables from a save buffer; returns the bytes read (inferred) */
void inventory_release_anims(void);   /* 0x1b4540: frees the model instance of every weapon and item held (inferred) */
void inventory_relink(void);   /* 0x1b43c0: after a level load, re-binds each held weapon and item to its model, dropping those whose model has no clump (inferred) */
Weapon *inventory_find_item(int type);                 /* 0x1b41c8 */
Weapon *inventory_find_weapon(int type);               /* 0x1b4230 */
int inventory_find(int item);   /* 0x1b4278 (script.h declares it too) */
int inventory_combines_with(Weapon *item, Weapon *weapon);   /* 0x1b3900: nonzero when the item can be fitted to the weapon (inferred: inv_combine_accept) */
int inventory_recipe_matches(Weapon *first, Weapon *second);   /* 0x1b3960: nonzero when the two items make a recipe (inferred: inv_combine_accept) */

#endif
