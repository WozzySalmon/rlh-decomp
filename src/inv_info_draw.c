/* inv_info_draw 0x178820: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the chip-row
 * test is written with the second row first, so the merged chip index lands in v0 and the filled count and
 * matrix base take the original's s3 and s2).
 * The inventory pages' information panel. It places
 * the menu's model matrix (a 0.2 scale of a quarter turn about x and y), then
 * for the weapon page shows the weapon's upgrade rows, Damage, Clip and Burst:
 * one chip per two points between the item template's value and its maximum,
 * the chips up to the weapon's own value in their filled model and the rest in
 * the empty one, each row with its label and its "+ %d" value; with R2 held
 * (inv_description_active) it shows the weapon's description instead. The item
 * page shows the item's description the same way. (Read from the words;
 * verified: the page tests, the stat pairs, the models and the text calls;
 * inferred: which row is which statistic, from weapon.h's field names.) */
#include "camera_actor.h"
#include "inventory_menu.h"
#include "item.h"
#include "strings.h"
#include "ui_draw.h"
#include "system.h"

/* A weapon's stats, read two ways: from its data block at actor +0x168 (the
 * offsets are relative to the block, the Weapon offset in the comment) and
 * from its item template, whose 0x100-byte record holds the same words at the
 * same offsets (verified: every load's offset; cheat_bolt_thrower_mod_chips
 * declares this block view too). */
typedef struct WeaponStats {
    char unknown_00[0x2c];       /* +0x00 Weapon's fields (include/weapon.h) +0x168 to +0x193, not used here (verified) */
    int damage;                  /* +0x2c = Weapon.damage */
    char unknown_30[0x14];       /* +0x30 Weapon's fields (include/weapon.h) +0x198 to +0x1ab, not used here (verified) */
    int capacity;                /* +0x44 = Weapon.capacity */
    int burst_limit;             /* +0x48 = Weapon.burst_limit */
    char unknown_4c[0x40];       /* +0x4c Weapon's fields (include/weapon.h) +0x1b4 to +0x1f3, not used here (verified) */
    int max_damage;              /* +0x8c = Weapon.max_damage */
    int max_capacity;            /* +0x90 = Weapon.max_capacity */
    int max_burst_limit;         /* +0x94 = Weapon.max_burst_limit */
} WeaponStats;

void inv_info_draw(void)
{
    RwMatrix matrix;             /* the chips' placement in the menu's viewer */
    RwMatrix turn_x;
    RwMatrix turn_y;
    char value[16];
    Weapon *item;
    WeaponStats *block;
    WeaponStats *tpl;
    float *m;
    float x0 = 0.08f;            /* the first chip's x */
    float step = 0.015f;         /* the chips' spacing */
    int degrees = 90;            /* the rotation, in degrees: the game's steps are 2048 to a turn */
    int count;
    int i;
    int filled;                  /* the chips filled up to the weapon's own value: s3 in the original */
    int j;

    font_current = 0;
    matrix_identity(&matrix);
    m = (float *)&matrix;
    m[0] = 0.2f;
    m[5] = 0.2f;
    m[10] = 0.2f;
    m[15] = 0.2f;
    matrix_rotation_x(&turn_x, degrees * 2048 / 360);
    matrix_rotation_y(&turn_y, degrees * 2048 / 360);
    matrix_multiply(&turn_x, &turn_y, &turn_x);
    matrix_multiply(&matrix, &matrix, &turn_x);
    matrix.pos.x = x0;
    matrix.pos.y = 0.0205f;
    matrix.pos.z = -0.44f;

    if (MENU_VIEW()->page == MENU_PAGE_ITEMS)
        item = inventory_item_at(inventory_menu.item_index);
    else
        item = inventory_weapon_by_order(inventory_menu.weapon_index);

    if (item == 0)
        return;
    block = (WeaponStats *)(ACTOR_DATA(item));
    if (block == 0)              /* the original tests the address it just built */
        return;

    if (MENU_VIEW()->page == MENU_PAGE_WEAPONS) {
        tpl = (WeaponStats *)item_template_find(item->actor.type);
        if (inv_description_active()) {
            text_set_clip(185, 310, 350, 615);
            text_from_fb_x(310, 185);
            text_layout(string_lookup(item_descriptions, item->actor.type - 109),
                        0, 0, 1, 0, 1.0f);
        } else {
            text_set_clip(10, 10, 438, 630);
            count = (tpl->max_damage - tpl->damage) / 2;
            if (count > 0) {
                filled = (block->damage - tpl->damage) / 2;
                for (i = 0; i < count; i++) {
                    /* Written with the second-row test first: the source order decides which pseudo
                     * gets v0 here, and with it which registers hold filled and the matrix base. */
                    if (i >= 8) {
                        j = i - 8;
                        matrix.pos.y = -0.0095f;
                    } else {
                        j = i;
                    }
                    matrix.pos.x = x0 + (float)j * step;
                    if (i < filled)
                        ui_model_render(&matrix, MODEL_CLUMP(625), 1);
                    else
                        ui_model_render(&matrix, MODEL_CLUMP(343), 1);
                }
                text_from_fb_x(315, 209);
                text_layout(strings_res + 0x6a77, 0, 0, 0, 0, 1.0f);
                sprintf(value, upgrade_value_format, block->damage - tpl->damage);
                text_from_fb_x(570, 209);
                text_layout(value, 0, 0, 0, 0, 1.0f);
            }
            count = (tpl->max_capacity - tpl->capacity) / 2;
            if (count > 0) {
                matrix.pos.y = -0.05f;
                filled = (block->capacity - tpl->capacity) / 2;
                for (i = 0; i < count; i++) {
                    matrix.pos.x = x0 + (float)i * step;
                    if (i < filled)
                        ui_model_render(&matrix, MODEL_CLUMP(627), 1);
                    else
                        ui_model_render(&matrix, MODEL_CLUMP(343), 1);
                }
                text_from_fb_x(315, 267);
                text_layout(strings_res + 0x6a7e, 0, 0, 0, 0, 1.0f);
                sprintf(value, upgrade_value_format,
                        block->capacity - tpl->capacity);
                text_from_fb_x(570, 267);
                text_layout(value, 0, 0, 0, 0, 1.0f);
            }
            count = tpl->max_burst_limit - tpl->burst_limit;
            if (count > 0) {
                matrix.pos.y = -0.089f;
                filled = block->burst_limit - tpl->burst_limit;
                for (i = 0; i < count; i++) {
                    matrix.pos.x = x0 + (float)i * step;
                    if (i < filled)
                        ui_model_render(&matrix, MODEL_CLUMP(626), 1);
                    else
                        ui_model_render(&matrix, MODEL_CLUMP(343), 1);
                }
                text_from_fb_x(315, 303);
                text_layout(strings_res + 0x6a83, 0, 0, 0, 0, 1.0f);
                sprintf(value, upgrade_value_format,
                        block->burst_limit - tpl->burst_limit);
                text_from_fb_x(570, 303);
                text_layout(value, 0, 0, 0, 0, 1.0f);
            }
        }
    } else {
        if (MENU_VIEW()->page == MENU_PAGE_ITEMS) {
            text_set_clip(185, 310, 350, 615);
            text_from_fb_x(310, 185);
            text_layout(string_lookup(item_descriptions, item->actor.type - 109),
                        0, 0, 1, 0, 1.0f);
        }
    }
}
