/* menu_view_init 0x175a60: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the state stores
 * were reordered into the original's schedule and the clip store was written through a void **, on top of the goto
 * delay loops and pinned page loops from r1271). Initialises the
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
    register int c_one asm("$6") = 1;   /* nudge: keep the shared 1 in a2, as the original does */
    MenuViewState *s = &menu_view_state;
    RwV3d *o = &s->origin;
    int i, j, k;
    TextInit *page, *row;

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
        register int m asm("$3");   /* nudge: the counter in v1 as in the original */
        for (m = 109; m != -1; m--)
            ;
    }
    {
        register int m2 asm("$2");   /* nudge: the outer counter in v0, as the original has it */
        register int m2_next asm("$4");   /* nudge: the saved outer counter in a0 */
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
        register int m3 asm("$2");   /* nudge: the outer counter in v0 */
        register int m3_next asm("$4");   /* nudge: the saved outer counter in a0 */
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
        /* nudge: pin the page-loop values to the registers the original uses */
        register TextInit *row asm("$2");
        register TextInit *next asm("$4");
        register int outer asm("$3");
        register int outer_next asm("$5");
        int lim;
        asm volatile("" ::: "$4");   /* nudge: stop GCC copying the state block's a0=-1 into a2 */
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
