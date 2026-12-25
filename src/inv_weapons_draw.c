/* inv_weapons_draw 0x176aa8: byte for byte the original's (match_check.py: MATCH, 2026-12-25, with the numbers written
 * where they are used, as the compiler lifts the repeated ones out of the loop itself, and each block's own variables).
 * The weapons page's carousel, then the quick slots
 * with L2 held. Seven list entries (inventory_list_rows) give five rows on
 * screen, the cursor's own in the middle (verified); each carried weapon is
 * sent message 0x24 with its place in the 24-byte record at sp+64 and a size
 * (verified: the stores and the call), laid out by the menu's slide (1.0, eased
 * to 0 after a move) so that each row starts at its neighbour's place and the
 * entry arriving or leaving comes from behind and to the side (verified stores;
 * the reading of what they mean is the port's). The two size thresholds
 * 1.7605634f and 1.7647058f pick a larger size for a weapon whose box is deeper
 * than that many times its height (thresholds verified; their role inferred).
 * The centre entry also gets its rounds loaded and in reserve as "%d/%d"
 * (a tenth of them for type 0x126), its name from item_names, and the page's
 * own text (inv_info_draw). The quick slots draw each slot's weapon at
 * x -0.059, y 0.026 + 0.017 a slot; an empty slot's button is
 * inv_quick_slots_draw's. */
#include "ui_draw.h"
#include "ingame_menu.h"
#include "container.h"
#include "inventory_menu.h"
#include "inventory.h"
#include "weapon.h"
#include "actor.h"
#include "system.h"

void inv_weapons_draw(void)
{
    int count, i, small;
    int kind;

    count = inventory_weapon_count();
    {
    int list[7] = { -1, -1, -1, -1, -1, -1, -1 };
    float rows[5] = { -0.109f, -0.08f, -0.025f, 0.03f, 0.059f };
    float data[6];                    /* the place message's x, y, z, unset, size, 0 (verified: the stores) */
    char text[32];                    /* the centre entry's "%d/%d" */
    int rounds;                       /* message 0x13's answer, the rounds loaded */
    Weapon *w;
    float ratio, size;
    float dx, dy, dz;

    if (inventory_menu.weapon_index >= count)
        inventory_set_weapon_cursor(count - 1);
    inventory_list_rows(list);
    small = count < 4;
    for (i = 0; i < 5; i++) {
        float centre, side;

        w = inventory_weapon_by_order(list[i + 1]);
        if (w == 0)
            continue;
        dx = 0.0f;
        dy = 0.0f;
        dz = 0.0f;
        ratio = w->actor.box_size_z / w->actor.height;
        centre = 0.071f;
        if (ratio > 1.7605634f)
            centre = 0.125f;
        side = 0.034f;
        if (ratio > 1.7647058f)
            side = 0.06f;
        if (inventory_menu.weapon_slide < 0.0f) {
            if (i + 1 < 5) {
                dy = inventory_menu.weapon_slide * (rows[i + 1] - rows[i]);
            } else {
                dx = -inventory_menu.weapon_slide * -0.15f;
                dy = -inventory_menu.weapon_slide * -0.07f;
                dz = -inventory_menu.weapon_slide * 0.3f;
            }
            if (i == 2) {
                centre = side + (side - centre) * (-1.0f - inventory_menu.weapon_slide);
                dx = inventory_menu.weapon_slide * -0.042999998f;
            }
            if (i == 1) {
                dx = inventory_menu.weapon_slide * -0.042999998f;
                side = centre - (side - centre) * (-1.0f - inventory_menu.weapon_slide);
            }
        } else if (inventory_menu.weapon_slide > 0.0f) {
            if (i - 1 >= 0) {
                dy = inventory_menu.weapon_slide * (rows[i] - rows[i - 1]);
            } else {
                dx = inventory_menu.weapon_slide * -0.15f;
                dy = inventory_menu.weapon_slide * 0.1f;
                dz = inventory_menu.weapon_slide * 0.3f;
            }
            if (i == 2) {
                dx = inventory_menu.weapon_slide * 0.042999998f;
                centre = side + (centre - side) * (1.0f - inventory_menu.weapon_slide);
            }
            if (i == 3) {
                dx = inventory_menu.weapon_slide * 0.042999998f;
                side = centre - (centre - side) * (1.0f - inventory_menu.weapon_slide);
            }
        }
        data[0] = dx + -0.133f;
        data[1] = rows[i] - dy;
        data[2] = -0.3f - dz;
        data[4] = side;
        if (i == 2) {
            data[4] = centre;
            data[0] = -0.09f - dx;
        }
        data[5] = 0.0f;
        actor_send_message((Actor *)w, 0, MSG_SHOW, (int)data, 0);
        if (i != 2)
            continue;
        rounds = 0;
        actor_send_message((Actor *)w, 0, MSG_AMMO, (int)&rounds, 0);
        kind = w->actor.type;
        if (kind == 0x126)
            rounds /= 10;
        sprintf(text, inv_rounds_format, rounds,
                ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[kind - WEAPON_FIRST_TYPE]);
        font_current = 0;
        text_set_clip(10, 10, 438, 630);
        text_from_fb_x(166, 312);
        text_layout(text, 0, 0, 0, 0, 1.0f);
        text_from_fb_x(318, 157);
        text_layout(string_lookup(item_names, w->actor.type), 0, 0, 0, 0, 1.0f);
        inv_info_draw();
    }
    if (!small && inventory_menu.weapon_slide != 0.0f) {
        float y = 0.0f;

        if (inventory_menu.weapon_slide < y) {
            float t;

            w = inventory_weapon_by_order(list[0]);
            t = inventory_menu.weapon_slide + 1.0f;
            dx = t * -0.15f;
            dy = t * 0.1f;
            dz = t * 0.3f;
            y = -0.109f;
        } else if (inventory_menu.weapon_slide > y) {
            float t;

            w = inventory_weapon_by_order(list[6]);
            t = 1.0f - inventory_menu.weapon_slide;
            dx = t * -0.15f;
            dy = t * -0.07f;
            dz = t * 0.3f;
            y = 0.059f;
        }
        data[0] = dx + -0.133f;
        data[1] = y - dy;
        data[2] = -0.3f - dz;
        {
            float ratio = w->actor.box_size_z / w->actor.height;

            size = 0.034f;
            if (ratio > 1.7647058f)
                size = 0.06f;
            data[4] = size;
        }
        data[5] = 0.0f;
        actor_send_message((Actor *)w, 0, MSG_SHOW, (int)data, 0);
    }
    if (((int (*)(void *))inv_quick_slots_active)(MENU_VIEW()) == 0)
        return;
    inv_quick_slots_draw(MENU_VIEW());
    {
        char *base = (char *)item_table;
        Weapon **slots = (Weapon **)(base + 320);   /* the quick slots start 320 bytes into the item table */

        for (i = 0; i < 3; i++) {
            w = inventory_weapon_by_order(slots[i]);
            if (w == 0)
                continue;
            data[0] = -0.059f;
            data[1] = (float)i * 0.017f + 0.026f;
            data[2] = -0.3f;
            {
                float ratio = w->actor.box_size_z / w->actor.height;

                size = 0.02f;
                if (ratio > 1.95f)
                    size = 0.039f;
                data[4] = size;
            }
            data[5] = 0.0f;
            actor_send_message((Actor *)w, 0, MSG_SHOW, (int)data, 0);
        }
    }
    }
}
