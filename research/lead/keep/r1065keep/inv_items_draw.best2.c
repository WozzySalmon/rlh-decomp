/* inv_items_draw 0x176210: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 396 words, original 396;
 * left: the loop head's zero clear. The original loads 0.0 into $f21, which is dy, and copies it into both $f20,
 * dx, and $f22, dz; ours copies dx from dz's register, so the two `mov.s` read different registers and come out in
 * the other order. jump_optimize's cse rewrites three separate clears into one literal plus two chained copies, and
 * a chain, one literal plus explicit copies, the clears split around middle_scale and ratio, all six clear orders
 * and all six declaration orders all end the same way; pinning $f21, $f22 or $f20 gives 36, 19 and 55 words differ.
 * The other 394 words are the original's, and so are the instructions and their operands.)
 *
 * The items page's carousel. inventory_list_rows fills the seven entries around the cursor; the five from rows[1] to
 * rows[5] are the rows on screen, and each is sent message 0x24 with its x, y, z and scale, moved by the items
 * carousel's slide (inventory_menu.item_slide) while the list slides: every row starts at its neighbour's place, the
 * centre one (i == 2) is drawn larger and eases back as the slide settles, and the entry arriving or leaving comes in
 * from behind and the side. The centre entry also shows its stack count and the name of its type, then inv_info_draw
 * draws its panel.
 *
 * Verified from the disassembly: the loop over rows[1..5]; the message's six floats at +64 as x, y, z, (never set),
 * scale, 0; the tests i == 2, i == 1 and i == 3; the two scale pairs, 0.025/0.05 and 0.055/0.11, each chosen by
 * 2.0 < box_size_z / height; one more 0x24 message for rows[0] or rows[6] while the slide is not 0; and the count's
 * -1 when the combine page holds an item. Inferred: the field names the message carries (the port's inventory.rs
 * and inventory_combine_page_draw). Open: float data[3] is never written, so the message gets whatever the stack
 * held there.
 *
 * What the match took, as the compiler chose it: the arms' 0.3/1.0/-1.0/0.059/-0.109 constants and their registers,
 * the back blocks' statement order (dx, dz, dy in the positive arm), `if (i == 2)` written as a bare constant in the
 * negative arm rather than through `centre` (that alone fixed the preheader's 1.0/-1.0 order and the merged scale
 * block's registers), the clears split around middle_scale so that dy holds the zero, the tail's edge scale pinned to
 * $f0, its 2.0 pinned to $f3 and its 0.025/0.05 pinned to $f2, and the 0.025 store written in an else arm so that
 * reorg moves it into the branch's delay slot and makes the branch likely (bc1fl), as the original has it. */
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
        dy = 0.0f;   /* the zero the other two are copied from: $f21 in the original */
        middle_scale = 0.055f;
        dx = 0.0f;
        dz = 0.0f;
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
        register float t asm("$f0");          /* the original keeps both arms' scale in $f0 */
        float edge_scale = 0.0f;

        if (inventory_menu.item_slide < edge_scale) {
            item = inventory_item_at(rows[0]);
            t = inventory_menu.item_slide;    /* loaded straight into $f0, then + 1.0 */
            t = t + 1.0f;
            dx = t * -0.15f;
            dy = t * 0.1f;
            dz = t * 0.3f;
            edge_scale = -0.109f;
        } else if (edge_scale < inventory_menu.item_slide) {
            item = inventory_item_at(rows[6]);
            t = 1.0f - inventory_menu.item_slide;
            dx = t * -0.15f;
            dy = t * -0.07f;
            dz = t * 0.3f;
            edge_scale = 0.059f;
        }
        data[1] = edge_scale - dy;
        data[0] = dx + -0.133f;
        data[2] = -0.3f - dz;
        {
            /* the original's two constants share $f3, 2.0, and $f2, 0.025 and then 0.05; the 0.025
             * store in the else arm is the branch's delay slot, so the branch is taken as likely */
            register float two asm("$f3");
            register float small asm("$f2");
            float ratio = item->actor.box_size_z / item->actor.height;

            two = 2.0f;
            small = 0.025f;
            if (two < ratio) {
                small = 0.05f;
                data[4] = small;
            } else {
                data[4] = small;
            }
        }
        data[5] = 0.0f;
        actor_send_message(&item->actor, 0, MSG_SHOW, (int)data, 0);
    }
}
