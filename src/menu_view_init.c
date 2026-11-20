/* menu_view_init 0x175a60: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 132 words, original 132; the
 * shared 1 and a pointer swap registers (ours a3 and a2, the original a2 and a3), and in each of the page loops
 * the two counters swap a0 and a1; 2026-11-20: was a forced match, its three register pins dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: the state stores were reordered into the original's schedule and
 * the clip store was written through a void **, on top of the goto delay loops and page loops from r1271.
 * Initialises the
 * menu view: stores the default clip, mode and scale values into the block at 0x2e1b30, runs three empty counting loops
 * (their bodies are empty in the original: verified, only R5900 loop padding nops), clears the label lists of the quick
 * slots, the tab bar and the six pages (18 records each), and calls camera_reset_menu on the saved camera (verified from
 * the disassembly; roles of the block's fields open). */
#include "ui_draw.h"
#include "ingame_menu.h"

typedef struct TextInit { int text; int x; int y; } TextInit;

void menu_view_init(void)
{
    RwV3d zero;
    int c_one = 1;
    MenuViewState *s = &menu_view_state;
    RwV3d *o = &s->origin;
    int k;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    o->x = zero.x;
    o->y = zero.x;
    o->z = zero.x;
    s->zero_04 = 0;
    s->one_14 = c_one;
    *(void **)&menu_view_state.clip = (void *)256;   /* nudge: the pointer alias set places this store in the original slot */
    s->mode = 167;
    s->zero_1c = 0;
    s->zero_24 = 0;
    s->scale_48 = 1.0f;
    s->zero_54 = 0;
    s->zero_40 = zero.x;
    s->zero_50 = 0;
    s->zero_08 = 0;
    s->scale_4c = 1.0f;
    s->one_18 = c_one;
    s->zero_0c = 0;
    s->zero_20 = 0;
    s->zero_60 = 0;
    {
        int m;
        for (m = 109; m != -1; m--)
            ;
    }
    {
        int m2;
        int m2_next;
        m2 = 5;
    next_m2:
        m2_next = m2 - 1;
        do { } while (0);   /* nudge: the alignment nop before the inner loop's setup */
        k = 19;
        do { } while (0);   /* nudge: the alignment nop before the inner loop */
    next_k2:
        k--;
        m2 = -1;            /* the limit is rematerialised inside the loop, in the outer counter's register */
        if (k != m2)
            goto next_k2;
        m2 = m2_next;
        if (m2 != k)
            goto next_m2;
    }
    {
        int m3;
        int m3_next;
        m3 = 0;
    next_m3:
        m3_next = m3 - 1;
        do { } while (0);   /* nudge: the alignment nop before the inner loop's setup */
        k = 19;
        do { } while (0);   /* nudge: the alignment nop before the inner loop */
    next_k3:
        k--;
        m3 = -1;
        if (k != m3)
            goto next_k3;
        m3 = m3_next;
        if (m3 != k)
            goto next_m3;
    }
    {
        TextInit *row;
        TextInit *next;
        int outer;
        int outer_next;
        int lim;
        row = (TextInit *)menu_quick_slot_texts;
        outer = 0;
        lim = -1;
    ploop1:
        outer_next = outer - 1;
        next = row + 18;
        k = 17;
        do { } while (0);   /* nudge: alignment before the inner loop */
    pinner1:
        row->text = 0;
        k--;
        row->x = 0;
        row->y = 0;
        row++;
        if (k != lim)
            goto pinner1;
        outer = outer_next;
        if (outer != lim) {
            row = next;
            goto ploop1;
        }
        row = (TextInit *)menu_tab_texts;
        outer = 0;
        lim = 0;
        lim--;
    ploop2:
        outer_next = outer - 1;
        next = row + 18;
        k = 17;
        do { } while (0);   /* nudge: alignment before the inner loop */
    pinner2:
        row->text = 0;
        k--;
        row->x = 0;
        row->y = 0;
        row++;
        if (k != lim)
            goto pinner2;
        outer = outer_next;
        if (outer != lim) {
            row = next;
            goto ploop2;
        }
        row = (TextInit *)menu_automap_texts;
        outer = 5;
        lim = 0;
        lim--;
    ploop3:
        outer_next = outer - 1;
        next = row + 18;
        k = 17;
        do { } while (0);   /* nudge: alignment before the inner loop */
    pinner3:
        row->text = 0;
        k--;
        row->x = 0;
        row->y = 0;
        row++;
        if (k != lim)
            goto pinner3;
        outer = outer_next;
        if (outer != lim) {
            row = next;
            goto ploop3;
        }
    }
    camera_reset_menu(&ui_saved_camera);
}
