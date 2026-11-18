/* hud_minigame_draw 0x16f5b8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since a fresh read
 * of w[18] in a small block just before the second unsigned-to-float conversion gave the conversion its own value,
 * 431 words matching).
 * Draws the HUD's minigame overlays. While the struggle scene manager runs: "P R E S
 * S" and its
 * bar (the frame in the HUD's olive, the meter's share of it in the dark red, the bar's width from the scene's word 17, its
 * meter stepping one unit an update toward word 40 and cut at the goal word 16, then word 40 drained by word 15); else, with
 * no screen stacked, the bars scene's stages (each stage's outline, its track, its zone from the word 19 start and word 23
 * length fractions of the word 18 track, and its cursor at word 51, centred about y 224), else while the controlled actor
 * waits for a choice (player state 0x3a, or state 14 of a character under remote control) the "C H O O S E" prompt; then,
 * for 10 updates after a choice, the button the player pressed. A one-frame trigger draws one more text (verified from the
 * words; the roles of the scene's words are the port's). The states are the player's 0x3a (choosing, the port's) and 14 (open). */
#include "ui_draw.h"
#include "actor_kind.h"
#include "scene_mgr.h"
#include "gameplay.h"
#include "screen.h"
#include "scriptent.h"
#include "camera_scene.h"
#include "system.h"

/* The choice's prompt: shown last update (so a press can be flashed), and the pressed button's flash countdown. */
OWN(0x40fd70, int minigame_choice_shown);
OWN(0x40fd6c, int minigame_button_frames);

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */


/* The 4-byte colour copies: an inlined helper keeps each load/store pair together. */
static __inline__ void copy_colour(Rgba *dst, unsigned char *src)
{
    *dst = *(Rgba *)src;
}

