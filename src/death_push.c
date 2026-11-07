/* death_push 0x170840: the front end's update every frame: (front-end mode
 * 5, a dead branch, ends a cinematic), runs the HUD fades, the top screen's
 * input, the automap's exploration and the banner panel; then pushes the
 * continue screen 0x23 when the player reaches state 0x15 or a game over
 * was requested (verified; frontend-rules.md). */
#include "screen.h"
#include "gameplay.h"
#include "automap.h"
#include "camera_actor.h"
#include "trigger.h"

void death_push(void)
{
    Actor *player;
    BannerPanel *panel = &banner_panel;
    int top;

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
    death_banner_step(panel);

    player = controlled_actor;
    if (!player)
        return;
    top = screen_top;
    if (!game_over_flag) {
        if (top != 0x23 && player->kind == 5 && ACTOR_STATE(player) == 0x15) {
            game_over_set(1, 0, -1);
            screen_push_enter(0x23, 1);
        }
    } else if (top != 0x23 && top != 0x3f) {
        screen_push_enter(0x23, 1);
    }
}
