/* death_push 0x170840: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since screen_top is the
 * file's own gp-relative data (OWN), the panel is passed as &banner_panel at the call rather than through a local,
 * and the last tests are read from screen_top directly with the continue-screen push as a separate if after the
 * game-over block and one goto out label at the end (no top local, no else-if)).
 * The front end's update every frame: (front-end mode
 * 5, a dead branch, ends a cinematic), runs the HUD fades, the top screen's
 * input, the automap's exploration and the banner panel; then pushes the
 * continue screen 0x23 when the player reaches state 0x15 or a game over
 * was requested (verified; frontend-rules.md). */
#include "screen.h"
#include "gameplay.h"
#include "automap.h"
#include "camera_actor.h"
#include "trigger.h"

/* screen.h names it; the original reaches it gp-relative, so it is this file's own for the match build */
OWN(0x40fc80, int screen_top);

void death_push(void)
{
    Actor *player;

    if (game_sub_mode == 5) {
        if (cinematic_mode_get() == 0) {
            game_sub_mode = 0;
            trigger_set(skip_trigger, 1);
        } else if (pad_pressed & 0x40) {
            cinematic_mode_set(2);
        }
    }
    hud_death_hide_objects();
    if (screen_table[screen_top]->input)
        screen_table[screen_top]->input();
    automap_explore();
    death_push_hook();
    death_banner_step(&banner_panel);

    player = controlled_actor;
    if (!player)
        return;
    if (!game_over_flag) {
        if (screen_top != 0x23 && player->kind == 5 && ACTOR_STATE(player) == 0x15) {
            game_over_set(1, 0, -1);
            screen_push_enter(0x23, 1);
            goto out;
        }
    }
    if (game_over_flag && screen_top != 0x23 && screen_top != 0x3f)
        screen_push_enter(0x23, 1);
out:
    ;
}
