/* hud_level_setup 0x172c18: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * RpClumpForAllAtomics call is made as a function returning a short and the screen loop steps its pointer in both
 * arms of the callback test).
 * At level load: clears the HUD's menu models 260 to 369 (hud objects, 110 of 0xd0 bytes), and
 * for each whose model group has a clump: files its materials' colours (RpClumpForAllAtomics with model_for_each_material), sets its
 * animation to the group and clump, finds the joint frame with id 17 and, when that has a skin hierarchy, attaches the skin to it
 * (else sets the callbacks up), and sets its animation rate to 3.0 (1.0 for 320, 321 and 325). Then runs every screen's level-setup
 * callback (slot 6, +0x18) (verified from the words; roles inferred). */
#include "level.h"
#include "screen.h"
#include "anim.h"
#include "anim_hierarchy_types.h"
#include "renderware.h"
#include "system.h"
#include "ui_draw.h"

void hud_level_setup(void)
{
    int i;
    MenuModel *object;
    MenuModel *model;
    void *frame;
    ScreenEntry **entry;
    int j;

    memset(&menu_models[260], 0, 22880);
    for (i = 260; i < 370; i++) {
        ModelRecord *record = &model_records[i];

        if (record->clump) {
            object = hud_object(i);
            model = menu_model(i);
            /* nudge: RpClumpForAllAtomics called as a function that returns a short (header proposal: its
               declaration says void); the original's code is built as if it returned a value that is not used */
            ((short (*)(void *, void *, void *))RpClumpForAllAtomics)(record->clump, model_for_each_material, object);
            model->anim.group = i;
            model->anim.clump = record->clump;
            frame = anim_find_frame_by_id(&model->anim, 17);
            if (frame)
                model->anim.interp = rw_frame_hanim_hierarchy(frame);
            else
                model->anim.interp = 0;
            if (model->anim.interp)
                anim_attach_skin(&model->anim, model->anim.interp, frame, 0);
            else
                anim_setup_callbacks(&model->anim);
            if ((unsigned int)(i - 320) >= 2 && i != 325)
                model->anim.rate = 3.0f;
            else
                model->anim.rate = 1.0f;
        }
    }
    entry = screen_table;
    for (j = 68; j >= 0; j--) {
        ScreenEntry *screen = *entry;

        /* nudge: the pointer step is written in both arms of a test of the callback, the way the original's code
           reads it (the permuter's form) */
        if (screen->level_setup)
            entry++;
        else
            entry++;
        if (screen->level_setup)
            screen->level_setup();
    }
}
