/* player_scope_camera_end 0x13cf80: ends the scope view: puts the saved camera, view matrix and view window back, stands the player up facing the saved heading, and resets the shot light and ambient colour. */
#include "player.h"
#include "camera_scene.h"
#include "light.h"
#include "weapon.h"

void player_scope_camera_end(void)
{
    RwV3d forward, up, pos, *at;

    if (weapon_beam_suspended) {   /* 0x40f738 is the scope view's flag (inferred) */
        camera_place_at_point(&game_camera, &scope_saved_eye);
        matrix_copy(game_camera.view, scope_saved_view);
        camera_set_view_window(&game_camera, 0, default_view_window, default_view_window, 1.4285715f);
        forward.x = scope_forward[0];
        forward.y = 0.0f;
        forward.z = scope_forward[2];
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        scope_camera_restored = 1;
        weapon_beam_suspended = 0;
        player_scope_view_flag = 0;
        at = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
        pos = *at;
        actor_place_oriented(controlled_actor, &pos, &forward, &up);
        if (player_scope_view_flag == 0) {
            light_clear_shot_flag();
            set_ambient_colour(1, 1.0f, 1.0f, 1.0f);
        }
    } else if (player_scope_pending_end) {
        camera_place_at_point(&game_camera, &scope_saved_eye);
        matrix_copy(game_camera.view, scope_saved_view);
        camera_set_view_window(&game_camera, 0, default_view_window, default_view_window, 1.4285715f);
        player_scope_pending_end = 0;
        scope_camera_restored = 1;
    }
}