void hud_minigame_draw(void)
{
    Actor *act = controlled_actor;

    if (act != 0) {
        Rgba colour;              /* the outline's and the fills' colour: the stages' frame, the struggle's track */
        int choose = 0;

        if ((act->kind == KIND_PLAYER && ACTOR_STATE(act) == 0x3a)
            || (act->kind == KIND_NPC && ACTOR_STATE(act) == 0xe))
            choose = 1;
        if (scene_mgr_current != 0) {
            Rgba frame;
            int *w;
            int width;
            int x;
            int right;
            int goal;
            int progress;
            int level;
            float filled;

            gs_reg_set(1, 0);
            RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
            text_set_clip(408, 0, 448, 640);
            font_current = 0;
            text_set_colour(0);
            text_layout(strings_res + 0x6a89, 1, 4, 1, 0, 1.0f);
            w = (int *)(ACTOR_DATA(scene_mgr_current));   /* the declaration's words, the block after the actor */
            colour = *(Rgba *)minigame_track_colour;
            frame = *(Rgba *)minigame_frame_colour;
            width = w[17];                  /* the bar's width (SceneMgr.struggle_bar_width) */
            progress = w[41];               /* the meter */
            goal = w[16];                   /* the meter's goal */
            x = 256 - width / 2;
            right = x + width;
            if (progress >= goal) {
                w[41] = goal;
            } else {
                level = w[40];              /* what the presses added up to */
                if (progress < level)
                    w[41] = progress + 1;
                else if (level < progress)
                    w[41] = progress - 1;
            }
            if (width != 0) {
                filled = (float)(width * w[41]) / (float)goal + x;
                screen_rect_outline(x - 1, 14, right + 1, 23, frame.c);
                screen_rect_fill_lines(x, 15, (int)filled, 22, colour.c);
            }
            {
                register int decay asm("$3") = w[15];  /* nudge: the decay goes in v1 */
                int pressed = w[40];
                register int decay_level asm("$2") = pressed - decay;  /* nudge: result in v0 */
                w[40] = decay_level;
                if (decay_level < 0)
                    w[40] = 0;
            }
            RwRenderStateSet(rwRENDERSTATEFOGENABLE, fog_enabled);
            gs_reg_set(1, 1);
        } else if (scene_bars_current != 0 && screen_top == 0) {
            SceneMgr *mgr = scene_bars_current;
            Rgba zone;
            Rgba black;
            Rgba track;
            Rgba cursor;
            Rgba shadow;
            unsigned char *shadow_colour;
            float *zone_start;
            float *zone_length;
            int *random;
            unsigned int *w;
            unsigned int k;
            unsigned char *black_colour;

            copy_colour(&colour, minigame_frame_colour);
            w = (unsigned int *)(ACTOR_DATA(mgr));
            copy_colour(&zone, minigame_zone_colour);
            black_colour = black.c;
            memset(black_colour, 0, 4);
            black.c[3] = 128;
            track = *(Rgba *)minigame_track_colour;
            cursor = *(Rgba *)minigame_cursor_colour;
            shadow_colour = shadow.c;
            zone_start = mgr->bar_zone_start;
            zone_length = mgr->bar_zone_length;
            random = mgr->bar_random;
            memset(shadow_colour, 0, 4);
            shadow.c[3] = 255;
            for (k = 0; k < w[35]; k++) {
                    unsigned int track_len = w[18];
                    int x = 256 - track_len / 2;
                    int base_y = k * 20 + 224;
                    int y = base_y - ((w[35] - 1) * 25 + 5) / 2;
                    int x2 = x + track_len;
                    int y2 = y + 5;
                    int zone_a;
                    int zone_b;
                    int cursor_x;

                    zone_a = x + (int)((float)track_len * *(float *)((char *)zone_start + k * 4));
                    {
                        /* A separate read of the track length gives the second conversion its own value. */
                        unsigned int len2 = w[18];
                        zone_b = zone_a + (int)((float)len2 * *(float *)((char *)zone_length + k * 4));
                    }
                    cursor_x = x + *(int *)((char *)random + k * 4);

                    screen_rect_outline(x - 1, y - 1, x2 + 1, y2 + 2, colour.c);
                    screen_rect_fill_lines(x, y, x2, y2, track.c);
                    screen_rect_fill_lines(zone_a, y, zone_b, y2, zone.c);
                    screen_rect_fill_lines(cursor_x - 2, y + 1, cursor_x + 12, y2 + 1, shadow_colour);
                    screen_rect_fill_lines(cursor_x, y, cursor_x + 10, y2, cursor.c);
            }
        } else if (choose != 0) {
            minigame_choice_shown = 1;
            minigame_button_frames = 0;
            screen_rect_draw(58, 192, 280, 320, 408, 0.0f, 0.0f, 1.0f, 1.0f, 0);
            text_set_clip(408, 0, 448, 640);
            font_current = 0;
            text_set_colour(0);
            text_layout(strings_res + 0x6a98, 1, 4, 1, 0, 1.0f);
        }
        if (minigame_choice_shown != 0) {
            if (choose == 0) {
                if (minigame_button_frames == 0) {
                    unsigned int pressed = pad_pressed;
                    int sprite;

                    minigame_choice_shown = 0;
                    if (pressed & 0x80)
                        sprite = 62;
                    else if (pressed & 0x20)
                        sprite = 60;
                    else if (pressed & 0x40)
                        sprite = 61;
                    else if (pressed & 0x10)
                        sprite = 59;
                    else
                        goto draw_button;
                    minigame_button_sprite = sprite;
                    minigame_button_frames = 10;
                }
            }
        }
    draw_button:
        if (minigame_button_frames != 0) {
            if (((minigame_button_frames / 2) & 1) == 0)
                screen_rect_draw(minigame_button_sprite, 192, 280, 320, 408, 0.0f, 0.0f, 1.0f, 1.0f, 0);
            else
                screen_rect_draw(58, 192, 280, 320, 408, 0.0f, 0.0f, 1.0f, 1.0f, 0);
            minigame_button_frames--;
        }
    }
    if (one_frame_flag != 0) {
        text_set_clip(378, 0, 448, 640);
        font_current = 0;
        text_set_colour(0);
        text_layout(strings_res + 0x6aa4, 1, 4, 1, 0, 1.0f);
    }
}
