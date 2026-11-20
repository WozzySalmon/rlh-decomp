/* fx_quads_draw 0x1e02b8: UNCHECKED (match_check.py: NO MATCH, 42 words differ, ours 105 words, original 104; the
 * slot's texture is loaded into v0 and copied to s1 where the original loads it straight into s1 (as
 * decal_blend_state_set), and the closing render-state call's set-up moves; 2026-11-20: was a forced match, its
 * empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: gs_reg_set is called as
 * returning int (decomp-permuter, 2026-11-13).
 * Draws the smoke streaks (the lock markers and shot smoke, smoke_streaks). When game_sub_mode is -1 or 0 it first
 * steps them (fx_quads_update). It sets the render states (7 to 2, 6 to 1, 8 to 0, 12 to 1, 10 to 5, 11 to 6, 9 to
 * 2, 8 to 0) and GS setting 1 to 0, then goes over the 96 slots: an active slot with no delay left adds its quad's
 * 6 vertices to the run being collected; a slot with another texture first sends the run (rw_im3d_transform, then
 * triangle-list primitive 3 and RwIm3DEnd when that is accepted) and starts a new one with its texture bound
 * (render state 1). An inactive or delayed slot only forgets the current texture (so the next slot starts a new
 * run; the run's end is unchanged). The last run is sent, then GS setting 1 goes back to 1 and render state 8 to 1
 * (verified from the words; the roles of the render states are open). */
#include "fx.h"
#include "renderware.h"
#include "screen.h"
#include "smoke_streak.h"
#include "hud.h"

void fx_quads_draw(void)
{
    SmokeStreak *streak;
    void *texture;
    Im3DVertex *run;
    int count;
    int i;

    if (game_sub_mode + 1U < 2)
        fx_quads_update();
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    texture = 0;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    run = 0;
    count = 0;
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    ((int (*)(int, int))gs_reg_set)(1, 0);   /* gs_reg_set returns an int; hud.h still says void, and changing it there changes three files that don't match yet */
    for (i = 0; i < SMOKE_STREAK_SLOTS; i++) {
        streak = &smoke_streaks[i];
        if (streak->active != 0 && streak->delay == 0) {
            if (streak->texture != texture) {
                if (count > 0) {
                    if (rw_im3d_transform(run, count, 0, 1)) {
                        RwIm3DRenderPrimitive(3);
                        RwIm3DEnd();
                    }
                }
                texture = streak->texture;
                count = 0;
                run = (Im3DVertex *)streak->quad;
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)texture);
            }
            count += 6;
        } else {
            texture = 0;
        }
    }
    if (count > 0) {
        if (rw_im3d_transform(run, count, 0, 1)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    ((int (*)(int, int))gs_reg_set)(1, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}
