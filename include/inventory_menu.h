/* inventory_menu.h: the in-game menu's inventory pages (items, weapons,
 * combine): their cursor record and page input. Offsets from the
 * disassembly (verified) unless marked; page numbers from the port's
 * combine-rules.md and findings.md. */
#ifndef INVENTORY_MENU_H
#define INVENTORY_MENU_H
#include "rlh.h"
#include "screen.h"
#include "inventory.h"
#include "player.h"

/* The inventory pages' cursor (0x30fbc8), kept between openings. */
typedef struct InventoryMenu {
    short item_index;            /* +0x00 the item list's centre entry (verified) */
    short weapon_index;          /* +0x02 the weapon list's centre entry, a weapon order number (verified) */
    short part_count;            /* +0x04 combine parts chosen, 0 to 2 (verified: inventory_cursor_reset clears it) */
    short part_index[2];         /* +0x06 each part's list index (verified) */
    char pad_0a[0x02];           /* +0x0a alignment */
    int part_kind[2];            /* +0x0c each part's kind, 0xc weapon or 0x1c item (verified) */
    char unknown_14[0x02];       /* +0x14 nothing in the game's code touches it (inferred: no use by name or cast
                                  * found) */
    short item_scroll;           /* +0x16 cleared when there are no items (verified; role open) */
    short weapon_scroll;         /* +0x18 set to the weapon count - 1 when it is too small for weapon_index (verified; role open) */
    char pad_1a[0x02];           /* +0x1a alignment */
    int items_page;              /* +0x1c nonzero: the cursor is on the item list, set by screen10_cb4 and read by inventory_weapons_refresh (inferred: the port's page flag) */
    float item_slide;            /* +0x20 the items carousel's slide, 1.0 / -1.0 after a move, eased to 0 by 0.1 an update (verified) */
    float weapon_slide;          /* +0x24 the same for the weapons carousel (verified) */
} InventoryMenu;
extern InventoryMenu inventory_menu AT(0x30fbc8);

/* The menu view (the automap's camera record, automap_show's pointer): the
 * page being shown and the combine choice. */
typedef struct MenuView {
    RwMatrix matrix;             /* +0x00 the menu panel's placement: identity at z -0.44 (verified:
                                  * automap_camera_init, inv_quick_slots_draw renders with it) */
    int page;                    /* +0x40 0 map, 1 combine, 2 items, 3 weapons, 4 goals, 5 journal (verified: ingame_menu_input_*, inv_items_input) */
    int choice;                  /* +0x44 the combine choice, -1 none (verified: inventory_cursor_reset) */
    char pad_48[0x08];           /* +0x48 rounds the record to 0x50 bytes, its allocation (inferred) */
} MenuView;
/* The view, made on first use (automap_show must be called where the original calls it). */
#define MENU_VIEW() (*(MenuView **)automap_show())

#define MENU_PAGE_MAP     0
#define MENU_PAGE_COMBINE 1
#define MENU_PAGE_ITEMS   2
#define MENU_PAGE_WEAPONS 3
#define MENU_PAGE_GOALS   4
#define MENU_PAGE_JOURNAL 5

int inv_description_active(void);              /* 0x1787e0: R2 held with a weapon carried: the weapons page shows the description */
void inventory_list_rows(int *list);         /* 0x175ea0: the seven list entries around the cursor */
void inventory_cursor_reset(void);            /* 0x177280 */
int inventory_use_selected(void);             /* 0x1772e0 */
void inventory_set_weapon_cursor(int order);  /* 0x175dd8 */
void inventory_equip_selected_weapon(void);   /* 0x175df0 */
void inventory_weapons_refresh(void);   /* 0x178600: messages 39 to every carried weapon and item, 40 to the one under the cursor */
int inventory_select_item(Actor *item);       /* 0x175e38 */
int inv_items_input(void);                    /* 0x177590 */
int inv_combine_input(void);                  /* 0x1778c8 */
int inv_combine_accept(void);                 /* 0x177490: the combine page's Yes (the port's notes); 1 when it tried to combine, else 0 (verified: v0) */
void inventory_combine_attempt(void);         /* 0x177368: tries the chosen two items with message 0x25 */
/* The combine page's refusal flags, cleared by any press there (verified: inv_combine_input; the port's notes: combine-rules.md). */
extern int combine_limit_reached AT(0x40ff2c);   /* set by inventory_combine_attempt when the chip refuses: "Modification limit reached." */
extern int combine_merge_failed AT(0x40ff30);    /* set by inv_combine_accept when the recipe check fails: "Merge failed." */
extern char upgrade_value_format[] AT_ABS(0x40ff40);   /* "+ %d": a weapon's upgrade value in inv_info_draw's stat rows (verified bytes) */
void inv_info_draw(void);                        /* 0x178820: the inventory pages' information panel: a weapon's upgrade rows, or the item's or weapon's description */
int inv_weapons_input(void);                     /* 0x177da8: what inventory_use_selected returned on Cross, else 0 (verified) */
void inventory_draw_hook(int a0);                /* 0x177238: an empty hook (verified: a frame of 528 bytes and nothing else); screen10_draw passes it the word at 0x30fbf0 */
extern int inventory_draw_arg AT_ABS(0x30fbf0);      /* the word screen10_draw hands the draw hook, just past inventory_menu (role open) */
void screen10_draw(void);                        /* 0x177248 */
void screen24_input(void);                       /* 0x178458 */
void screen25_input(void);                       /* 0x1784a0 */
void screen26_input(void);                       /* 0x1784d8 */
void screen24_enter(void);                       /* 0x178520 */
void screen25_enter(void);                       /* 0x178578 */
void screen26_enter(void);                       /* 0x1785d0 */
void screen27_enter(void);                       /* 0x179f88 */
void screen27_input(void);                       /* 0x179fb8 */
void screen28_enter(void);                       /* 0x179ff0 */
void screen28_input(void);                       /* 0x17a020 */
void screen29_enter(void);                       /* 0x17a058 */
void screen29_input(void);                       /* 0x17a0b8 */
void screen16_input(void);                       /* 0x179208 */
void screen16_enter(void);                       /* 0x179240 */
void screen10_enter(void);                       /* 0x178758 */
void screen10_exit(void);                        /* 0x1787a0 */
void screen10_cb4(void);                         /* 0x1787d0 */
extern char *inventory_help_text AT(0x40fc3c);   /* the pointer to the inventory's help line "Inventory: Up/Dn/Lt/Rt move, X - ..." that screen10_enter and screen10_exit pass the banner panel (verified use; the string is the Ghidra symbol's) */

#endif
