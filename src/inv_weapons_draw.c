/* inv_weapons_draw 0x176aa8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the tail copies inv_items_draw's edge_scale shape with f2/f4 pins, the ratio loads pinned to f0/f1, the quick-slot base built from item_table + 320, and a memory barrier before the show call keeps the zero store ahead of the argument move).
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
    /* nudge: the weapon's kind stays in $a0 across the rounds division */
    register int kind asm("$4");
    float ratio, centre, side, diff;
    /* nudge: the original's slide test uses $f2 */
    register float slide asm("$f2");
    /* nudge: the original's negated slide lands in $f0 */
    register float t asm("$f0");
    /* nudge: pin the six carousel constants to the registers the original keeps them in */
    register float back asm("$f28");
    register float one asm("$f23");
    register float third asm("$f27");
    register float minus_one asm("$f26");
    register float slide_neg asm("$f25");
    register float slide_pos asm("$f24");
    float dx, dz;
    register float dy asm("$f21");
    /* nudge: the ratio's loads keep the original's $f0/$f1 */
    register float z asm("$f0");
    register float h asm("$f1");
    /* nudge: the two row loads keep the original's $f0/$f1 */
    register float hi asm("$f0");
    register float lo asm("$f1");
    /* nudge: the original clears the offsets through $f21 */
    register float zero asm("$f21");

    count = inventory_weapon_count();
    {
    int list[7] = { -1, -1, -1, -1, -1, -1, -1 };
    float rows[5] = { -0.109f, -0.08f, -0.025f, 0.03f, 0.059f };
    float data[6];                    /* the place message's x, y, z, unset, size, 0 (verified: the stores) */
    char text[32];                    /* the centre entry's "%d/%d" */
    int rounds;                       /* message 0x13's answer, the rounds loaded */
    Weapon *w;
    if (inventory_menu.weapon_index >= count)
        inventory_set_weapon_cursor(count - 1);
    inventory_list_rows(list);
    back = -0.15f;
    one = 1.0f;
    third = 0.3f;
    minus_one = -1.0f;
    slide_neg = -0.042999998f;
    slide_pos = 0.042999998f;
    small = count < 4;
    for (i = 0; i < 5; i++) {
        w = inventory_weapon_by_order(list[i + 1]);

        if (w == 0)
            continue;
        zero = 0.0f;
        dx = zero;
        dy = zero;
        dz = zero;
        z = w->actor.box_size_z;
        h = w->actor.height;
        ratio = z / h;
        centre = 0.071f;
        if (1.7605634f < ratio)
            centre = 0.125f;
        side = 0.034f;
        if (1.7647058f < ratio)
            side = 0.06f;
        slide = inventory_menu.weapon_slide;
        if (slide < dz) {
            if (i + 1 < 5) {
                hi = rows[i + 1];
                lo = rows[i];
                diff = hi - lo;
                dy = inventory_menu.weapon_slide * diff;
            } else {
                t = -slide;
                dx = t * back;
                h = -0.07f; /* nudge: the factor stays in $f1 */
                dy = t * h;
                dz = t * third;
            }
            if (i == 2) {
                dx = inventory_menu.weapon_slide * slide_neg;
                centre = side + (side - centre) * (minus_one - inventory_menu.weapon_slide);
            }
            if (i == 1) {
                dx = inventory_menu.weapon_slide * slide_neg;
                side = centre - (side - centre) * (minus_one - inventory_menu.weapon_slide);
            }
        } else if (0.0f < inventory_menu.weapon_slide) {
            if (i - 1 >= 0) {
                hi = rows[i];
                lo = rows[i - 1];
                diff = hi - lo;
                dy = inventory_menu.weapon_slide * diff;
            } else {
                t = 0.1f; /* nudge: the factor stays in $f0 */
                dy = inventory_menu.weapon_slide * t;
                dx = inventory_menu.weapon_slide * back;
                dz = inventory_menu.weapon_slide * third;
            }
            if (i == 2) {
                dx = inventory_menu.weapon_slide * slide_pos;
                centre = side + (centre - side) * (one - inventory_menu.weapon_slide);
            }
            if (i == 3) {
                dx = inventory_menu.weapon_slide * slide_pos;
                side = centre - (centre - side) * (one - inventory_menu.weapon_slide);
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
        asm volatile("" ::: "memory"); /* nudge: keep the zero store before the call's argument moves */
        actor_send_message((Actor *)w, 0, MSG_SHOW, (int)data, 0);
        /* nudge: keep the carousel offsets live across the call so they take callee-saved registers */
        asm volatile("" : : "f"(dx), "f"(dy), "f"(dz));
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
        text_layout(text, 0, 0, 0, 0, one);
        text_from_fb_x(318, 157);
        text_layout(string_lookup(item_names, w->actor.type), 0, 0, 0, 0, one);
        inv_info_draw();
    }
    if (!small) {
        /* nudge: the tail's zero stays in $f2 for the slide test */
        slide = 0.0f;
        if (inventory_menu.weapon_slide != slide) {
        /* nudge: the original keeps both arms' scale in $f0 */
        register float t asm("$f0");
        /* nudge: the edge scale is the zero's copy in $f4 */
        register float edge_scale asm("$f4") = slide;
        asm("" : "=f"(edge_scale) : "0"(edge_scale));

        if (inventory_menu.weapon_slide < edge_scale) {
            w = inventory_weapon_by_order(list[0]);
            t = inventory_menu.weapon_slide;
            t = t + 1.0f;
            dx = t * -0.15f;
            slide = 0.1f;
            dy = t * slide;
            dz = t * 0.3f;
            edge_scale = -0.109f;
        } else if (edge_scale < inventory_menu.weapon_slide) {
            w = inventory_weapon_by_order(list[6]);
            t = 1.0f - inventory_menu.weapon_slide;
            dx = t * -0.15f;
            slide = -0.07f;
            dy = t * slide;
            dz = t * 0.3f;
            edge_scale = 0.059f;
        }
        slide = edge_scale - dy;
        data[1] = slide;
        t = dx + -0.133f;
        data[0] = t;
        h = -0.3f - dz;
        data[2] = h;
        {
            /* nudge: the depth load stays in $f0 ahead of the height load */
            register float depth asm("$f0") = w->actor.box_size_z;
            float ratio2 = depth / w->actor.height;
            /* nudge: the threshold and the two sizes share $f3/$f2 */
            register float big asm("$f3");

            big = 1.7647058f;
            slide = 0.034f;
            if (big < ratio2) {
                slide = 0.06f;
                data[4] = slide;
            } else {
                data[4] = slide;
            }
        }
        data[5] = 0.0f;
        actor_send_message((Actor *)w, 0, MSG_SHOW, (int)data, 0);
        }
    }
    if (((int (*)(void *))inv_quick_slots_active)(MENU_VIEW()) == 0)
        return;
    inv_quick_slots_draw(MENU_VIEW());
    {
        /* nudge: the five quick-slot constants stay in $f24-$f20 */
        register float q_left asm("$f24") = -0.059f;
        register float q_step asm("$f23") = 0.017f;
        register float q_base asm("$f22") = 0.026f;
        register float q_z asm("$f21") = -0.3f;
        register float q_limit asm("$f20") = 1.95f;
        /* nudge: build the table's base first, then the slots 320 bytes on */
        char *base = (char *)item_table;
        Weapon **slots = (Weapon **)(base + 320);
        for (i = 0; i < 3; i++) {
            w = inventory_weapon_by_order(slots[i]);

            if (w == 0)
                continue;
            data[0] = q_left;
            data[1] = (float)i * q_step + q_base;
            data[2] = q_z;
            {
                /* nudge: the depth load stays in $f1 and the height in $f0 */
                register float depth asm("$f1") = w->actor.box_size_z;
                register float height asm("$f0") = w->actor.height;
                register float ratio3 asm("$f1");
                /* nudge: the two scale constants share $f2, as in the items drawer */
                register float q_small asm("$f2");

                ratio3 = depth / height;
                q_small = 0.02f;
                if (q_limit < ratio3) {
                    q_small = 0.039f;
                    data[4] = q_small;
                } else {
                    data[4] = q_small;
                }
            }
            data[5] = 0.0f;
            actor_send_message((Actor *)w, 0, MSG_SHOW, (int)data, 0);
        }
    }
    }
}
