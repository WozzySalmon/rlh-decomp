/* hud_health_frame_draw 0x1735e0: steps the health panel's flash colours
 * (green after a heal, blue after armour, then the rest colour) and draws
 * the health frame, health icon and armour icon models at height `y`
 * (verified from the disassembly; the flash roles are inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "player.h"
#include "system.h"

void hud_health_frame_draw(float y)
{
    int colour[4];
    int heal[4] = { 48, 255, 0, 64 };
    int armour[4] = { 48, 0, 255, 64 };
    int rest[4] = { 163, 140, 49, 255 };
    RwMatrix m;
    int i;

    memset(colour, 0, 16);
    if (player_last_heal) {
        if (hud_flash_left <= 0) {
            int half = player_last_heal / 2;

            hud_flash_phase = hud_flash_phase - 1;
            hud_flash_left = (half > 0) ? half : 1;
        }
        for (i = 0; i < 4; i++)
            colour[i] = (hud_flash_phase >= 0) ? heal[i] : rest[i];
        hud_fade_colour(338, colour, hud_flash_left);
        hud_fade_colour(341, colour, hud_flash_left);
        hud_flash_left = hud_flash_left - 1;
        if (hud_flash_left <= 0 && hud_flash_phase < 0) {
            hud_flash_left = 0;
            hud_flash_phase = 1;
            player_last_heal = 0;
        }
    } else if (player_last_ammo) {
        if (hud_flash_left <= 0) {
            hud_flash_left = player_last_ammo;
            hud_flash_phase = hud_flash_phase - 1;
        }
        for (i = 0; i < 4; i++)
            colour[i] = (hud_flash_phase >= 0) ? armour[i] : rest[i];
        hud_fade_colour(338, colour, hud_flash_left);
        hud_fade_colour(340, colour, hud_flash_left);
        hud_flash_left = hud_flash_left - 1;
        if (hud_flash_left <= 0 && hud_flash_phase < 0) {
            hud_flash_left = 0;
            hud_flash_phase = 1;
            player_last_ammo = 0;
        }
    }
    matrix_identity(&m);
    m.pos.y = y;
    m.pos.z = -0.44f;
    ui_model_render(&m, model_groups[338].clump, 1);
    ui_model_render(&m, model_groups[341].clump, 1);
    ui_model_render(&m, model_groups[340].clump, 1);
}
