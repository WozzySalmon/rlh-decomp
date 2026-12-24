/* inv_items_draw 0x176210: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the three offsets
 * are set to 0 one by one, the scale of the row that comes or goes is a local of each arm, and its message is filled
 * in order).
 * The items page's carousel. inventory_list_rows fills the seven entries around the cursor; the
 * five from rows[1] to rows[5] are the rows on screen, and each is sent message 0x24 with its x, y, z and scale, moved
 * by the items carousel's slide (inventory_menu.item_slide) while the list slides: every row starts at its neighbour's
 * place, the centre one (i == 2) is drawn larger and eases back as the slide settles, and the entry arriving or
 * leaving comes in from behind and the side. The centre entry also shows its stack count and the name of its type,
 * then inv_info_draw draws its panel.
 *
 * Verified from the disassembly: the loop over rows[1..5]; the message's six floats at +64 as x, y, z, (never set),
 * scale, 0; the tests i == 2, i == 1 and i == 3; the two scale pairs, 0.025/0.05 and 0.055/0.11, each chosen by
 * 2.0 < box_size_z / height; one more 0x24 message for rows[0] or rows[6] while the slide is not 0; and the count's
 * -1 when the combine page holds an item. Inferred: the field names the message carries (the port's inventory.rs
 * and inventory_combine_page_draw). Open: float data[3] is never written, so the message gets whatever the stack
 * held there. */
#include "ui_draw.h"
#include "actor_kind.h"
#include "inventory_menu.h"
#include "strings.h"
#include "container.h"
#include "system.h"

void inv_items_draw(void)
{
    int count = inventory_count();
    int rows[7] = { -1, -1, -1, -1, -1, -1, -1 };
    float positions[5] = { -0.106f, -0.08f, -0.025f, 0.03f, 0.059f };
    float data[6];
    char text[16];
    int i;
    Weapon *item;
    float dx;
    float dy;
    float dz;
    int centre;
    int *stack;

    inventory_list_rows(rows);
    for (i = 0; i < 5; i++) {
        float scale;
        float middle_scale;
        float ratio;

        item = inventory_item_at(rows[i + 1]);
        if (!item)
            continue;
        ratio = item->actor.box_size_z / item->actor.height;
        dx = 0.0f;
        dy = 0.0f;
        dz = 0.0f;
        middle_scale = 0.055f;
        if (2.0f < ratio)
            middle_scale = 0.11f;
        scale = 0.025f;
        if (2.0f < ratio)
            scale = 0.05f;
        if (inventory_menu.item_slide < 0.0f) {
            if (i + 1 < 5) {
                dy = inventory_menu.item_slide * (positions[i + 1] - positions[i]);
            } else {
                float back = -inventory_menu.item_slide;

                dx = back * -0.15f;
                dy = back * -0.07f;
                dz = back * 0.3f;
            }
            if (i == 2) {
                middle_scale = scale + (scale - middle_scale) * (-1.0f - inventory_menu.item_slide);
                /* the original's constant, one unit under 0.043 (0xbd3020c4) */
                dx = inventory_menu.item_slide * -0.042999998f;
            }
            if (i == 1) {
                dx = inventory_menu.item_slide * -0.042999998f;
                scale = middle_scale - (scale - middle_scale) * (-1.0f - inventory_menu.item_slide);
            }
        } else if (0.0f < inventory_menu.item_slide) {
            if (i - 1 >= 0) {
                dy = inventory_menu.item_slide * (positions[i] - positions[i - 1]);
            } else {
                dy = inventory_menu.item_slide * 0.1f;
                dx = inventory_menu.item_slide * -0.15f;
                dz = inventory_menu.item_slide * 0.3f;
            }
            centre = 2;
            if (i == centre) {
                dx = inventory_menu.item_slide * 0.042999998f;
                middle_scale = scale + (middle_scale - scale) * (1.0f - inventory_menu.item_slide);
            }
            if (i == 3) {
                dx = inventory_menu.item_slide * 0.042999998f;
                scale = middle_scale - (middle_scale - scale) * (1.0f - inventory_menu.item_slide);
            }
        }
        stack = (int *)ACTOR_DATA(&item->actor);   /* stack_count is word 5 of the item's data block */
        data[0] = dx + -0.133f;
        data[1] = positions[i] - dy;
        data[2] = -0.3f - dz;
        data[4] = scale;
        if (i == 2) {
            data[4] = middle_scale;
            data[0] = -0.09f - dx;
        }
        data[5] = 0.0f;
        actor_send_message(&item->actor, 0, MSG_SHOW, (int)data, 0);
        if (i == 2) {
            sprintf(text, "%d", stack[5] + 1);
            font_current = 0;
            text_set_clip(10, 10, 438, 785);
            text_from_fb_x(217, 312);
            text_layout(text, 0, 0, 0, 0, 1.0f);
            text_from_fb_x(318, 157);
            text_layout(string_lookup(item_names, item->actor.type), 0, 0, 0, 0, 1.0f);
            inv_info_draw();
        }
    }
    if (MENU_VIEW()->page == MENU_PAGE_COMBINE && inventory_menu.part_kind[0] == KIND_MERGE_ITEM)
        count--;
    if (count < 4)
        return;
    if (inventory_menu.item_slide == 0.0f)
        return;
    {
        float edge_y = 0.0f;        /* the place it comes from or goes to */

        if (inventory_menu.item_slide < edge_y) {
            float t;

            item = inventory_item_at(rows[0]);
            t = 1.0f + inventory_menu.item_slide;
            dx = t * -0.15f;
            dy = t * 0.1f;
            dz = t * 0.3f;
            edge_y = -0.109f;
        } else if (edge_y < inventory_menu.item_slide) {
            float t;

            item = inventory_item_at(rows[6]);
            t = 1.0f - inventory_menu.item_slide;
            dx = t * -0.15f;
            dy = t * -0.07f;
            dz = t * 0.3f;
            edge_y = 0.059f;
        }
        data[0] = dx + -0.133f;
        data[1] = edge_y - dy;
        data[2] = -0.3f - dz;
        data[4] = 2.0f < item->actor.box_size_z / item->actor.height ? 0.05f : 0.025f;
        data[5] = 0.0f;
        actor_send_message(&item->actor, 0, MSG_SHOW, (int)data, 0);
    }
}
