/* hud_health_frame_draw 0x1735e0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the four
 * colour words are stored straight from the source arrays, without r/g/b/a locals). The four flash globals are
 * this file's own (OWN), the arrays follow the memset in a block (slots 16..79 with the matrix at 80), and the
 * clump is read through model_records (base 0x3650c0).
 * Steps the health panel's flash colours
 * (green after a heal, blue after armour, then the rest colour) and draws
 * the health frame, health icon and armour icon models at height `y`
 * (verified from the disassembly; the flash roles are inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "player.h"
#include "system.h"

OWN(0x40feb4, int player_last_heal);
OWN(0x40feb8, int player_last_ammo);
OWN(0x40febc, int hud_flash_left);
OWN(0x40fec0, int hud_flash_phase);

void hud_health_frame_draw(float y)
{
    int colour[4];

    /* The original zeroes the colour before its other locals are declared, so the array copies
     * follow the call and the matrix lands above them (frame slots 0, 16..79 and 80). */
    memset(colour, 0, 16);
    {
        int heal[4] = { 48, 255, 0, 64 };
        int armour[4] = { 48, 0, 255, 64 };
        int rest[4] = { 163, 140, 49, 255 };
        /* The original initialises this array and never reads it (verified from the words); it keeps the frame. */
        int ones[4] = { 1, 1, 1, 1 };
        RwMatrix m;

        if (player_last_heal) {
            if (hud_flash_left <= 0) {
                int half = player_last_heal / 2;

                hud_flash_phase = hud_flash_phase - 1;
                hud_flash_left = (half > 0) ? half : 1;
            }
            if (hud_flash_phase >= 0) {
                colour[0] = heal[0];
                colour[1] = heal[1];
                colour[2] = heal[2];
                colour[3] = heal[3];
            } else {
                colour[0] = rest[0];
                colour[1] = rest[1];
                colour[2] = rest[2];
                colour[3] = rest[3];
            }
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
            if (hud_flash_phase >= 0) {
                colour[0] = armour[0];
                colour[1] = armour[1];
                colour[2] = armour[2];
                colour[3] = armour[3];
            } else {
                colour[0] = rest[0];
                colour[1] = rest[1];
                colour[2] = rest[2];
                colour[3] = rest[3];
            }
            hud_fade_colour(338, colour, hud_flash_left);
            hud_fade_colour(340, colour, hud_flash_left);
            hud_flash_left = hud_flash_left - 1;
            if (hud_flash_left <= 0 && hud_flash_phase < 0) {
                hud_flash_left = 0;
                hud_flash_phase = 1;
                player_last_ammo = 0;
            }
        }
        (void)ones;
        matrix_identity(&m);
        m.pos.y = y;
        m.pos.z = -0.44f;
        ui_model_render(&m, model_records[338].clump, 1);
        ui_model_render(&m, model_records[341].clump, 1);
        ui_model_render(&m, model_records[340].clump, 1);
    }
}
