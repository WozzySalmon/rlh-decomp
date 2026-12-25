/* menu_view_init 0x175a60: MATCH (match_check.py).
 * Sets the menu view's animation state (0x2e1b30) to its starting values, runs three empty counting loops (their bodies are
 * empty in the original: verified, only R5900 loop padding nops), clears the label lists of the quick slots, the tab bar and
 * the six pages (18 records each), and calls camera_reset_menu on the saved camera (verified from the disassembly).
 * The original is probably the compiler's own start-up function for C++ global objects, the empty loops their empty
 * constructors (inferred): written so, with real classes, it matches too (GPT-6.3 Astra, 2026-12-25). This is the same in C.
 * nudge: each text loop has its own copy of the next outer counter, and DEBUG_STUB() stands for alignment. */
#include "ui_draw.h"
#include "ingame_menu.h"

static inline void copy_origin(RwV3d *out, const RwV3d *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void menu_view_init(void)
{
    RwV3d zero;
    MenuViewState *s = &menu_view_state;
    int k;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;

    s->clump = 0;
    s->playing = 1;
    copy_origin(&s->root_pos, &zero);
    s->group = (ModelGroupId)256;
    s->clip = 167;
    s->frame = 0;
    s->root_frame = 0;
    s->rate = 1.0f;
    s->upper_playing = 0;
    s->blend_weight = 0.0f;
    s->upper_clip = 0;
    s->instance = 0;
    s->root_scale = 1.0f;
    s->mode = ANIM_LOOP_FLAG;
    s->interp = 0;
    s->record = 0;
    s->upper_record = 0;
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
        DEBUG_STUB();   /* nudge: the alignment nop before the inner loop's setup */
        k = 19;
        DEBUG_STUB();   /* nudge: the alignment nop before the inner loop */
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
        DEBUG_STUB();   /* nudge: the alignment nop before the inner loop's setup */
        k = 19;
        DEBUG_STUB();   /* nudge: the alignment nop before the inner loop */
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
        MenuPageText *row;
        MenuPageText *next;
        int outer;
        int outer_next, outer_next2, outer_next3;
        int lim;
        row = menu_quick_slot_texts;
        outer = 0;
        lim = -1;
    ploop1:
        outer_next = outer - 1;
        next = row + 18;
        k = 17;
        do {
            row->text = 0;
            k--;
            row->x = 0;
            row->y = 0;
            row++;
        } while (k != lim);
        outer = outer_next;
        if (outer != lim) {
            row = next;
            goto ploop1;
        }
        row = menu_tab_texts;
        outer = 0;
        lim = -1;
    ploop2:
        outer_next2 = outer - 1;
        next = row + 18;
        k = 17;
        do {
            row->text = 0;
            k--;
            row->x = 0;
            row->y = 0;
            row++;
        } while (k != lim);
        outer = outer_next2;
        if (outer != lim) {
            row = next;
            goto ploop2;
        }
        row = menu_automap_texts;
        outer = 5;
        lim = -1;
    ploop3:
        outer_next3 = outer - 1;
        next = row + 18;
        k = 17;
        do {
            row->text = 0;
            k--;
            row->x = 0;
            row->y = 0;
            row++;
        } while (k != lim);
        outer = outer_next3;
        if (outer != lim) {
            row = next;
            goto ploop3;
        }
    }
    camera_reset_menu(&ui_saved_camera);
}
