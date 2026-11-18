/* frame_draw_world 0x1ad7f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the draw
 * flag's 1 stays a block of its own after the return, reached by the two gotos left; written in place it becomes a
 * compare of the flag in v0).
 * One frame's world draw.
 * Starts the frame's view (view_start_frame(1)). The world is drawn only when the game is not paused in sub-mode 3
 * or 4, the requested level is the current one and no request is pending (verified from the words: two separate
 * compares for 3 and 4, then the level compare, then the pending one, all setting one flag the draw block tests).
 * The two gotos left both serve that flag: `goto yes` skips the 0 store when every test passes, and the block it
 * jumps to, after the return, ends with `goto test` back to the draw test (needed for the match: the flag's 1
 * written in place makes GCC fold it into the compare instead, and the function comes out 104 words against the
 * original's 107, 101 of them different). The tests are nested ifs for the match too: any `&&` or `||` joining
 * the 3 and 4 compares makes GCC one range test.
 * The draw blocks pass 0 to 3 with the state's own draw, shadows and decals between them and a ring effect draw
 * before pass 2; then the controlled actor's held weapon draw hook when it is the player (kind 5), the effect
 * follow and effect updates with a 1/30 step while the sub-mode is 0 or -1, the screen fog, the translucent world,
 * the shot effects and the bolts. Afterwards, in a cinematic in sub-mode 5 the letterbox is updated, then the
 * motion blur and the screen static are drawn, the front end draws unless the state is 80 or 5, the brightness is
 * applied, and the update counter is counted while the sub-mode is 0 or -1 (verified: 0x410454, which screen.h
 * documents as this).
 * No open questions: the weapon draw hook's argument is the player's held weapon (+0x1dc, verified: the
 * original's `jal 0x145a08` with `lw a0,476(a0)` in its delay slot). */
#include "level.h"
#include "actor_kind.h"
#include "screen.h"
#include "screenfx.h"
#include "camera_actor.h"
#include "world.h"
#include "shadow.h"
#include "decal.h"
#include "fx.h"
#include "effect.h"
#include "system.h"
#include "ui_draw.h"
#include "gameplay.h"
#include "weapon.h"
#include "player.h"
#include "renderware.h"

/* nudge (a compiler CSE, no instruction of its own): the original rebuilds these two globals' addresses at every
 * use after the draw calls (`lui a0,0x41` + `lw a0,1116(a0)`, verified in its words at +0xc0, +0x114, +0x150 and
 * +0x180), so nothing of them stays live across a call. Read through the header's names alone, GCC 2.9 keeps
 * each global's `%hi` page constant in a saved register from its first use to its last across the calls between
 * them (`$s0` for game_sub_mode's, `$s1` for game_state's, `mask 0x80030000`), which grows the frame from 16
 * bytes to 48; every callee's stack addresses then sit 0x20 lower, and a draw packet's unwritten pad word that
 * holds one comes out different in swap_check. The later reads name the address the header gives them
 * (include/screen.h), which the compiler cannot share with the first read; the instructions generated per site
 * are the same as the symbol's. The match build declares the two
 * globals as the game's own `lw $N,symbol` (include/rlh.h's own form), which has no page constant to share, so
 * there the names are used as they are. */
#ifdef MATCH_BUILD
#define GAME_SUB_MODE_READ game_sub_mode
#define GAME_STATE_READ game_state
#else
#define GAME_SUB_MODE_READ (*(int *)0x41045c)   /* include/screen.h: game_sub_mode */
#define GAME_STATE_READ (*(int *)0x410488)      /* include/screen.h: game_state */
#endif

void frame_draw_world(void)
{
    int draw;

    view_start_frame(1);
    if (game_sub_mode != 3) {
        if (game_sub_mode != 4) {
            if (level_requested == game_state) {
                if (level_request_pending == 0) {
                    goto yes;
                }
            }
        }
    }
    draw = 0;
test:
    if (draw) {
        actor_draw_pass(0);
        state_draw();
        shadow_draw_all();
        decal_draw();
        actor_draw_pass(1);
        ring_fx_draw_jump();
        actor_draw_pass(2);
        actor_draw_pass(3);
        if (controlled_actor && controlled_actor->kind == KIND_PLAYER)
            weapon_draw_hook(((Player *)controlled_actor)->weapon);
        if ((unsigned)(GAME_SUB_MODE_READ + 1) < 2) {
            effect_follow_update();
            effects_update(0.033333335f);
        }
        screen_fog_apply();
        world_draw_translucent();
        fx_draw_shot_effects();
        bolts_draw();
    }
    if (GAME_SUB_MODE_READ == 5 && cinematic_mode_get())
        letterbox_update();
    motion_blur_update();
    static_draw();
    if (GAME_STATE_READ != 80 && GAME_STATE_READ != 5)
        frontend_draw();
    brightness_apply(1, 1);
    if ((unsigned)(GAME_SUB_MODE_READ + 1) < 2)
        update_counter++;
    return;
yes:
    draw = 1;
    goto test;
}

/* sound_error_ignore 0x1ad9a8 (no export entry: at the end of frame_draw_world's range): an empty routine;
 * game_init registers it as the sound error callback (verified: jr ra). */
void sound_error_ignore(void)
{
}
