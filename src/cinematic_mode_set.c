/* cinematic_mode_set 0x1d0838: switches cinematic mode (1 on, 2 ending, 0 off): on hides the player and resets pads and shake; off clears the letterbox and shows the player again. */
#include "screenfx.h"
#include "gameplay.h"
#include "system.h"

void camera_shake(Camera *camera, float a, float b, float c, float d);   /* 0x19fc68 */
void pad_clear_button_state(int pad);    /* 0x1ab520 */
void pad_clear_analog_state(int pad);    /* 0x1ab550 */
void screen_set_cinematic(int off);      /* 0x172e68 (inferred: 1 on leaving) */
void cutscene_load_subtitles(void);      /* 0x161248 */
void rumble_envelope(void *envelope, int mode);   /* 0x1acb90 */
void cinematic_reset_pads(void);         /* 0x1acb20 */
void *memset(void *s, int c, unsigned int n);

#define ACTOR_HIDDEN 0x200000   /* actor +8 bit 21: hidden, also hides the HUD panel (verified: frontend-rules.md) */

void cinematic_mode_set(int mode)
{
    Actor *player;
    char envelope[0x44];

    if (mode == cinematic_mode)
        return;
    if (mode == 2) {
        if (cinematic_mode == 0)
            return;
        pad_clear_button_state(0);
        pad_clear_analog_state(0);
    }
    cinematic_mode = mode;
    if (mode == 0) {
        letterbox_amount = 0.0f;
        player = controlled_actor;
        if (player) {
            player->flags &= ~ACTOR_HIDDEN;
            screen_set_cinematic(1);
        }
        cinematic_input_allowed = 0;
    } else if (mode == 1) {
        if (controlled_actor == 0)
            return;
        cutscene_load_subtitles();
        camera_shake(&game_camera, 0.0f, 0.0f, 0.0f, 0.0f);
        memset(envelope, 0, 0x44);
        rumble_envelope(envelope, 5);
        cinematic_reset_pads();
        player = controlled_actor;
        player->flags |= ACTOR_HIDDEN;
        actor_send_message(player, player, 9, 0, 0);
        screen_set_cinematic(0);
    }
}
